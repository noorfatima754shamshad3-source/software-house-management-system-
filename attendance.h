#ifndef ATTENDANCE_H
#define ATTENDANCE_H

#include <iostream>
#include <string>
#include <vector> 
using namespace std;  

enum AttendanceStatus {
    ATTENDANCE_PRESENT,
    ATTENDANCE_ABSENT,
    ATTENDANCE_LATE,
    ATTENDANCE_HALF_DAY,
    ATTENDANCE_LEAVE
};

class Attendance {
private:
    int employeeID;
    string date;
    string checkInTime;
    string checkOutTime;
    AttendanceStatus status;
    double totalHours;

public:
    // Constructors
    Attendance();
    Attendance(int empID, string date, string checkIn, string checkOut);
    ~Attendance();

    // Getters
    int getEmployeeID() const;
    string getDate() const;
    string getCheckInTime() const;
    string getCheckOutTime() const;
    string getStatusString() const;
    AttendanceStatus getStatus() const;
    double getTotalHours() const;

    // Setters
    void setCheckInTime(string time);
    void setCheckOutTime(string time);

    // Business Logic
    void calculateHours();
    void determineStatus();
    void displayDetails() const;

    // File Operations
    void saveToFile() const;
    
    // - Static method returns vector
    static vector<Attendance*> loadEmployeeAttendance(int employeeID);
};

#endif