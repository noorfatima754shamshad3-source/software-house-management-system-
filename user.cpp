#include "user.h"
#include <fstream>
#include <sstream>
#include <ctime>
#include <stdexcept>

// Static member initialization
static int nextUserID = 1;

// Default Constructor
User::User() {
    userID = 0;
    fullName = "";
    email = "";
    phone = "";
    username = "";
    password = "";
    role = ROLE_EMPLOYEE;
    joiningDate = "";
}

// Parameterized Constructor
User::User(int id, string name, string email, string phone,
           string username, string password, UserRole role) {
    this->userID = id;
    this->fullName = name;
    this->email = email;
    this->phone = phone;
    this->username = username;
    this->password = password;
    this->role = role;
    
    time_t now = time(0);
    joiningDate = ctime(&now);
    joiningDate.pop_back(); // Remove newline
}

// Destructor
User::~User() {}

// Getters
int User::getUserID() const { return userID; }
string User::getFullName() const { return fullName; }
string User::getEmail() const { return email; }
string User::getPhone() const { return phone; }
string User::getUsername() const { return username; }
string User::getPassword() const { return password; }
UserRole User::getRole() const { return role; }
string User::getJoiningDate() const { return joiningDate; }

string User::getRoleString() const {
    switch(role) {
        case ROLE_ADMIN: return "Admin";
        case ROLE_EMPLOYEE: return "Employee";
        case ROLE_CLIENT: return "Client";
        default: return "Unknown";
    }
}

// Setters with Validation
void User::setFullName(string name) {
    if(name.empty()) throw invalid_argument("Name cannot be empty!");
    fullName = name;
}

void User::setEmail(string email) {
    if(email.find('@') == string::npos) {
        throw invalid_argument("Invalid email format!");
    }
    this->email = email;
}

void User::setPhone(string phone) {
    if(phone.length() < 10) {
        throw invalid_argument("Phone must be at least 10 digits!");
    }
    this->phone = phone;
}

void User::setPassword(string password) {
    if(password.length() < 4) {
        throw invalid_argument("Password must be at least 4 characters!");
    }
    this->password = password;
}

// Static methods
int User::getNextUserID() { return nextUserID++; }
void User::setNextUserID(int id) { nextUserID = id; }

bool User::authenticate(string username, string password, UserRole& role, int& id) {
    ifstream file("data/users.txt");
    if(!file.is_open()) return false;
    
    string line;
    while(getline(file, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;
        while(getline(ss, token, '|')) {
            tokens.push_back(token);
        }
        
        if(tokens.size() >= 7) {
            if(tokens[4] == username && tokens[5] == password) {
                id = stoi(tokens[0]);
                role = (UserRole)stoi(tokens[6]);
                file.close();
                return true;
            }
        }
    }
    file.close();
    return false;
}

bool User::usernameExists(string username) {
    ifstream file("data/users.txt");
    if(!file.is_open()) return false;
    
    string line;
    while(getline(file, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;
        while(getline(ss, token, '|')) {
            tokens.push_back(token);
        }
        
        if(tokens.size() >= 5 && tokens[4] == username) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

// Operator Overloading
ostream& operator<<(ostream& os, const User& user) {
    os << "ID: " << user.userID << endl;
    os << "Name: " << user.fullName << endl;
    os << "Email: " << user.email << endl;
    os << "Phone: " << user.phone << endl;
    os << "Role: " << user.getRoleString() << endl;
    return os;
}

bool User::operator==(const User& other) const {
    return this->userID == other.userID;
}