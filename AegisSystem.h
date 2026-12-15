#ifndef AEGIS_SYSTEM_H
#define AEGIS_SYSTEM_H

#include "User.h"
#include <fstream>
#include <ctime>
#include <cstdio>
#include <cstdlib>

#ifdef _WIN32
#include <direct.h>
#define MKDIR(dir) _mkdir(dir)
#else
#include <sys/stat.h>
#define MKDIR(dir) mkdir(dir, 0777)
#endif

// Exception Class
class SecurityException {
private:
    string message;
public:
    SecurityException(string msg) : message(msg) {}
    string what() const { return message; }
};

// Template Function for Dynamic Memory Resizing
template <typename T>
T* resizeArray(T* oldArr, int oldCap, int newCap) {
    T* newArr = new T[newCap];
    for (int i = 0; i < oldCap; i++) {
        newArr[i] = oldArr[i];
    }
    delete[] oldArr;
    return newArr;
}

// Composition Class
class AuditLogger {
private:
    string logFile;
public:
    AuditLogger(string file = "audit.log") : logFile(file) {}
    void writeLog(string user, string action);
    void showLogs();
};

class AegisSystem {
private:
    User** users;       // Dynamic Array of Pointers
    int userCount;
    int capacity;
    User* currentUser;
    AuditLogger logger; // Composition

    const string USER_FILE = "users.dat";
    const string INDEX_FILE = "vault_index.dat";
    const string GUARDIAN_KEY = "AegisGuardianKey";

    bool fileExists(const string& path);
    void copyRawFile(const string& src, const string& dest);
    long getFileSize(const string& path);
    void updateVaultIndex(const string& filename, bool add);
    bool isValidPass(const string& p);
    bool authorizeAdmin(const string& action);
    void addUserToMemory(User* newUser);

public:
    AegisSystem();
    ~AegisSystem();

    void loadUsers();
    void saveUsers();
    void login(string n, string p);
    void signup();
    void createAdminAccount();
    void forgotPassword();

    void viewFiles();
    void searchContent();
    void verifyIntegrity();
    void addOrUpdateFile(int mode);
    void renameDoc();
    void deleteDoc();
    void restoreSystem();
    void viewLogs();
    void securityInfo();

    User* getUser() const { return currentUser; }
    void logout();
};

#endif