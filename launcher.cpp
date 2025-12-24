#include <iostream>
#include <cstdlib>
#include <string>
#include <thread>
#include <chrono>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <unistd.h>
#endif

using namespace std;

void openTerminal() {
    cout << "\n╔════════════════════════════════════════════════════════╗\n";
    cout << "║   Starting Hospital Queue Management System           ║\n";
    cout << "║   Opening Terminal & Web Interface...                ║\n";
    cout << "╚════════════════════════════════════════════════════════╝\n\n";

    #ifdef _WIN32
        // Windows: Open PowerShell and run npm run dev
        cout << "[*] Opening PowerShell Terminal...\n";
        system("start powershell -NoExit -Command \"cd %cd% && npm run dev\"");
        
        cout << "[*] Waiting 3 seconds before opening browser...\n";
        this_thread::sleep_for(chrono::seconds(3));
        
        cout << "[*] Opening Web Interface in Browser...\n";
        system("start http://localhost:3000");
        
    #else
        // Linux/Mac: Open terminal and run npm run dev
        cout << "[*] Opening Terminal...\n";
        system("open -a Terminal '.'");
        
        cout << "[*] Waiting 2 seconds...\n";
        this_thread::sleep_for(chrono::seconds(2));
        
        cout << "[*] Opening Web Interface in Browser...\n";
        system("open http://localhost:3000");
    #endif

    cout << "\n✓ Setup Complete!\n";
    cout << "   - Terminal will run: npm run dev\n";
    cout << "   - Browser will open: http://localhost:3000\n";
    cout << "   - Keep Terminal open while using the application\n\n";
}

void displayMenu() {
    cout << "\n╔════════════════════════════════════════════════════════╗\n";
    cout << "║   Hospital Queue Management System - Launcher         ║\n";
    cout << "╚════════════════════════════════════════════════════════╝\n\n";
    
    cout << "Choose an option:\n\n";
    cout << "1. Start Web Application (Recommended)\n";
    cout << "   - Opens Terminal with Server\n";
    cout << "   - Opens Web Browser with UI\n\n";
    
    cout << "2. Start C++ Console Application\n";
    cout << "   - Run the original C++ program\n";
    cout << "   - Console-based interface\n\n";
    
    cout << "3. Start Both (Web + C++)\n";
    cout << "   - Opens Web Application first\n";
    cout << "   - Then runs C++ Program\n\n";
    
    cout << "0. Exit\n\n";
    cout << "Enter your choice (0-3): ";
}

void startWebApp() {
    openTerminal();
}

void startCppApp() {
    cout << "\n╔════════════════════════════════════════════════════════╗\n";
    cout << "║   Starting C++ Console Application                    ║\n";
    cout << "╚════════════════════════════════════════════════════════╝\n\n";

    #ifdef _WIN32
        cout << "[*] Compiling C++ Program...\n";
        int compileResult = system("g++ -o hospital.exe hospital.cpp");
        
        if (compileResult == 0) {
            cout << "[✓] Compilation successful!\n\n";
            cout << "[*] Starting C++ Application...\n\n";
            system("hospital.exe");
        } else {
            cout << "[✗] Compilation failed!\n";
            cout << "    Make sure g++ is installed and hospital.cpp exists.\n";
        }
    #else
        cout << "[*] Compiling C++ Program...\n";
        int compileResult = system("g++ -o hospital hospital.cpp");
        
        if (compileResult == 0) {
            cout << "[✓] Compilation successful!\n\n";
            cout << "[*] Starting C++ Application...\n\n";
            system("./hospital");
        } else {
            cout << "[✗] Compilation failed!\n";
            cout << "    Make sure g++ is installed and hospital.cpp exists.\n";
        }
    #endif
}

void startBoth() {
    cout << "\n╔════════════════════════════════════════════════════════╗\n";
    cout << "║   Starting Both Applications                          ║\n";
    cout << "╚════════════════════════════════════════════════════════╝\n\n";

    cout << "[1/2] Starting Web Application...\n";
    openTerminal();
    
    cout << "[2/2] Starting C++ Application...\n";
    cout << "      (Web Server is now running in Terminal)\n\n";
    this_thread::sleep_for(chrono::seconds(2));
    
    startCppApp();
}

int main() {
    int choice;
    
    while (true) {
        displayMenu();
        cin >> choice;
        cin.ignore();
        
        cout << "\n";
        
        switch (choice) {
            case 1:
                startWebApp();
                cout << "Press Enter to return to menu...";
                cin.get();
                break;
                
            case 2:
                startCppApp();
                cout << "\n\nPress Enter to return to menu...";
                cin.get();
                break;
                
            case 3:
                startBoth();
                cout << "\n\nPress Enter to return to menu...";
                cin.get();
                break;
                
            case 0:
                cout << "\n╔════════════════════════════════════════════════════════╗\n";
                cout << "║   Thank you for using Hospital Queue System!            ║\n";
                cout << "║   Goodbye!                                             ║\n";
                cout << "╚════════════════════════════════════════════════════════╝\n\n";
                return 0;
                
            default:
                cout << "✗ Invalid choice! Please enter 0-3.\n";
        }
    }
    
    return 0;
}