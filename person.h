#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <string>
using namespace std;

//  ABSTRACT BASE CLASS
class Person {
protected:
    int id;
    string name;
    string email;
    string phone;
    
public:
    // Constructor
    Person(int id = 0, string name = "", string email = "", string phone = "");
    
    // Virtual Destructor (important for polymorphism)
    virtual ~Person();
    
    // GETTERS (Encapsulation)
    int getId() const;
    string getName() const;
    string getEmail() const;
    string getPhone() const;
    
    // SETTERS (with validation)
    void setName(string name);
    void setEmail(string email);
    void setPhone(string phone);
    
    //  PURE VIRTUAL FUNCTIONS (Abstract)
    virtual void display() const = 0;
    virtual double calculateEarnings() const = 0;
    virtual void saveToFile() const = 0;
    virtual void loadFromFile() = 0;
    
    // Non-virtual function (will not be overridden)
    void sendNotification(string message) const;
};

#endif