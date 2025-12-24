const express = require('express');
const cors = require('cors');
const fs = require('fs-extra');
const path = require('path');

const app = express();
const PORT = 3000;
const DATA_DIR = path.join(__dirname, 'data');

// ===== PRIORITY QUEUE DATA STRUCTURE =====
class Node {
    constructor(id, name, age, condition, severity) {
        this.patientID = id;
        this.name = name;
        this.age = age;
        this.condition = condition;
        this.severity = severity;
        this.link = null;
        this.timestamp = new Date();
    }
}

class PriorityQueue {
    constructor() {
        this.front = null;
        this.patientCount = 0;
    }

    // Insert بناء على الـ Priority
    insert(name, age, condition, severity) {
        const newNode = new Node(++this.patientCount, name, age, condition, severity);

        if (this.front === null || severity < this.front.severity) {
            newNode.link = this.front;
            this.front = newNode;
        } else {
            let current = this.front;
            while (current.link !== null && current.link.severity <= severity) {
                current = current.link;
            }
            newNode.link = current.link;
            current.link = newNode;
        }
        return newNode;
    }

    // Remove من الـ Front
    attend() {
        if (this.front === null) return null;
        const temp = this.front;
        this.front = this.front.link;
        return temp;
    }

    // Get كل المرضى
    getAllPatients() {
        const patients = [];
        let current = this.front;
        while (current !== null) {
            patients.push({
                patientID: current.patientID,
                name: current.name,
                age: current.age,
                condition: current.condition,
                severity: current.severity,
                timestamp: current.timestamp
            });
            current = current.link;
        }
        return patients;
    }

    // Search عن مريض
    searchPatient(name) {
        let current = this.front;
        while (current !== null) {
            if (current.name.toLowerCase() === name.toLowerCase()) {
                return {
                    patientID: current.patientID,
                    name: current.name,
                    age: current.age,
                    condition: current.condition,
                    severity: current.severity
                };
            }
            current = current.link;
        }
        return null;
    }

    // Filter بناء على Severity
    filterBySeverity(severity) {
        const filtered = [];
        let current = this.front;
        while (current !== null) {
            if (current.severity === severity) {
                filtered.push({
                    patientID: current.patientID,
                    name: current.name,
                    age: current.age,
                    condition: current.condition,
                    severity: current.severity
                });
            }
            current = current.link;
        }
        return filtered;
    }

    // Get الإحصائيات
    getStats() {
        const all = this.getAllPatients();
        return {
            total: all.length,
            critical: all.filter(p => p.severity === 1).length,
            high: all.filter(p => p.severity === 2).length,
            medium: all.filter(p => p.severity === 3).length,
            low: all.filter(p => p.severity === 4).length
        };
    }

    isEmpty() {
        return this.front === null;
    }

    // Convert إلى JSON
    toJSON() {
        return this.getAllPatients();
    }

    // Load من JSON
    fromJSON(patients) {
        this.front = null;
        this.patientCount = 0;
        patients.forEach(p => {
            this.insert(p.name, p.age, p.condition, p.severity);
        });
    }
}

// ===== Initialize Queue =====
const queue = new PriorityQueue();

// ===== Middleware =====
app.use(cors());
app.use(express.json());
app.use(express.static('public'));

// ===== Helper Functions =====
async function loadQueue() {
    try {
        const filePath = path.join(DATA_DIR, 'patients.json');
        if (await fs.pathExists(filePath)) {
            const data = await fs.readJSON(filePath);
            if (data.patients && data.patients.length > 0) {
                queue.fromJSON(data.patients);
            }
        }
    } catch (err) {
        console.error('Error loading queue:', err);
    }
}

async function saveQueue() {
    try {
        const filePath = path.join(DATA_DIR, 'patients.json');
        await fs.ensureDir(DATA_DIR);
        await fs.writeJSON(filePath, {
            patients: queue.toJSON(),
            patientCount: queue.patientCount,
            lastUpdated: new Date()
        }, { spaces: 2 });
    } catch (err) {
        console.error('Error saving queue:', err);
    }
}

// ===== API Routes =====

// GET - كل المرضى
app.get('/api/patients', (req, res) => {
    const patients = queue.getAllPatients();
    const stats = queue.getStats();
    res.json({ patients, stats });
});

// POST - إضافة مريض
app.post('/api/patients', (req, res) => {
    const { name, age, condition, severity } = req.body;

    if (!name || !age || !condition || !severity) {
        return res.status(400).json({ error: 'Missing required fields' });
    }

    if (severity < 1 || severity > 4) {
        return res.status(400).json({ error: 'Severity must be 1-4' });
    }

    const patient = queue.insert(name, parseInt(age), condition, parseInt(severity));
    saveQueue();

    res.status(201).json({
        message: `Patient '${name}' added successfully`,
        patient: {
            patientID: patient.patientID,
            name: patient.name,
            age: patient.age,
            condition: patient.condition,
            severity: patient.severity
        }
    });
});

// DELETE - Attend Patient (Remove من الـ Queue)
app.delete('/api/patients/attend', (req, res) => {
    if (queue.isEmpty()) {
        return res.status(400).json({ error: 'Queue is empty' });
    }

    const patient = queue.attend();
    saveQueue();

    res.json({
        message: `Patient '${patient.name}' attended successfully`,
        patient: {
            patientID: patient.patientID,
            name: patient.name,
            age: patient.age,
            condition: patient.condition,
            severity: patient.severity
        }
    });
});

// GET - Search مريض بالاسم
app.get('/api/patients/search/:name', (req, res) => {
    const name = req.params.name;
    const patient = queue.searchPatient(name);

    if (!patient) {
        return res.status(404).json({ error: `Patient '${name}' not found` });
    }

    res.json({ patient });
});

// GET - Filter بناء على Severity
app.get('/api/patients/filter/:severity', (req, res) => {
    const severity = parseInt(req.params.severity);

    if (severity < 1 || severity > 4) {
        return res.status(400).json({ error: 'Severity must be 1-4' });
    }

    const patients = queue.filterBySeverity(severity);
    res.json({ patients, count: patients.length });
});

// GET - الإحصائيات
app.get('/api/stats', (req, res) => {
    const stats = queue.getStats();
    res.json(stats);
});

// POST - Import من CSV/JSON
app.post('/api/import', (req, res) => {
    const { patients } = req.body;

    if (!Array.isArray(patients)) {
        return res.status(400).json({ error: 'Patients must be an array' });
    }

    queue.fromJSON(patients);
    saveQueue();

    res.json({ message: `Imported ${patients.length} patients`, count: patients.length });
});

// GET - Export بصيغة JSON
app.get('/api/export', (req, res) => {
    const data = {
        patients: queue.toJSON(),
        stats: queue.getStats(),
        exportedAt: new Date()
    };

    res.json(data);
});

// DELETE - Clear كل البيانات
app.delete('/api/clear', (req, res) => {
    queue.front = null;
    queue.patientCount = 0;
    saveQueue();

    res.json({ message: 'All data cleared successfully' });
});

// ===== Server Startup =====
app.listen(PORT, async () => {
    await fs.ensureDir(DATA_DIR);
    await loadQueue();

    console.log('\n╔════════════════════════════════════════════════════════╗');
    console.log('║   Hospital Queue Management System - Server Running   ║');
    console.log('╚════════════════════════════════════════════════════════╝\n');
    console.log(`📡 Server running on http://localhost:${PORT}`);
    console.log(`📁 Data directory: ${DATA_DIR}`);
    console.log(`👥 Patients loaded: ${queue.patientCount}\n`);
    console.log('Available Endpoints:');
    console.log('  GET    /api/patients          - Get all patients');
    console.log('  POST   /api/patients          - Add patient');
    console.log('  DELETE /api/patients/attend   - Attend patient');
    console.log('  GET    /api/patients/search/:name');
    console.log('  GET    /api/patients/filter/:severity');
    console.log('  GET    /api/stats             - Get statistics');
    console.log('  GET    /api/export            - Export data');
    console.log('  POST   /api/import            - Import data');
    console.log('  DELETE /api/clear             - Clear all data\n');
});

module.exports = { queue };