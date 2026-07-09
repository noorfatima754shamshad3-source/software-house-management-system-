#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <ctime>
#include <algorithm>
#include <iomanip>

using namespace std;

// Enum for User Roles
enum UserRole {
    ROLE_ADMIN,
    ROLE_EMPLOYEE,
    ROLE_CLIENT
};

// Base User Class (Abstraction)
class User {
protected:
    int userID;
    string fullName;
    string email;
    string phone;
    string username;
    string password;
    UserRole role;
    string joiningDate;

public:
    User();
    User(int id, string name, string email, string phone, 
         string username, string password, UserRole role);
    virtual ~User();

    // Getters
    int getUserID() const;
    string getFullName() const;
    string getEmail() const;
    string getPhone() const;
    string getUsername() const;
    string getPassword() const;
    UserRole getRole() const;
    string getRoleString() const;
    string getJoiningDate() const;

    // Setters
    void setFullName(string name);
    void setEmail(string email);
    void setPhone(string phone);
    void setPassword(string password);

    // Virtual Functions (Polymorphism)
    virtual void displayProfile() const = 0;
    virtual void saveToFile() const = 0;
    virtual bool loadFromFile(int id) = 0;

    // Static Members
    static int getNextUserID();
    static void setNextUserID(int id);

    // Authentication
    static bool authenticate(string username, string password, UserRole& role, int& id);
    static bool usernameExists(string username);

    // Operator Overloading
    friend ostream& operator<<(ostream& os, const User& user);
    bool operator==(const User& other) const;
};

#endif