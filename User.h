#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>
using namespace std;

class User {
protected:
    string name, email, pass, role, luckyNumber;
    static int userCount; // Static Data Member

public:
    User(string n = "", string e = "", string p = "", string r = "", string ln = "");
    User(const User& other); // Copy Constructor
    virtual ~User();

    // Pure Virtual Function (Abstract Class)
    virtual void displayPermissions() const = 0;

    // Getters & Setters using 'this' pointer
    string getName() const { return this->name; }
    string getEmail() const { return this->email; }
    string getPass() const { return this->pass; }
    string getRole() const { return this->role; }
    string getLuckyNumber() const { return this->luckyNumber; }
    void setPass(string newPass) { this->pass = newPass; }

    static int getUserCount() { return userCount; }

    // Operator Overloading & Friend Function
    bool operator==(const string& uname) const;
    friend ostream& operator<<(ostream& out, const User& u);
    friend void securityAuditCheck(const User& u);
};

class Admin : public User {
public:
    Admin(string n, string e, string p, string ln);
    void displayPermissions() const override;
};

class Staff : public User {
public:
    Staff(string n, string e, string p, string ln);
    void displayPermissions() const override;
};

#endif