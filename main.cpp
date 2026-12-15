#include "AegisSystem.h"

void printBanner() {
    cout << "\n========================================\n";
    cout << "   AEGIS GUARDIAN SECURITY TERMINAL\n";
    cout << "========================================\n";
}

int main() {
    AegisSystem sys;
    string choice;

    while (true) {
        try {
            if (!sys.getUser()) {
                printBanner();
                cout << "  1. System Login\n";
                cout << "  2. Register New Staff\n";
                cout << "  3. Forgot Password\n";
                cout << "  4. Create Admin Account\n";
                cout << "  E. Exit System\n";
                cout << "  [?] Select Option: ";
                cin >> choice;

                if (choice == "e" || choice == "E") break;
                else if (choice == "1") {
                    string n, p;
                    cout << "  [?] Username: "; cin >> n;
                    cout << "  [?] Password: "; cin >> p;
                    sys.login(n, p);
                }
                else if (choice == "2") sys.signup();
                else if (choice == "3") sys.forgotPassword();
                else if (choice == "4") sys.createAdminAccount();
                else cout << "  [!] Invalid option.\n";
            } 
            else {
                printBanner();
                cout << "  Logged in as: " << sys.getUser()->getName() 
                     << " (" << sys.getUser()->getRole() << ")\n\n";
                cout << "  1. View Vault Files\n";
                cout << "  2. Search Content\n";
                cout << "  3. Verify Integrity\n";
                if (sys.getUser()->getRole() == "ADMIN") {
                    cout << "  4. Create New File\n";
                    cout << "  5. Append File\n";
                    cout << "  6. Overwrite File\n";
                    cout << "  7. Rename File\n";
                    cout << "  8. Delete File\n";
                    cout << "  9. Restore System\n";
                    cout << "  10. View Audit Logs\n";
                }
                cout << "  11. Security & Polymorphism Info\n";
                cout << "  12. Logout\n";
                cout << "  [?] Select Directive: ";
                cin >> choice;

                if (choice == "1") sys.viewFiles();
                else if (choice == "2") sys.searchContent();
                else if (choice == "3") sys.verifyIntegrity();
                else if (choice == "4") sys.addOrUpdateFile(1);
                else if (choice == "5") sys.addOrUpdateFile(2);
                else if (choice == "6") sys.addOrUpdateFile(3);
                else if (choice == "7") sys.renameDoc();
                else if (choice == "8") sys.deleteDoc();
                else if (choice == "9") sys.restoreSystem();
                else if (choice == "10") sys.viewLogs();
                else if (choice == "11") sys.securityInfo();
                else if (choice == "12") sys.logout();
                else cout << "  [!] Invalid Directive.\n";
            }
        }
        catch (const SecurityException& ex) {
            cout << "\n  [SECURITY ALERT / EXCEPTION] " << ex.what() << "\n";
        }
    }
    return 0;
}