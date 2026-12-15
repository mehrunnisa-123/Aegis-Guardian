#include "User.h"

int User::userCount = 0; // Static variable ki initial value

User::User(string n, string e, string p, string r, string ln) {
    this->name = n;
    this->email = e;
    this->pass = p;
    this->role = r;
    this->luckyNumber = ln;
    userCount++;
}

User::User(const User& other) {
    this->name = other.name;
    this->email = other.email;
    this->pass = other.pass;
    this->role = other.role;
    this->luckyNumber = other.luckyNumber;
    userCount++;
}

User::~User() {
    userCount--;
}

bool User::operator==(const string& uname) const {
    return this->name == uname;
}

ostream& operator<<(ostream& out, const User& u) {
    out << "User: " << u.name << " | Role: " << u.role << " | Email: " << u.email;
    return out;
}

// Friend function jo protected 'luckyNumber' ko directly access karti hai
void securityAuditCheck(const User& u) {
    cout << "  [FRIEND AUDIT] Account '" << u.name << "' verified (Key Length: " 
         << u.luckyNumber.length() << ")\n";
}

Admin::Admin(string n, string e, string p, string ln) : User(n, e, p, "ADMIN", ln) {}

void Admin::displayPermissions() const {
    cout << "  [ADMIN ACCESS] Full Read, Write, Edit, Delete & System Restore.\n";
}

Staff::Staff(string n, string e, string p, string ln) : User(n, e, p, "STAFF", ln) {}

void Staff::displayPermissions() const {
    cout << "  [STAFF ACCESS] Read-Only, Search & Integrity Check Only.\n";
}