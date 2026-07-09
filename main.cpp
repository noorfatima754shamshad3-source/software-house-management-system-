#include "user.h"
#include "admin.h"
#include "employee.h"
#include "client.h"
#include "project.h"
#include "team.h"
#include "task.h"
#include "attendance.h"
#include "payroll.h"
#include "message.h"
#include "knowledgebase.h"
#include "report.h"
#include <iostream>
#include <limits>
#include <direct.h> // For Windows mkdir

using namespace std;

// Function Prototypes
void displayMainMenu();
void signUp();
void signIn();
void displaySignUpMenu();
void createDataDirectory();



void displayMainMenu() {
    cout << "\n+===============================================+" << endl;
    cout << "|         SOFTWARE HOUSE MANAGEMENT SYSTEM      |" << endl;
    cout << "+===============================================+" << endl;
    cout << "|                                               |" << endl;
    cout << "|           MAIN MENU                           |" << endl;
    cout << "|           ---------                           |" << endl;
    cout << "|                                               |" << endl;
    cout << "|   [1]  Sign Up                                |" << endl;
    cout << "|   [2]  Sign In                                |" << endl;
    cout << "|   [3]  Exit                                   |" << endl;
    cout << "|                                               |" << endl;
    cout << "+===============================================+" << endl;
    cout << "  Enter your choice: ";
}


void displaySignUpMenu() {
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|               SIGN UP                      |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "|  Select Role to Register:                   |" << endl;
    cout << "|                                             |" << endl;
    cout << "|  [1]  Admin                                 |" << endl;
    cout << "|  [2]  Employee                              |" << endl;
    cout << "|  [3]  Client                                |" << endl;
    cout << "|  [4]  Back to Main Menu                     |" << endl;
    cout << "|                                             |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "  Enter your choice: ";
}
// Create Data Directory
void createDataDirectory() {
    #ifdef _WIN32
        _mkdir("data");
    #else
        mkdir("data", 0777);
    #endif
}


void signUp() {
    int choice;
    do {
        displaySignUpMenu();
        
        // Menu input validation
        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "  [ERROR] Invalid input! Please enter a number (1-4): ";
        }
        cin.ignore();
        
        // Validate choice range
        if(choice < 1 || choice > 4) {
            cout << "\n[ERROR] Invalid choice! Please enter 1-4." << endl;
            continue;
        }
        
        switch(choice) {
            case 1: {
                // Admin Sign Up
                try {
                    int id = User::getNextUserID();
                    string name, email, phone, username, password, level;
                    
                    cout << "\n+---------------------------------------------+" << endl;
                    cout << "|         ADMIN REGISTRATION                 |" << endl;
                    cout << "+---------------------------------------------+" << endl;
                    
                    // Name validation
                    bool validName = false;
                    do {
                        cout << "| Enter Full Name: ";
                        getline(cin, name);
                        if(name.empty()) {
                            cout << "| [ERROR] Name cannot be empty!" << endl;
                            continue;
                        }
                        bool isValid = true;
                        if(name.length() < 2) isValid = false;
                        for(char c : name) {
                            if(!isalpha(c) && !isspace(c)) {
                                isValid = false;
                                break;
                            }
                        }
                        if(isValid) {
                            validName = true;
                        } else {
                            cout << "| [ERROR] Invalid name! Use only letters and spaces (min 2 chars)." << endl;
                        }
                    } while(!validName);
                    
                    // Email validation
                    bool validEmail = false;
                    do {
                        cout << "| Enter Email: ";
                        getline(cin, email);
                        if(email.empty()) {
                            cout << "| [ERROR] Email cannot be empty!" << endl;
                            continue;
                        }
                        size_t atPos = email.find('@');
                        size_t dotPos = email.find('.', atPos);
                        bool isValid = (atPos != string::npos && dotPos != string::npos && 
                                       atPos > 0 && dotPos > atPos + 1 && dotPos < email.length() - 1);
                        if(isValid) {
                            validEmail = true;
                        } else {
                            cout << "| [ERROR] Invalid email! Use user@domain.com" << endl;
                        }
                    } while(!validEmail);
                    
                    // Phone validation
                    bool validPhone = false;
                    do {
                        cout << "| Enter Phone: ";
                        getline(cin, phone);
                        if(phone.empty()) {
                            cout << "| [ERROR] Phone cannot be empty!" << endl;
                            continue;
                        }
                        bool isValid = true;
                        if(phone.length() != 11) isValid = false;
                        for(char c : phone) {
                            if(!isdigit(c)) {
                                isValid = false;
                                break;
                            }
                        }
                        if(phone[0] != '0' || phone[1] != '3') isValid = false;
                        
                        if(isValid) {
                            validPhone = true;
                        } else {
                            cout << "| [ERROR] Invalid phone! Must be 11 digits starting with 03" << endl;
                        }
                    } while(!validPhone);
                    
                    // Username validation
                    bool validUsername = false;
                    do {
                        cout << "| Enter Username: ";
                        getline(cin, username);
                        if(username.empty()) {
                            cout << "| [ERROR] Username cannot be empty!" << endl;
                            continue;
                        }
                        if(username.length() < 3) {
                            cout << "| [ERROR] Username must be at least 3 characters!" << endl;
                            continue;
                        }
                        if(User::usernameExists(username)) {
                            cout << "| [ERROR] Username already exists!" << endl;
                            continue;
                        }
                        validUsername = true;
                    } while(!validUsername);
                    
                    // Password validation
                    bool validPassword = false;
                    do {
                        cout << "| Enter Password: ";
                        getline(cin, password);
                        if(password.empty()) {
                            cout << "| [ERROR] Password cannot be empty!" << endl;
                            continue;
                        }
                        if(password.length() < 8) {
                            cout << "| [ERROR] Password must be at least 8 characters!" << endl;
                            continue;
                        }
                        bool hasLetter = false, hasDigit = false;
                        for(char c : password) {
                            if(isalpha(c)) hasLetter = true;
                            if(isdigit(c)) hasDigit = true;
                        }
                        if(!hasLetter || !hasDigit) {
                            cout << "| [ERROR] Password must contain both letters and numbers!" << endl;
                            continue;
                        }
                        validPassword = true;
                    } while(!validPassword);
                    
                    // Admin level validation
                    bool validLevel = false;
                    do {
                        cout << "| Enter Admin Level (Senior/Junior): ";
                        getline(cin, level);
                        if(level.empty()) {
                            cout << "| [ERROR] Admin level cannot be empty!" << endl;
                            continue;
                        }
                        if(level != "Senior" && level != "Junior") {
                            cout << "| [ERROR] Invalid level! Enter 'Senior' or 'Junior'." << endl;
                            continue;
                        }
                        validLevel = true;
                    } while(!validLevel);
                    
                    Admin* admin = new Admin(id, name, email, phone, username, password, level);
                    admin->saveToFile();
                    
                    cout << "| [SUCCESS] Admin registered successfully!" << endl;
                    cout << "| Your Admin ID: " << id << endl;
                    cout << "+---------------------------------------------+" << endl;
                    delete admin;
                } catch(exception& e) {
                    cout << "\n[ERROR] " << e.what() << endl;
                }
                break;
            }
            case 2: {
                // Employee Sign Up
                try {
                    int id = User::getNextUserID();
                    string name, email, phone, username, password;
                    int age;
                    string gender, position, department;
                    double salary;
                    
                    cout << "\n+---------------------------------------------+" << endl;
                    cout << "|       EMPLOYEE REGISTRATION                |" << endl;
                    cout << "+---------------------------------------------+" << endl;
                    
                    // Name validation
                    bool validName = false;
                    do {
                        cout << "| Enter Full Name: ";
                        getline(cin, name);
                        if(name.empty()) {
                            cout << "| [ERROR] Name cannot be empty!" << endl;
                            continue;
                        }
                        bool isValid = true;
                        if(name.length() < 2) isValid = false;
                        for(char c : name) {
                            if(!isalpha(c) && !isspace(c)) {
                                isValid = false;
                                break;
                            }
                        }
                        if(isValid) {
                            validName = true;
                        } else {
                            cout << "| [ERROR] Invalid name! Use only letters and spaces (min 2 chars)." << endl;
                        }
                    } while(!validName);
                    
                    // Email validation
                    bool validEmail = false;
                    do {
                        cout << "| Enter Email: ";
                        getline(cin, email);
                        if(email.empty()) {
                            cout << "| [ERROR] Email cannot be empty!" << endl;
                            continue;
                        }
                        size_t atPos = email.find('@');
                        size_t dotPos = email.find('.', atPos);
                        bool isValid = (atPos != string::npos && dotPos != string::npos && 
                                       atPos > 0 && dotPos > atPos + 1 && dotPos < email.length() - 1);
                        if(isValid) {
                            validEmail = true;
                        } else {
                            cout << "| [ERROR] Invalid email! Use user@domain.com" << endl;
                        }
                    } while(!validEmail);
                    
                    // Phone validation
                    bool validPhone = false;
                    do {
                        cout << "| Enter Phone: ";
                        getline(cin, phone);
                        if(phone.empty()) {
                            cout << "| [ERROR] Phone cannot be empty!" << endl;
                            continue;
                        }
                        bool isValid = true;
                        if(phone.length() != 11) isValid = false;
                        for(char c : phone) {
                            if(!isdigit(c)) {
                                isValid = false;
                                break;
                            }
                        }
                        if(phone[0] != '0' || phone[1] != '3') isValid = false;
                        
                        if(isValid) {
                            validPhone = true;
                        } else {
                            cout << "| [ERROR] Invalid phone! Must be 11 digits starting with 03" << endl;
                        }
                    } while(!validPhone);
                    
                    // Username validation
                    bool validUsername = false;
                    do {
                        cout << "| Enter Username: ";
                        getline(cin, username);
                        if(username.empty()) {
                            cout << "| [ERROR] Username cannot be empty!" << endl;
                            continue;
                        }
                        if(username.length() < 3) {
                            cout << "| [ERROR] Username must be at least 3 characters!" << endl;
                            continue;
                        }
                        if(User::usernameExists(username)) {
                            cout << "| [ERROR] Username already exists!" << endl;
                            continue;
                        }
                        validUsername = true;
                    } while(!validUsername);
                    
                    // Password validation
                    bool validPassword = false;
                    do {
                        cout << "| Enter Password: ";
                        getline(cin, password);
                        if(password.empty()) {
                            cout << "| [ERROR] Password cannot be empty!" << endl;
                            continue;
                        }
                        if(password.length() < 8) {
                            cout << "| [ERROR] Password must be at least 8 characters!" << endl;
                            continue;
                        }
                        bool hasLetter = false, hasDigit = false;
                        for(char c : password) {
                            if(isalpha(c)) hasLetter = true;
                            if(isdigit(c)) hasDigit = true;
                        }
                        if(!hasLetter || !hasDigit) {
                            cout << "| [ERROR] Password must contain both letters and numbers!" << endl;
                            continue;
                        }
                        validPassword = true;
                    } while(!validPassword);
                    
                    // Age validation
                    bool validAge = false;
                    do {
                        cout << "| Enter Age: ";
                        while (!(cin >> age)) {
                            cin.clear();
                            cin.ignore(1000, '\n');
                            cout << "| [ERROR] Invalid input! Please enter a number: ";
                        }
                        cin.ignore();
                        if(age < 18 || age > 65) {
                            cout << "| [ERROR] Age must be between 18 and 65!" << endl;
                        } else {
                            validAge = true;
                        }
                    } while(!validAge);
                    
                    // Gender validation
                    bool validGender = false;
                    do {
                        cout << "| Enter Gender (Male/Female/Other): ";
                        getline(cin, gender);
                        if(gender.empty()) {
                            cout << "| [ERROR] Gender cannot be empty!" << endl;
                            continue;
                        }
                        if(gender != "Male" && gender != "Female" && gender != "Other") {
                            cout << "| [ERROR] Invalid gender! Enter 'Male', 'Female', or 'Other'." << endl;
                            continue;
                        }
                        validGender = true;
                    } while(!validGender);
                    
                    // Position validation
                    bool validPosition = false;
                    do {
                        cout << "| Enter Position: ";
                        getline(cin, position);
                        if(position.empty()) {
                            cout << "| [ERROR] Position cannot be empty!" << endl;
                            continue;
                        }
                        if(position.length() < 2) {
                            cout << "| [ERROR] Position must be at least 2 characters!" << endl;
                            continue;
                        }
                        validPosition = true;
                    } while(!validPosition);
                    
                    // Department validation
                    bool validDepartment = false;
                    do {
                        cout << "| Enter Department: ";
                        getline(cin, department);
                        if(department.empty()) {
                            cout << "| [ERROR] Department cannot be empty!" << endl;
                            continue;
                        }
                        if(department.length() < 2) {
                            cout << "| [ERROR] Department must be at least 2 characters!" << endl;
                            continue;
                        }
                        validDepartment = true;
                    } while(!validDepartment);
                    
                    // Salary validation
                    bool validSalary = false;
                    do {
                        cout << "| Enter Salary: ";
                        while (!(cin >> salary)) {
                            cin.clear();
                            cin.ignore(1000, '\n');
                            cout << "| [ERROR] Invalid input! Please enter a number: ";
                        }
                        cin.ignore();
                        if(salary <= 0) {
                            cout << "| [ERROR] Salary must be greater than 0!" << endl;
                        } else {
                            validSalary = true;
                        }
                    } while(!validSalary);
                    
                    Employee* emp = new Employee(id, name, email, phone, username, password,
                                                age, gender, position, department, salary);
                    emp->saveToFile();
                    
                    cout << "| [SUCCESS] Employee registered successfully!" << endl;
                    cout << "| Your Employee ID: " << id << endl;
                    cout << "+---------------------------------------------+" << endl;
                    delete emp;
                } catch(exception& e) {
                    cout << "\n[ERROR] " << e.what() << endl;
                }
                break;
            }
            case 3: {
                // Client Sign Up
                try {
                    int id = User::getNextUserID();
                    string name, email, phone, username, password;
                    string companyName, country, contractDetails;
                    
                    cout << "\n+---------------------------------------------+" << endl;
                    cout << "|        CLIENT REGISTRATION                 |" << endl;
                    cout << "+---------------------------------------------+" << endl;
                    
                    // Name validation
                    bool validName = false;
                    do {
                        cout << "| Enter Full Name: ";
                        getline(cin, name);
                        if(name.empty()) {
                            cout << "| [ERROR] Name cannot be empty!" << endl;
                            continue;
                        }
                        bool isValid = true;
                        if(name.length() < 2) isValid = false;
                        for(char c : name) {
                            if(!isalpha(c) && !isspace(c)) {
                                isValid = false;
                                break;
                            }
                        }
                        if(isValid) {
                            validName = true;
                        } else {
                            cout << "| [ERROR] Invalid name! Use only letters and spaces (min 2 chars)." << endl;
                        }
                    } while(!validName);
                    
                    // Email validation
                    bool validEmail = false;
                    do {
                        cout << "| Enter Email: ";
                        getline(cin, email);
                        if(email.empty()) {
                            cout << "| [ERROR] Email cannot be empty!" << endl;
                            continue;
                        }
                        size_t atPos = email.find('@');
                        size_t dotPos = email.find('.', atPos);
                        bool isValid = (atPos != string::npos && dotPos != string::npos && 
                                       atPos > 0 && dotPos > atPos + 1 && dotPos < email.length() - 1);
                        if(isValid) {
                            validEmail = true;
                        } else {
                            cout << "| [ERROR] Invalid email! Use user@domain.com" << endl;
                        }
                    } while(!validEmail);
                    
                    // Phone validation
                    bool validPhone = false;
                    do {
                        cout << "| Enter Phone: ";
                        getline(cin, phone);
                        if(phone.empty()) {
                            cout << "| [ERROR] Phone cannot be empty!" << endl;
                            continue;
                        }
                        bool isValid = true;
                        if(phone.length() != 11) isValid = false;
                        for(char c : phone) {
                            if(!isdigit(c)) {
                                isValid = false;
                                break;
                            }
                        }
                        if(phone[0] != '0' || phone[1] != '3') isValid = false;
                        
                        if(isValid) {
                            validPhone = true;
                        } else {
                            cout << "| [ERROR] Invalid phone! Must be 11 digits starting with 03" << endl;
                        }
                    } while(!validPhone);
                    
                    // Username validation
                    bool validUsername = false;
                    do {
                        cout << "| Enter Username: ";
                        getline(cin, username);
                        if(username.empty()) {
                            cout << "| [ERROR] Username cannot be empty!" << endl;
                            continue;
                        }
                        if(username.length() < 3) {
                            cout << "| [ERROR] Username must be at least 3 characters!" << endl;
                            continue;
                        }
                        if(User::usernameExists(username)) {
                            cout << "| [ERROR] Username already exists!" << endl;
                            continue;
                        }
                        validUsername = true;
                    } while(!validUsername);
                    
                    // Password validation
                    bool validPassword = false;
                    do {
                        cout << "| Enter Password: ";
                        getline(cin, password);
                        if(password.empty()) {
                            cout << "| [ERROR] Password cannot be empty!" << endl;
                            continue;
                        }
                        if(password.length() < 8) {
                            cout << "| [ERROR] Password must be at least 8 characters!" << endl;
                            continue;
                        }
                        bool hasLetter = false, hasDigit = false;
                        for(char c : password) {
                            if(isalpha(c)) hasLetter = true;
                            if(isdigit(c)) hasDigit = true;
                        }
                        if(!hasLetter || !hasDigit) {
                            cout << "| [ERROR] Password must contain both letters and numbers!" << endl;
                            continue;
                        }
                        validPassword = true;
                    } while(!validPassword);
                    
                    // Company name validation
                    bool validCompany = false;
                    do {
                        cout << "| Enter Company Name: ";
                        getline(cin, companyName);
                        if(companyName.empty()) {
                            cout << "| [ERROR] Company name cannot be empty!" << endl;
                            continue;
                        }
                        if(companyName.length() < 2) {
                            cout << "| [ERROR] Company name must be at least 2 characters!" << endl;
                            continue;
                        }
                        validCompany = true;
                    } while(!validCompany);
                    
                    // Country validation
                    bool validCountry = false;
                    do {
                        cout << "| Enter Country: ";
                        getline(cin, country);
                        if(country.empty()) {
                            cout << "| [ERROR] Country cannot be empty!" << endl;
                            continue;
                        }
                        bool isValid = true;
                        if(country.length() < 2) isValid = false;
                        for(char c : country) {
                            if(!isalpha(c) && !isspace(c)) {
                                isValid = false;
                                break;
                            }
                        }
                        if(isValid) {
                            validCountry = true;
                        } else {
                            cout << "| [ERROR] Invalid country! Use only letters and spaces." << endl;
                        }
                    } while(!validCountry);
                    
                    // Contract details validation
                    bool validContract = false;
                    do {
                        cout << "| Enter Contract Details: ";
                        getline(cin, contractDetails);
                        if(contractDetails.empty()) {
                            cout << "| [ERROR] Contract details cannot be empty!" << endl;
                            continue;
                        }
                        if(contractDetails.length() < 10) {
                            cout << "| [ERROR] Contract details must be at least 10 characters!" << endl;
                            continue;
                        }
                        validContract = true;
                    } while(!validContract);
                    
                    Client* client = new Client(id, name, email, phone, username, password,
                                               companyName, country, contractDetails);
                    client->saveToFile();
                    
                    cout << "| [SUCCESS] Client registered successfully!" << endl;
                    cout << "| Your Client ID: " << id << endl;
                    cout << "+---------------------------------------------+" << endl;
                    delete client;
                } catch(exception& e) {
                    cout << "\n[ERROR] " << e.what() << endl;
                }
                break;
            }
            case 4:
                cout << "\nReturning to Main Menu..." << endl;
                return;
            default:
                cout << "\n[ERROR] Invalid choice!" << endl;
        }
    } while(choice != 4);
}
void signIn() {
    string username, password;
    UserRole role;
    int userID;
    int attempts = 0;
    const int MAX_ATTEMPTS = 3;
    
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|              SIGN IN                       |" << endl;
    cout << "+---------------------------------------------+" << endl;
    
    // Username validation
    bool validUsername = false;
    do {
        cout << "| Username: ";
        getline(cin, username);
        
        // Trim whitespace
        size_t start = username.find_first_not_of(" \t\n\r");
        size_t end = username.find_last_not_of(" \t\n\r");
        if(start != string::npos) {
            username = username.substr(start, end - start + 1);
        } else {
            username = "";
        }
        
        if(username.empty()) {
            cout << "| [ERROR] Username cannot be empty!" << endl;
            continue;
        }
        if(username.length() < 3) {
            cout << "| [ERROR] Username must be at least 3 characters!" << endl;
            continue;
        }
        // Check for spaces in username
        if(username.find(' ') != string::npos) {
            cout << "| [ERROR] Username cannot contain spaces!" << endl;
            continue;
        }
        validUsername = true;
    } while(!validUsername);
    
    // Password validation
    bool validPassword = false;
    do {
        cout << "| Password: ";
        getline(cin, password);
        
        // Trim whitespace
        size_t start = password.find_first_not_of(" \t\n\r");
        size_t end = password.find_last_not_of(" \t\n\r");
        if(start != string::npos) {
            password = password.substr(start, end - start + 1);
        } else {
            password = "";
        }
        
        if(password.empty()) {
            cout << "| [ERROR] Password cannot be empty!" << endl;
            continue;
        }
        if(password.length() < 8) {
            cout << "| [ERROR] Password must be at least 8 characters!" << endl;
            continue;
        }
        validPassword = true;
    } while(!validPassword);
    
    cout << "+---------------------------------------------+" << endl;
    
    // Authentication with attempt limit
    bool authenticated = false;
    do {
        attempts++;
        if(User::authenticate(username, password, role, userID)) {
            authenticated = true;
            break;
        } else {
            if(attempts < MAX_ATTEMPTS) {
                cout << "\n[ERROR] Invalid username or password! Attempt " << attempts << " of " << MAX_ATTEMPTS << endl;
                cout << "  Please try again." << endl;
                
                // Re-enter credentials
                cout << "\n+---------------------------------------------+" << endl;
                cout << "|              SIGN IN                       |" << endl;
                cout << "+---------------------------------------------+" << endl;
                
                // Username re-entry
                validUsername = false;
                do {
                    cout << "| Username: ";
                    getline(cin, username);
                    
                    size_t start = username.find_first_not_of(" \t\n\r");
                    size_t end = username.find_last_not_of(" \t\n\r");
                    if(start != string::npos) {
                        username = username.substr(start, end - start + 1);
                    } else {
                        username = "";
                    }
                    
                    if(username.empty()) {
                        cout << "| [ERROR] Username cannot be empty!" << endl;
                        continue;
                    }
                    if(username.length() < 3) {
                        cout << "| [ERROR] Username must be at least 3 characters!" << endl;
                        continue;
                    }
                    if(username.find(' ') != string::npos) {
                        cout << "| [ERROR] Username cannot contain spaces!" << endl;
                        continue;
                    }
                    validUsername = true;
                } while(!validUsername);
                
                // Password re-entry
                validPassword = false;
                do {
                    cout << "| Password: ";
                    getline(cin, password);
                    
                    size_t start = password.find_first_not_of(" \t\n\r");
                    size_t end = password.find_last_not_of(" \t\n\r");
                    if(start != string::npos) {
                        password = password.substr(start, end - start + 1);
                    } else {
                        password = "";
                    }
                    
                    if(password.empty()) {
                        cout << "| [ERROR] Password cannot be empty!" << endl;
                        continue;
                    }
                    if(password.length() < 8) {
                        cout << "| [ERROR] Password must be at least 8 characters!" << endl;
                        continue;
                    }
                    validPassword = true;
                } while(!validPassword);
                
                cout << "+---------------------------------------------+" << endl;
            }
        }
    } while(!authenticated && attempts < MAX_ATTEMPTS);
    
    if(!authenticated) {
        cout << "\n+---------------------------------------------+" << endl;
        cout << "| [ERROR] Too many failed attempts!            |" << endl;
        cout << "| Please try again later.                     |" << endl;
        cout << "+---------------------------------------------+" << endl;
        return;
    }
    
    // Login successful
    cout << "\n+---------------------------------------------+" << endl;
    cout << "| [SUCCESS] Login successful!                 |" << endl;
    cout << "| Welcome back, " << username << "!               |" << endl;
    cout << "+---------------------------------------------+" << endl;
    
    // Role-based dashboard loading with validation
    switch(role) {
        case ROLE_ADMIN: {
            try {
                Admin admin;
                if(admin.loadFromFile(userID)) {
                    admin.showDashboard();
                } else {
                    cout << "\n[ERROR] Failed to load admin data!" << endl;
                }
            } catch(exception& e) {
                cout << "\n[ERROR] " << e.what() << endl;
            }
            break;
        }
        case ROLE_EMPLOYEE: {
            try {
                Employee emp;
                if(emp.loadFromFile(userID)) {
                    emp.showDashboard();
                } else {
                    cout << "\n[ERROR] Failed to load employee data!" << endl;
                }
            } catch(exception& e) {
                cout << "\n[ERROR] " << e.what() << endl;
            }
            break;
        }
        case ROLE_CLIENT: {
            try {
                Client client;
                if(client.loadFromFile(userID)) {
                    client.showDashboard();
                } else {
                    cout << "\n[ERROR] Failed to load client data!" << endl;
                }
            } catch(exception& e) {
                cout << "\n[ERROR] " << e.what() << endl;
            }
            break;
        }
        default: {
            cout << "\n[ERROR] Invalid user role detected!" << endl;
            cout << "Please contact system administrator." << endl;
            break;
        }
    }
}


int main() {
    // Create data directory
    createDataDirectory();
    
    // Set initial user ID from existing records
    // This would normally read from file to get last ID
    
    int choice;
    int invalidAttempts = 0;
    const int MAX_INVALID_ATTEMPTS = 5;
    
    cout << "\n+===============================================+" << endl;
    cout << "|  WELCOME TO SOFTWARE HOUSE MANAGEMENT SYSTEM  |" << endl;
    cout << "+===============================================+" << endl;
    
    do {
        displayMainMenu();
        cout << "  Enter your choice (1-3): ";
        
        // Input validation
        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            invalidAttempts++;
            cout << "\n+---------------------------------------------+" << endl;
            cout << "|  [ERROR] Invalid input! Please enter a number. |" << endl;
            if(invalidAttempts >= MAX_INVALID_ATTEMPTS) {
                cout << "|  [ERROR] Too many invalid attempts! Exiting... |" << endl;
                cout << "+---------------------------------------------+" << endl;
                return 0;
            }
            cout << "|  Attempts remaining: " << (MAX_INVALID_ATTEMPTS - invalidAttempts) << " |" << endl;
            cout << "+---------------------------------------------+" << endl;
            displayMainMenu();
            cout << "  Enter your choice (1-3): ";
        }
        cin.ignore();
        
        // Validate choice range
        if(choice < 1 || choice > 3) {
            invalidAttempts++;
            cout << "\n+---------------------------------------------+" << endl;
            cout << "|  [ERROR] Invalid choice! Please enter 1-3.  |" << endl;
            if(invalidAttempts >= MAX_INVALID_ATTEMPTS) {
                cout << "|  [ERROR] Too many invalid attempts! Exiting... |" << endl;
                cout << "+---------------------------------------------+" << endl;
                return 0;
            }
            cout << "|  Attempts remaining: " << (MAX_INVALID_ATTEMPTS - invalidAttempts) << " |" << endl;
            cout << "+---------------------------------------------+" << endl;
            continue;
        }
        
        // Reset invalid attempts on valid choice
        invalidAttempts = 0;
        
        switch(choice) {
            case 1: {
                cout << "\n+---------------------------------------------+" << endl;
                cout << "|         NAVIGATING TO SIGN UP              |" << endl;
                cout << "+---------------------------------------------+" << endl;
                
                // Validate sign up process
                try {
                    signUp();
                    cout << "\n[INFO] Returned to main menu." << endl;
                } catch(exception& e) {
                    cout << "\n[ERROR] Sign up failed: " << e.what() << endl;
                }
                break;
            }
            case 2: {
                cout << "\n+---------------------------------------------+" << endl;
                cout << "|         NAVIGATING TO SIGN IN              |" << endl;
                cout << "+---------------------------------------------+" << endl;
                
                // Validate sign in process
                try {
                    signIn();
                    cout << "\n[INFO] Returned to main menu." << endl;
                } catch(exception& e) {
                    cout << "\n[ERROR] Sign in failed: " << e.what() << endl;
                }
                break;
            }
            case 3: {
                // Validate exit confirmation
                char confirm;
                bool validConfirm = false;
                do {
                    cout << "\n+---------------------------------------------+" << endl;
                    cout << "|  Are you sure you want to exit? (Y/N): ";
                    cin >> confirm;
                    cin.ignore();
                    
                    confirm = toupper(confirm);
                    if(confirm == 'Y' || confirm == 'N') {
                        validConfirm = true;
                    } else {
                        cout << "|  [ERROR] Invalid input! Please enter Y or N. |" << endl;
                    }
                } while(!validConfirm);
                
                if(confirm == 'Y') {
                    cout << "\n+===============================================+" << endl;
                    cout << "|     Thank you for using our system!          |" << endl;
                    cout << "|            Goodbye!                     |" << endl;
                    cout << "|     Have a great day!                       |" << endl;
                    cout << "+===============================================+" << endl;
                } else {
                    cout << "\n[INFO] Exit cancelled. Returning to menu..." << endl;
                    // Reset choice to continue loop
                    choice = 0;
                }
                break;
            }
            default: {
                // This should never execute due to range validation above
                cout << "\n[ERROR] Unexpected error! Please try again." << endl;
                break;
            }
        }
        
        // Check if user wants to exit
        if(choice == 3) {
            // Already handled in case 3 with confirmation
            // If confirmation was N, choice will be 0 to continue
            if(choice == 0) {
                choice = 0; // Continue loop
            }
        }
        
    } while(choice != 3);
    
    return 0;
}