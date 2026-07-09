#include "attendance.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <stdexcept>

// Default Constructor
Attendance::Attendance() {
    employeeID = 0;
    date = "";
    checkInTime = "";
    checkOutTime = "";
    status = ATTENDANCE_ABSENT;
    totalHours = 0.0;
}

// Parameterized Constructor
Attendance::Attendance(int empID, string date, string checkIn, string checkOut) {
    this->employeeID = empID;
    this->date = date;
    this->checkInTime = checkIn;
    this->checkOutTime = checkOut;
    calculateHours();
    determineStatus();
}

// Destructor
Attendance::~Attendance() {}

// Getters
int Attendance::getEmployeeID() const { return employeeID; }
string Attendance::getDate() const { return date; }
string Attendance::getCheckInTime() const { return checkInTime; }
string Attendance::getCheckOutTime() const { return checkOutTime; }

string Attendance::getStatusString() const {
    switch(status) {
        case ATTENDANCE_PRESENT: return "PRESENT";
        case ATTENDANCE_ABSENT: return "ABSENT";
        case ATTENDANCE_LATE: return "LATE";
        case ATTENDANCE_HALF_DAY: return "HALF_DAY";
        case ATTENDANCE_LEAVE: return "LEAVE";
        default: return "UNKNOWN";
    }
}

AttendanceStatus Attendance::getStatus() const { return status; }
double Attendance::getTotalHours() const { return totalHours; }

// Setters
void Attendance::setCheckInTime(string time) {
    checkInTime = time;
    calculateHours();
    determineStatus();
}

void Attendance::setCheckOutTime(string time) {
    checkOutTime = time;
    calculateHours();
    determineStatus();
}

// Business Logic
void Attendance::calculateHours() {
    if(checkInTime.empty() || checkOutTime.empty()) {
        totalHours = 0.0;
        return;
    }
    
    try {
        int inHour = stoi(checkInTime.substr(0, 2));
        int inMin = stoi(checkInTime.substr(3, 2));
        int outHour = stoi(checkOutTime.substr(0, 2));
        int outMin = stoi(checkOutTime.substr(3, 2));
        
        double startMinutes = inHour * 60 + inMin;
        double endMinutes = outHour * 60 + outMin;
        
        totalHours = (endMinutes - startMinutes) / 60;
        if(totalHours < 0) {
            totalHours += 24; // Cross midnight
        }
    } catch(...) {
        totalHours = 0.0;
    }
}

void Attendance::determineStatus() {
    if(checkInTime.empty() && checkOutTime.empty()) {
        status = ATTENDANCE_ABSENT;
        return;
    }
    
    try {
        int inHour = stoi(checkInTime.substr(0, 2));
        
        if(inHour >= 10) {
            status = ATTENDANCE_LATE;
        } else if(totalHours < 4) {
            status = ATTENDANCE_HALF_DAY;
        } else if(totalHours >= 4 && totalHours <= 12) {
            status = ATTENDANCE_PRESENT;
        } else if(totalHours > 12) {
            status = ATTENDANCE_PRESENT;
        } else {
            status = ATTENDANCE_PRESENT;
        }
    } catch(...) {
        status = ATTENDANCE_PRESENT;
    }
}

void Attendance::displayDetails() const {
    cout << " Date: " << date << endl;
    cout << "   Check-in: " << checkInTime << endl;
    cout << "   Check-out: " << checkOutTime << endl;
    cout << "   Status: " << getStatusString() << endl;
    cout << "   Hours: " << fixed << setprecision(1) << totalHours << endl;
}

// File Operations
void Attendance::saveToFile() const {
    ofstream file("data/attendance.txt", ios::app);
    if(file.is_open()) {
        file << employeeID << "|" << date << "|" << checkInTime << "|"
             << checkOutTime << "|" << (int)status << "|" << totalHours << endl;
        file.close();
    }
}

//  Static method implementation
vector<Attendance*> Attendance::loadEmployeeAttendance(int employeeID) {
    vector<Attendance*> records;
    ifstream file("data/attendance.txt");
    if(!file.is_open()) return records;
    
    string line;
    while(getline(file, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;
        while(getline(ss, token, '|')) {
            tokens.push_back(token);
        }
        
        if(tokens.size() >= 6 && stoi(tokens[0]) == employeeID) {
            Attendance* a = new Attendance();
            a->employeeID = stoi(tokens[0]);
            a->date = tokens[1];
            a->checkInTime = tokens[2];
            a->checkOutTime = tokens[3];
            a->status = (AttendanceStatus)stoi(tokens[4]);
            a->totalHours = stod(tokens[5]);
            records.push_back(a);
        }
    }
    file.close();
    return records;
}