#include "person.h"
#include <fstream>
#include <stdexcept>

// Constructor
Person::Person(int id, string name, string email, string phone) {
    this->id = id;
    this->name = name;
    this->email = email;
    this->phone = phone;
}

// Destructor
Person::~Person() {
    // Virtual destructor implementation
}

// GETTERS
int Person::getId() const { return id; }
string Person::getName() const { return name; }
string Person::getEmail() const { return email; }
string Person::getPhone() const { return phone; }

// SETTERS with Validation
void Person::setName(string name) {
    if(name.empty()) {
        throw invalid_argument("Name cannot be empty!");
    }
    this->name = name;
}

void Person::setEmail(string email) {
    // Basic email validation
    if(email.find('@') == string::npos) {
        throw invalid_argument("Invalid email format!");
    }
    this->email = email;
}

void Person::setPhone(string phone) {
    if(phone.length() < 10) {
        throw invalid_argument("Phone number must be at least 10 digits!");
    }
    this->phone = phone;
}

void Person::sendNotification(string message) const {
    cout << " Sending notification to " << email << ": " << message << endl;
}