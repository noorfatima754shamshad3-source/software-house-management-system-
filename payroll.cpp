#include "payroll.h"
#include "employee.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <stdexcept>

//  Static member initialization
static int nextPayrollID = 1;

// Default Constructor
Payroll::Payroll() {
    payrollID = 0;
    employeeID = 0;
    month = "";
    year = 0;
    baseSalary = 0.0;
    bonus = 0.0;
    deductions = 0.0;
    attendanceBonus = 0.0;
    totalSalary = 0.0;
    isGenerated = false;
}

// Parameterized Constructor
Payroll::Payroll(int id, int empID, string month, int year, double baseSalary) {
    this->payrollID = id;
    this->employeeID = empID;
    this->month = month;
    this->year = year;
    this->baseSalary = baseSalary;
    this->bonus = 0.0;
    this->deductions = 0.0;
    this->attendanceBonus = 0.0;
    this->totalSalary = 0.0;
    this->isGenerated = false;
}

// Destructor
Payroll::~Payroll() {}

// Getters
int Payroll::getPayrollID() const { return payrollID; }
int Payroll::getEmployeeID() const { return employeeID; }
string Payroll::getMonth() const { return month; }
int Payroll::getYear() const { return year; }
double Payroll::getBaseSalary() const { return baseSalary; }
double Payroll::getBonus() const { return bonus; }
double Payroll::getDeductions() const { return deductions; }
double Payroll::getAttendanceBonus() const { return attendanceBonus; }
double Payroll::getTotalSalary() const { return totalSalary; }
bool Payroll::getIsGenerated() const { return isGenerated; }

// Setters with Validation
void Payroll::setBonus(double bonus) {
    if(bonus < 0) throw invalid_argument("Bonus cannot be negative!");
    this->bonus = bonus;
}

void Payroll::setDeductions(double deductions) {
    if(deductions < 0) throw invalid_argument("Deductions cannot be negative!");
    this->deductions = deductions;
}

void Payroll::setAttendanceBonus(double bonus) {
    if(bonus < 0) throw invalid_argument("Attendance bonus cannot be negative!");
    this->attendanceBonus = bonus;
}

// Business Logic
void Payroll::calculateTotal() {
    totalSalary = baseSalary + bonus + attendanceBonus - deductions;
    if(totalSalary < 0) totalSalary = 0;
}

void Payroll::generatePayroll() {
    calculateTotal();
    isGenerated = true;
}


void Payroll::displayDetails() const {
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         PAYROLL DETAILS                    |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| ID             : " << payrollID << endl;
    cout << "| Employee ID    : " << employeeID << endl;
    cout << "| Month          : " << month << " " << year << endl;
    cout << "| Base Salary    : $" << fixed << setprecision(2) << baseSalary << endl;
    cout << "| Bonus          : $" << fixed << setprecision(2) << bonus << endl;
    cout << "| Attendance Bonus: $" << fixed << setprecision(2) << attendanceBonus << endl;
    cout << "| Deductions     : $" << fixed << setprecision(2) << deductions << endl;
    cout << "| Total Salary   : $" << fixed << setprecision(2) << totalSalary << endl;
    cout << "| Status         : " << (isGenerated ? "GENERATED" : "PENDING") << endl;
    cout << "+---------------------------------------------+" << endl;
}

// File Operations
void Payroll::saveToFile() const {
    ofstream file("data/payroll.txt", ios::app);
    if(file.is_open()) {
        file << payrollID << "|" << employeeID << "|" << month << "|"
             << year << "|" << baseSalary << "|" << bonus << "|"
             << deductions << "|" << attendanceBonus << "|"
             << totalSalary << "|" << (isGenerated ? 1 : 0) << endl;
        file.close();
    }
}

//  Static methods implementation
int Payroll::getNextPayrollID() { 
    return nextPayrollID++; 
}

void Payroll::setNextPayrollID(int id) { 
    nextPayrollID = id; 
}

// Load employee payroll records
vector<Payroll*> Payroll::loadEmployeePayroll(int employeeID) {
    vector<Payroll*> payrolls;
    ifstream file("data/payroll.txt");
    if(!file.is_open()) return payrolls;
    
    string line;
    while(getline(file, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;
        while(getline(ss, token, '|')) {
            tokens.push_back(token);
        }
        
        if(tokens.size() >= 10 && stoi(tokens[1]) == employeeID) {
            Payroll* p = new Payroll();
            p->payrollID = stoi(tokens[0]);
            p->employeeID = stoi(tokens[1]);
            p->month = tokens[2];
            p->year = stoi(tokens[3]);
            p->baseSalary = stod(tokens[4]);
            p->bonus = stod(tokens[5]);
            p->deductions = stod(tokens[6]);
            p->attendanceBonus = stod(tokens[7]);
            p->totalSalary = stod(tokens[8]);
            p->isGenerated = stoi(tokens[9]) == 1;
            payrolls.push_back(p);
        }
    }
    file.close();
    return payrolls;
}

// Search payroll by ID
Payroll* Payroll::searchPayroll(vector<Payroll*>& payrolls, int id) {
    for(Payroll* p : payrolls) {
        if(p->getPayrollID() == id) {
            return p;
        }
    }
    return nullptr;
}