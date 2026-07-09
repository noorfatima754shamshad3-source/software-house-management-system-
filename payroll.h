#ifndef PAYROLL_H
#define PAYROLL_H

#include <iostream>
#include <string>
#include <vector>  
using namespace std;

class Employee;

class Payroll {
private:
    int payrollID;
    int employeeID;
    string month;
    int year;
    double baseSalary;
    double bonus;
    double deductions;
    double attendanceBonus;
    double totalSalary;
    bool isGenerated;

public:
    // Constructors
    Payroll();
    Payroll(int id, int empID, string month, int year, double baseSalary);
    ~Payroll();

    // Getters
    int getPayrollID() const;
    int getEmployeeID() const;
    string getMonth() const;
    int getYear() const;
    double getBaseSalary() const;
    double getBonus() const;
    double getDeductions() const;
    double getAttendanceBonus() const;
    double getTotalSalary() const;
    bool getIsGenerated() const;

    // Setters
    void setBonus(double bonus);
    void setDeductions(double deductions);
    void setAttendanceBonus(double bonus);

    // Business Logic
    void calculateTotal();
    void generatePayroll();
    void displayDetails() const;

    // File Operations
    void saveToFile() const;
    static vector<Payroll*> loadEmployeePayroll(int employeeID);
    static Payroll* searchPayroll(vector<Payroll*>& payrolls, int id);
    static int getNextPayrollID();
    static void setNextPayrollID(int id);
};

#endif