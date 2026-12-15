#include "AegisSystem.h"

void AuditLogger::writeLog(string user, string action) {
    ofstream f(logFile.c_str(), ios::app);
    time_t now = time(0);
    char* dt = ctime(&now);
    string tStr(dt);
    if (!tStr.empty() && tStr.back() == '\n') tStr.pop_back();
    f << "[" << tStr << "] " << user << " -> " << action << "\n";
    f.close();
}

void AuditLogger::showLogs() {
    ifstream f(logFile.c_str());
    if (!f) throw SecurityException("No audit logs found.");
    cout << "\n  --- AUDIT LOGS ---\n";
    string line;
    while (getline(f, line)) cout << "  " << line << "\n";
    f.close();
}

AegisSystem::AegisSystem() {
    capacity = 5;
    userCount = 0;
    users = new User*[capacity]; // Heap par dynamic memory allocation
    currentUser = nullptr;

    MKDIR("Vault");
    MKDIR(".backups");
    loadUsers();
}

AegisSystem::~AegisSystem() {
    for (int i = 0; i < userCount; i++) {
        delete users[i]; // Har user object ko delete karna
    }
    delete[] users; // Poore pointer array ko free karna (No Memory Leak)
}

void AegisSystem::addUserToMemory(User* newUser) {
    if (userCount == capacity) {
        users = resizeArray<User*>(users, capacity, capacity * 2);
        capacity *= 2;
    }
    users[userCount++] = newUser;
}

bool AegisSystem::fileExists(const string& path) {
    ifstream f(path.c_str());
    return f.good();
}

void AegisSystem::copyRawFile(const string& src, const string& dest) {
    ifstream in(src.c_str(), ios::binary);   // Binary mode reading
    ofstream out(dest.c_str(), ios::binary); // Binary mode writing
    out << in.rdbuf();
}

long AegisSystem::getFileSize(const string& path) {
    ifstream f(path.c_str(), ios::binary | ios::ate);
    if (!f) return -1;
    return f.tellg();
}

void AegisSystem::updateVaultIndex(const string& filename, bool add) {
    string list[100];
    int count = 0;
    ifstream in(INDEX_FILE.c_str());
    string line;
    while (getline(in, line)) {
        if (!line.empty() && line != filename) {
            list[count++] = line;
        }
    }
    in.close();

    ofstream out(INDEX_FILE.c_str());
    for (int i = 0; i < count; i++) out << list[i] << "\n";
    if (add) out << filename << "\n";
    out.close();
}

bool AegisSystem::isValidPass(const string& p) {
    return p.length() >= 6 && p.length() <= 8;
}

bool AegisSystem::authorizeAdmin(const string& action) {
    string key;
    cout << "  [?] Guardian Key for " << action << ": ";
    cin >> key;
    if (key != GUARDIAN_KEY) {
        throw SecurityException("Guardian authorization failed!");
    }
    return true;
}

void AegisSystem::loadUsers() {
    if (!fileExists(USER_FILE)) {
        addUserToMemory(new Admin("adminqar", "admin@aegis.com", "oop01", "1"));
        saveUsers();
        return;
    }
    ifstream f(USER_FILE.c_str());
    string n, e, p, r, ln;
    while (f >> n >> e >> p >> r >> ln) {
        if (r == "ADMIN") addUserToMemory(new Admin(n, e, p, ln));
        else addUserToMemory(new Staff(n, e, p, ln));
    }
    f.close();
}

void AegisSystem::saveUsers() {
    ofstream f(USER_FILE.c_str());
    for (int i = 0; i < userCount; i++) {
        f << users[i]->getName() << " " << users[i]->getEmail() << " "
          << users[i]->getPass() << " " << users[i]->getRole() << " "
          << users[i]->getLuckyNumber() << "\n";
    }
    f.close();
}

void AegisSystem::login(string n, string p) {
    for (int i = 0; i < userCount; i++) {
        if (*users[i] == n && users[i]->getPass() == p) {
            currentUser = users[i];
            logger.writeLog(n, "Logged in");
            return;
        }
    }
    throw SecurityException("Invalid Username or Password!");
}

void AegisSystem::signup() {
    string n, e, p, ln;
    cout << "\n  --- NEW STAFF REGISTRATION ---\n";
    cout << "  [?] Choose Username: "; cin >> n;
    cout << "  [?] Enter Email: "; cin >> e;
    cout << "  [?] Choose Password (6-8 chars): "; cin >> p;
    cout << "  [?] Security Lucky Number: "; cin >> ln;

    for (int i = 0; i < userCount; i++) {
        if (*users[i] == n) throw SecurityException("Username already exists.");
    }
    if (!isValidPass(p)) throw SecurityException("Password must be 6-8 characters.");

    addUserToMemory(new Staff(n, e, p, ln));
    saveUsers();
    logger.writeLog("SYSTEM", "Registered staff: " + n);
    cout << "  [+] Staff account registered successfully.\n";
}

void AegisSystem::createAdminAccount() {
    cout << "\n  --- ADMIN ACCOUNT CREATION ---\n";
    authorizeAdmin("Admin Account Creation");
    string n, e, p, ln;
    cout << "  [?] Admin Username: "; cin >> n;
    cout << "  [?] Enter Email: "; cin >> e;
    cout << "  [?] Choose Password (6-8 chars): "; cin >> p;
    cout << "  [?] Security Lucky Number: "; cin >> ln;

    for (int i = 0; i < userCount; i++) {
        if (*users[i] == n) throw SecurityException("Username already exists.");
    }
    if (!isValidPass(p)) throw SecurityException("Password must be 6-8 characters.");

    addUserToMemory(new Admin(n, e, p, ln));
    saveUsers();
    logger.writeLog("SYSTEM", "Created admin: " + n);
    cout << "  [+] Admin account created successfully.\n";
}

void AegisSystem::forgotPassword() {
    string n, ln;
    cout << "\n  --- PASSWORD RECOVERY ---\n";
    cout << "  [?] Target Username: "; cin >> n;
    cout << "  [?] Lucky Number: "; cin >> ln;

    for (int i = 0; i < userCount; i++) {
        if (*users[i] == n) {
            if (users[i]->getLuckyNumber() == ln) {
                string newP;
                cout << "  [?] New Password (6-8 chars): "; cin >> newP;
                if (!isValidPass(newP)) throw SecurityException("Invalid password length.");
                users[i]->setPass(newP);
                saveUsers();
                logger.writeLog(n, "Recovered password");
                cout << "  [+] Password Reset Complete.\n";
                return;
            }
            throw SecurityException("Incorrect Lucky Number.");
        }
    }
    throw SecurityException("User not found.");
}

void AegisSystem::viewFiles() {
    cout << "\n  --- VAULT CONTENTS ---\n";
    ifstream idx(INDEX_FILE.c_str());
    string fname;
    bool hasFiles = false;
    while (getline(idx, fname)) {
        if (!fname.empty() && fileExists("Vault/" + fname)) {
            cout << "  >> " << fname << " (" << getFileSize("Vault/" + fname) << " bytes)\n";
            hasFiles = true;
        }
    }
    idx.close();

    if (!hasFiles) {
        cout << "  [i] Vault is currently empty.\n";
        return;
    }

    string choice;
    cout << "  [?] Enter filename to view (or 'n' to go back): ";
    cin >> choice;
    if (choice != "n" && choice != "N") {
        string path = "Vault/" + choice;
        if (!fileExists(path)) throw SecurityException("File not found in Vault.");
        ifstream f(path.c_str());
        string line;
        cout << "\n--- CONTENT OF " << choice << " ---\n";
        while (getline(f, line)) cout << line << "\n";
        cout << "---------------------------\n";
        logger.writeLog(currentUser->getName(), "Viewed file: " + choice);
    }
}

void AegisSystem::searchContent() {
    string keyword;
    cout << "  [?] Enter Search Keyword: ";
    cin >> keyword;
    ifstream idx(INDEX_FILE.c_str());
    string fname;
    bool found = false;
    while (getline(idx, fname)) {
        if (!fname.empty() && fileExists("Vault/" + fname)) {
            ifstream f(("Vault/" + fname).c_str());
            string line;
            int lineNum = 1;
            while (getline(f, line)) {
                if (line.find(keyword) != string::npos) {
                    cout << "  [" << fname << "] Line " << lineNum << ": " << line << "\n";
                    found = true;
                }
                lineNum++;
            }
        }
    }
    if (!found) cout << "  [i] Keyword not found.\n";
    logger.writeLog(currentUser->getName(), "Searched keyword: " + keyword);
}

void AegisSystem::verifyIntegrity() {
    cout << "\n  --- SYSTEM INTEGRITY SCAN ---\n";
    ifstream idx(INDEX_FILE.c_str());
    string fname;
    while (getline(idx, fname)) {
        if (fname.empty()) continue;
        string vPath = "Vault/" + fname;
        string bPath = ".backups/" + fname;
        if (!fileExists(vPath)) cout << "  [MISSING]   " << fname << "\n";
        else if (!fileExists(bPath)) cout << "  [UNTRACKED] " << fname << "\n";
        else if (getFileSize(vPath) != getFileSize(bPath)) cout << "  [BREACHED]  " << fname << "\n";
        else cout << "  [SECURE]    " << fname << "\n";
    }
    logger.writeLog(currentUser->getName(), "Verified integrity");
}

void AegisSystem::addOrUpdateFile(int mode) {
    if (currentUser->getRole() != "ADMIN") throw SecurityException("Unauthorized: Admin access required.");
    string name;
    cout << "  [?] Filename: ";
    cin >> name;
    string path = "Vault/" + name;

    if (mode == 1 && fileExists(path)) throw SecurityException("File already exists.");
    if ((mode == 2 || mode == 3) && !fileExists(path)) throw SecurityException("File does not exist.");

    cout << "  [?] Enter Content (Type ':wq' on a new line to save):\n";
    cin.ignore();
    string data = "", line;
    while (getline(cin, line)) {
        if (line == ":wq") break;
        data += line + "\n";
    }

    ofstream f(path.c_str(), mode == 2 ? ios::app : ios::trunc);
    f << data;
    f.close();

    copyRawFile(path, ".backups/" + name);
    updateVaultIndex(name, true);
    logger.writeLog(currentUser->getName(), "Modified file: " + name);
    cout << "  [+] Document Secured.\n";
}

void AegisSystem::renameDoc() {
    if (currentUser->getRole() != "ADMIN") throw SecurityException("Unauthorized: Admin access required.");
    string oldName, newName;
    cout << "  [?] Current Filename: "; cin >> oldName;
    if (!fileExists("Vault/" + oldName)) throw SecurityException("File not found.");
    cout << "  [?] New Filename: "; cin >> newName;

    rename(("Vault/" + oldName).c_str(), ("Vault/" + newName).c_str());
    rename((".backups/" + oldName).c_str(), (".backups/" + newName).c_str());
    updateVaultIndex(oldName, false);
    updateVaultIndex(newName, true);
    logger.writeLog(currentUser->getName(), "Renamed " + oldName + " to " + newName);
    cout << "  [+] Document Renamed.\n";
}

void AegisSystem::deleteDoc() {
    if (currentUser->getRole() != "ADMIN") throw SecurityException("Unauthorized: Admin access required.");
    string name;
    cout << "  [?] Filename to delete: "; cin >> name;
    if (!fileExists("Vault/" + name)) throw SecurityException("File not found.");

    remove(("Vault/" + name).c_str());
    remove((".backups/" + name).c_str());
    updateVaultIndex(name, false);
    logger.writeLog(currentUser->getName(), "Deleted: " + name);
    cout << "  [+] Document Deleted.\n";
}

void AegisSystem::restoreSystem() {
    if (currentUser->getRole() != "ADMIN") throw SecurityException("Unauthorized: Admin access required.");
    authorizeAdmin("System Restore");
    ifstream idx(INDEX_FILE.c_str());
    string fname;
    while (getline(idx, fname)) {
        if (!fname.empty() && fileExists(".backups/" + fname)) {
            copyRawFile(".backups/" + fname, "Vault/" + fname);
        }
    }
    logger.writeLog(currentUser->getName(), "Restored Vault from backups");
    cout << "  [+] System Restored.\n";
}

void AegisSystem::viewLogs() {
    if (currentUser->getRole() != "ADMIN") throw SecurityException("Unauthorized: Admin access required.");
    logger.showLogs();
}

void AegisSystem::securityInfo() {
    cout << "\n  --- ACTIVE SESSION INFO ---\n";
    cout << "  " << *currentUser << "\n"; // Overloaded << operator
    currentUser->displayPermissions();    // Polymorphism (Virtual function)
    securityAuditCheck(*currentUser);     // Friend function
    cout << "  Total Registered Accounts: " << User::getUserCount() << "\n";
}

void AegisSystem::logout() {
    if (currentUser) logger.writeLog(currentUser->getName(), "Logged out");
    currentUser = nullptr;
    cout << "  [i] Logged out successfully.\n";
}