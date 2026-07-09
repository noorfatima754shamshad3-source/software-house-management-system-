#include "employee.h"
#include "team.h"
#include "project.h"
#include "task.h"
#include "attendance.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <stdexcept>

// Default Constructor
Employee::Employee() : User() {
    age = 0;
    gender = "";
    position = "";
    department = "";
    salary = 0.0;
    assignedTeam = nullptr;
}

// Parameterized Constructor
Employee::Employee(int id, string name, string email, string phone,
                   string username, string password, int age, string gender,
                   string position, string department, double salary)
    : User(id, name, email, phone, username, password, ROLE_EMPLOYEE) {
    this->age = age;
    this->gender = gender;
    this->position = position;
    this->department = department;
    this->salary = salary;
    this->assignedTeam = nullptr;
}

// Destructor
Employee::~Employee() {
    for(Attendance* a : attendanceRecords) {
        delete a;
    }
    attendanceRecords.clear();
}

// Getters
int Employee::getAge() const { return age; }
string Employee::getGender() const { return gender; }
string Employee::getPosition() const { return position; }
string Employee::getDepartment() const { return department; }
double Employee::getSalary() const { return salary; }
vector<string> Employee::getSkills() const { return skills; }
Team* Employee::getAssignedTeam() const { return assignedTeam; }
int Employee::getProjectCount() const { return assignedProjects.size(); }
int Employee::getTaskCount() const { return assignedTasks.size(); }

// Setters
void Employee::setAge(int age) {
    if(age < 18 || age > 65) {
        throw invalid_argument("Age must be between 18 and 65!");
    }
    this->age = age;
}

void Employee::setGender(string gender) {
    if(gender != "Male" && gender != "Female" && gender != "Other") {
        throw invalid_argument("Invalid gender!");
    }
    this->gender = gender;
}

void Employee::setPosition(string position) {
    if(position.empty()) throw invalid_argument("Position cannot be empty!");
    this->position = position;
}

void Employee::setDepartment(string department) {
    if(department.empty()) throw invalid_argument("Department cannot be empty!");
    this->department = department;
}

void Employee::setSalary(double salary) {
    if(salary < 0) throw invalid_argument("Salary cannot be negative!");
    this->salary = salary;
}

void Employee::addSkill(string skill) {
    if(!skill.empty()) {
        skills.push_back(skill);
    }
}

void Employee::removeSkill(string skill) {
    auto it = find(skills.begin(), skills.end(), skill);
    if(it != skills.end()) {
        skills.erase(it);
    }
}



void Employee::displayProfile() const {
    cout << "\n============================================" << endl;
    cout << "||         EMPLOYEE PROFILE                ||" << endl;
    cout << "============================================" << endl;
    cout << "|| ID          : " << userID << endl;
    cout << "|| Name        : " << fullName << endl;
    cout << "|| Email       : " << email << endl;
    cout << "|| Phone       : " << phone << endl;
    cout << "|| Age         : " << age << endl;
    cout << "|| Gender      : " << gender << endl;
    cout << "|| Position    : " << position << endl;
    cout << "|| Department  : " << department << endl;
    cout << "|| Salary      : $" << salary << endl;
    cout << "|| Joining Date: " << joiningDate << endl;
    cout << "============================================" << endl;
}
void Employee::saveToFile() const {
    ofstream file("data/users.txt", ios::app);
    if(file.is_open()) {
        file << userID << "|" << fullName << "|" << email << "|"
             << phone << "|" << username << "|" << password << "|"
             << (int)role << "|" << age << "|" << gender << "|"
             << position << "|" << department << "|" << salary << endl;
        file.close();
    }
    
    ofstream empFile("data/employees.txt", ios::app);
    if(empFile.is_open()) {
        empFile << userID << "|" << fullName << "|" << email << "|"
                << phone << "|" << username << "|" << password << "|"
                << age << "|" << gender << "|" << position << "|"
                << department << "|" << salary << endl;
        empFile.close();
    }
}

bool Employee::loadFromFile(int id) {
    ifstream file("data/employees.txt");
    if(!file.is_open()) return false;
    
    string line;
    while(getline(file, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;
        while(getline(ss, token, '|')) {
            tokens.push_back(token);
        }
        
        if(tokens.size() >= 11 && stoi(tokens[0]) == id) {
            userID = stoi(tokens[0]);
            fullName = tokens[1];
            email = tokens[2];
            phone = tokens[3];
            username = tokens[4];
            password = tokens[5];
            age = stoi(tokens[6]);
            gender = tokens[7];
            position = tokens[8];
            department = tokens[9];
            salary = stod(tokens[10]);
            role = ROLE_EMPLOYEE;
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

// Business Logic
void Employee::assignProject(Project* project) {
    assignedProjects.push_back(project);
}

void Employee::removeProject(Project* project) {
    auto it = find(assignedProjects.begin(), assignedProjects.end(), project);
    if(it != assignedProjects.end()) {
        assignedProjects.erase(it);
    }
}

void Employee::assignTask(Task* task) {
    assignedTasks.push_back(task);
}

void Employee::updateTaskProgress(int taskID, string status) {
    for(Task* task : assignedTasks) {
        if(task->getTaskID() == taskID) {
            if(status == "COMPLETED") {
                task->markComplete();
            } else if(status == "IN_PROGRESS") {
                task->setStatus(TASK_IN_PROGRESS);
            } else if(status == "BLOCKED") {
                task->setStatus(TASK_BLOCKED);
            }
            cout << " Task " << taskID << " updated to: " << status << endl;
            return;
        }
    }
    cout << " Task not found!" << endl;
}

void Employee::markAttendance(string date, string checkIn, string checkOut) {
    Attendance* att = new Attendance(userID, date, checkIn, checkOut);
    attendanceRecords.push_back(att);
    att->saveToFile();
    cout << " Attendance marked for " << fullName << " on " << date << endl;
}

double Employee::calculateAttendancePercentage() const {
    if(attendanceRecords.empty()) {
        vector<Attendance*> loaded = Attendance::loadEmployeeAttendance(userID);
        if(loaded.empty()) return 0.0;
        int present = 0;
        for(Attendance* a : loaded) {
            if(a->getStatus() == ATTENDANCE_PRESENT) present++;
        }
        return (double)present / loaded.size() * 100;
    }
    
    int present = 0;
    for(Attendance* a : attendanceRecords) {
        if(a->getStatus() == ATTENDANCE_PRESENT) present++;
    }
    return (double)present / attendanceRecords.size() * 100;
}

//  FIXED: Changed STATUS_* to PROJECT_*
double Employee::calculateSalaryWithBonus() const {
    double total = salary;
    double attendance = calculateAttendancePercentage();
    
    if(attendance > 90) {
        total += 10000; // Attendance bonus
    }
    
    // Project completion bonus
    int completedProjects = 0;
    for(Project* p : assignedProjects) {
        if(p->getStatus() == PROJECT_COMPLETED || p->getStatus() == PROJECT_DELIVERED) {
            completedProjects++;
        }
    }
    total += completedProjects * 5000;
    
    return total;
}



void Employee::viewAttendanceRecord() const {
    vector<Attendance*> records = Attendance::loadEmployeeAttendance(userID);
    if(records.empty()) {
        cout << "\n No attendance records found!" << endl;
        return;
    }
    
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         ATTENDANCE RECORD                   |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Date       | Check-In | Check-Out | Status  |" << endl;
    cout << "+---------------------------------------------+" << endl;
    for(Attendance* a : records) {
        cout << "| " << a->getDate() << " | "
             << a->getCheckInTime() << " | "
             << a->getCheckOutTime() << " | "
             << a->getStatusString() << " |" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}



void Employee::viewAssignedProjects() const {
    if(assignedProjects.empty()) {
        cout << "\n No projects assigned!" << endl;
        return;
    }
    
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         ASSIGNED PROJECTS                   |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| ID  | Name               | Status          |" << endl;
    cout << "+---------------------------------------------+" << endl;
    for(Project* p : assignedProjects) {
        cout << "| " << p->getProjectID() << " | "
             << p->getProjectName() << " | "
             << p->getStatusString() << " |" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}


void Employee::viewAssignedTasks() const {
    if(assignedTasks.empty()) {
        cout << "\n No tasks assigned!" << endl;
        return;
    }
    
    cout << "\n+---------------------------------------------------+" << endl;
    cout << "|         ASSIGNED TASKS                            |" << endl;
    cout << "+---------------------------------------------------+" << endl;
    cout << "| ID  | Name               | Status        | Progress |" << endl;
    cout << "+---------------------------------------------------+" << endl;
    for(Task* t : assignedTasks) {
        cout << "| " << t->getTaskID() << " | "
             << t->getTaskName() << " | "
             << t->getStatusString() << " | "
             << t->getProgress() << "% |" << endl;
    }
    cout << "+---------------------------------------------------+" << endl;
}

void Employee::viewTeamInfo() const {
    if(!assignedTeam) {
        cout << " Not assigned to any team!" << endl;
        return;
    }
    assignedTeam->displayDetails();
}
void Employee::showDashboard() {
    int choice;
    do {
        cout << "\n+================================================+" << endl;
        cout << "|           EMPLOYEE DASHBOARD                  |" << endl;
        cout << "+================================================+" << endl;
        cout << "|  Welcome, " << setw(37) << fullName << " |" << endl;
        cout << "+------------------------------------------------+" << endl;
        cout << "|  [1] View Profile                             |" << endl;
        cout << "|  [2] Update Profile                           |" << endl;
        cout << "|  [3] View Assigned Projects                   |" << endl;
        cout << "|  [4] View Assigned Tasks                      |" << endl;
        cout << "|  [5] Update Task Progress                     |" << endl;
        cout << "|  [6] Mark Attendance                          |" << endl;
        cout << "|  [7] View Attendance Record                   |" << endl;
        cout << "|  [8] View Team Information                    |" << endl;
        cout << "|  [9] View Salary Details                      |" << endl;
        cout << "|  [0] Logout                                   |" << endl;
        cout << "+================================================+" << endl;
        cout << "  Enter your choice: ";
        
        // Menu input validation
        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "  [ERROR] Invalid input! Please enter a number (0-9): ";
        }
        cin.ignore();
        
        switch(choice) {
            case 1:
                displayProfile();
                break;
                
            case 2: {
                string name, email, phone;
                cout << "\n+---------------------------------------------+" << endl;
                cout << "|         UPDATE PROFILE                     |" << endl;
                cout << "+---------------------------------------------+" << endl;
                
                // Name validation
                bool validName = false;
                do {
                    cout << "| Enter New Name (" << fullName << "): ";
                    getline(cin, name);
                    if(name.empty()) {
                        cout << "| [INFO] Name cannot be empty! Keeping current name." << endl;
                        break;
                    }
                    // Validate name: only letters and spaces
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
                } while(!validName && !name.empty());
                if(validName) setFullName(name);
                
                // Email validation
                bool validEmail = false;
                do {
                    cout << "| Enter New Email (" << email << "): ";
                    getline(cin, email);
                    if(email.empty()) {
                        cout << "| [INFO] Email cannot be empty! Keeping current email." << endl;
                        break;
                    }
                    // Validate email: contains @ and .
                    size_t atPos = email.find('@');
                    size_t dotPos = email.find('.', atPos);
                    bool isValid = (atPos != string::npos && dotPos != string::npos && 
                                   atPos > 0 && dotPos > atPos + 1 && dotPos < email.length() - 1);
                    if(isValid) {
                        validEmail = true;
                    } else {
                        cout << "| [ERROR] Invalid email format! Use user@domain.com" << endl;
                    }
                } while(!validEmail && !email.empty());
                if(validEmail) setEmail(email);
                
                // Phone validation
                bool validPhone = false;
                do {
                    cout << "| Enter New Phone (" << phone << "): ";
                    getline(cin, phone);
                    if(phone.empty()) {
                        cout << "| [INFO] Phone cannot be empty! Keeping current phone." << endl;
                        break;
                    }
                    // Validate phone: exactly 11 digits, starts with 03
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
                } while(!validPhone && !phone.empty());
                if(validPhone) setPhone(phone);
                
                cout << "| [SUCCESS] Profile updated successfully!" << endl;
                cout << "+---------------------------------------------+" << endl;
                break;
            }
            
            case 3:
                if(assignedProjects.empty()) {
                    cout << "\n[INFO] No projects assigned to you yet!" << endl;
                } else {
                    viewAssignedProjects();
                }
                break;
                
            case 4:
                if(assignedTasks.empty()) {
                    cout << "\n[INFO] No tasks assigned to you yet!" << endl;
                } else {
                    viewAssignedTasks();
                }
                break;
                
            case 5: {
                if(assignedTasks.empty()) {
                    cout << "\n[INFO] No tasks assigned to update!" << endl;
                    break;
                }
                
                int taskId;
                int statusChoice;
                cout << "\n+---------------------------------------------+" << endl;
                cout << "|         UPDATE TASK PROGRESS               |" << endl;
                cout << "+---------------------------------------------+" << endl;
                
                // Display available tasks
                cout << "| Your Assigned Tasks:                        |" << endl;
                for(Task* t : assignedTasks) {
                    cout << "|   " << t->getTaskID() << ". " << t->getTaskName() 
                         << " [" << t->getStatusString() << "]" << endl;
                }
                
                // Task ID validation
                bool validTaskId = false;
                Task* selectedTask = nullptr;
                do {
                    cout << "| Enter Task ID: ";
                    while (!(cin >> taskId)) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "| [ERROR] Invalid input! Please enter a number: ";
                    }
                    cin.ignore();
                    
                    // Validate task exists and belongs to employee
                    for(Task* t : assignedTasks) {
                        if(t->getTaskID() == taskId) {
                            selectedTask = t;
                            validTaskId = true;
                            break;
                        }
                    }
                    if(!validTaskId) {
                        cout << "| [ERROR] Invalid Task ID! Choose from your list." << endl;
                    }
                } while(!validTaskId);
                
                // Status validation
                bool validStatus = false;
                string statusStr;
                do {
                    cout << "| Enter Status:                              |" << endl;
                    cout << "|   [1] PENDING                             |" << endl;
                    cout << "|   [2] IN_PROGRESS                         |" << endl;
                    cout << "|   [3] COMPLETED                           |" << endl;
                    cout << "|   [4] BLOCKED                             |" << endl;
                    cout << "| Choice: ";
                    while (!(cin >> statusChoice)) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "| [ERROR] Invalid input! Please enter 1-4: ";
                    }
                    cin.ignore();
                    
                    switch(statusChoice) {
                        case 1: statusStr = "PENDING"; validStatus = true; break;
                        case 2: statusStr = "IN_PROGRESS"; validStatus = true; break;
                        case 3: statusStr = "COMPLETED"; validStatus = true; break;
                        case 4: statusStr = "BLOCKED"; validStatus = true; break;
                        default: 
                            cout << "| [ERROR] Invalid choice! Please select 1-4." << endl;
                            break;
                    }
                } while(!validStatus);
                
                // Update task status
                if(selectedTask) {
                    TaskStatus newStatus;
                    if(statusStr == "PENDING") newStatus = TASK_PENDING;
                    else if(statusStr == "IN_PROGRESS") newStatus = TASK_IN_PROGRESS;
                    else if(statusStr == "COMPLETED") newStatus = TASK_COMPLETED;
                    else if(statusStr == "BLOCKED") newStatus = TASK_BLOCKED;
                    
                    selectedTask->setStatus(newStatus);
                    cout << "| [SUCCESS] Task progress updated!" << endl;
                    cout << "| Task: " << selectedTask->getTaskName() 
                         << " -> " << selectedTask->getStatusString() << endl;
                }
                cout << "+---------------------------------------------+" << endl;
                break;
            }
            
            case 6: {
                string date, checkIn, checkOut;
                cout << "\n+---------------------------------------------+" << endl;
                cout << "|         MARK ATTENDANCE                    |" << endl;
                cout << "+---------------------------------------------+" << endl;
                
                // Date validation (YYYY-MM-DD)
                bool validDate = false;
                do {
                    cout << "| Enter Date (YYYY-MM-DD): ";
                    getline(cin, date);
                    
                    bool isValid = true;
                    if(date.length() != 10) isValid = false;
                    else if(date[4] != '-' || date[7] != '-') isValid = false;
                    else {
                        int year, month, day;
                        try {
                            year = stoi(date.substr(0, 4));
                            month = stoi(date.substr(5, 2));
                            day = stoi(date.substr(8, 2));
                        } catch(...) {
                            isValid = false;
                        }
                        if(isValid) {
                            if(year < 2000 || year > 2100) isValid = false;
                            else if(month < 1 || month > 12) isValid = false;
                            else if(day < 1 || day > 31) isValid = false;
                            else {
                                int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
                                if(month == 2 && ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)) {
                                    if(day > 29) isValid = false;
                                } else {
                                    if(day > daysInMonth[month - 1]) isValid = false;
                                }
                            }
                        }
                    }
                    
                    if(isValid) {
                        validDate = true;
                    } else {
                        cout << "| [ERROR] Invalid date! Use YYYY-MM-DD (e.g., 2024-01-15)" << endl;
                    }
                } while(!validDate);
                
                // Check-in time validation (HH:MM)
                bool validCheckIn = false;
                do {
                    cout << "| Enter Check-in Time (HH:MM): ";
                    getline(cin, checkIn);
                    
                    bool isValid = true;
                    if(checkIn.length() != 5) isValid = false;
                    else if(checkIn[2] != ':') isValid = false;
                    else {
                        int hours, minutes;
                        try {
                            hours = stoi(checkIn.substr(0, 2));
                            minutes = stoi(checkIn.substr(3, 2));
                        } catch(...) {
                            isValid = false;
                        }
                        if(isValid) {
                            if(hours < 0 || hours > 23 || minutes < 0 || minutes > 59) {
                                isValid = false;
                            }
                        }
                    }
                    
                    if(isValid) {
                        validCheckIn = true;
                    } else {
                        cout << "| [ERROR] Invalid time! Use HH:MM (e.g., 09:30)" << endl;
                    }
                } while(!validCheckIn);
                
                // Check-out time validation (HH:MM and after check-in)
                bool validCheckOut = false;
                do {
                    cout << "| Enter Check-out Time (HH:MM): ";
                    getline(cin, checkOut);
                    
                    bool isValid = true;
                    if(checkOut.length() != 5) isValid = false;
                    else if(checkOut[2] != ':') isValid = false;
                    else {
                        int hours, minutes;
                        try {
                            hours = stoi(checkOut.substr(0, 2));
                            minutes = stoi(checkOut.substr(3, 2));
                        } catch(...) {
                            isValid = false;
                        }
                        if(isValid) {
                            if(hours < 0 || hours > 23 || minutes < 0 || minutes > 59) {
                                isValid = false;
                            }
                        }
                    }
                    
                    if(isValid) {
                        int inHours = stoi(checkIn.substr(0, 2));
                        int inMinutes = stoi(checkIn.substr(3, 2));
                        int outHours = stoi(checkOut.substr(0, 2));
                        int outMinutes = stoi(checkOut.substr(3, 2));
                        
                        int inTotal = inHours * 60 + inMinutes;
                        int outTotal = outHours * 60 + outMinutes;
                        
                        if(outTotal <= inTotal) {
                            isValid = false;
                            cout << "| [ERROR] Check-out must be after check-in!" << endl;
                        }
                    }
                    
                    if(isValid) {
                        validCheckOut = true;
                    } else if(checkOut.length() == 5 && checkOut[2] == ':') {
                        cout << "| [ERROR] Invalid time! Use HH:MM (e.g., 17:30)" << endl;
                    }
                } while(!validCheckOut);
                
                markAttendance(date, checkIn, checkOut);
                cout << "| [SUCCESS] Attendance marked successfully!" << endl;
                cout << "+---------------------------------------------+" << endl;
                break;
            }
            
            case 7:
                viewAttendanceRecord();
                break;
                
            case 8:
                if(teamId == 0) {
                    cout << "\n[INFO] You are not assigned to any team yet!" << endl;
                } else {
                    viewTeamInfo();
                }
                break;
                
            case 9: {
                if(salary <= 0) {
                    cout << "\n[INFO] Salary information not available!" << endl;
                    break;
                }
                
                double attendancePct = calculateAttendancePercentage();
                cout << "\n+---------------------------------------------+" << endl;
                cout << "|         SALARY DETAILS                     |" << endl;
                cout << "+---------------------------------------------+" << endl;
                cout << "| Base Salary: $" << fixed << setprecision(2) << salary << endl;
                
                double bonus = (attendancePct > 90) ? 10000 : 0;
                cout << "| Attendance Bonus: $" << bonus << endl;
                cout << "| Attendance Rate: " << fixed << setprecision(1) << attendancePct << "%" << endl;
                
                double totalSalary = salary + bonus;
                cout << "| Total Salary: $" << fixed << setprecision(2) << totalSalary << endl;
                cout << "+---------------------------------------------+" << endl;
                break;
            }
            
            case 0:
                cout << "\nLogging out..." << endl;
                break;
                
            default:
                cout << "\n[ERROR] Invalid choice! Please enter 0-9." << endl;
        }
    } while(choice != 0);
}


// Static methods
Employee* Employee::searchEmployee(vector<Employee*>& employees, int id) {
    for(Employee* emp : employees) {
        if(emp->getUserID() == id) {
            return emp;
        }
    }
    return nullptr;
}

vector<Employee*> Employee::loadAllEmployees() {
    vector<Employee*> employees;
    ifstream file("data/employees.txt");
    if(!file.is_open()) return employees;
    
    string line;
    while(getline(file, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;
        while(getline(ss, token, '|')) {
            tokens.push_back(token);
        }
        
        if(tokens.size() >= 11) {
            Employee* emp = new Employee();
            emp->userID = stoi(tokens[0]);
            emp->fullName = tokens[1];
            emp->email = tokens[2];
            emp->phone = tokens[3];
            emp->username = tokens[4];
            emp->password = tokens[5];
            emp->age = stoi(tokens[6]);
            emp->gender = tokens[7];
            emp->position = tokens[8];
            emp->department = tokens[9];
            emp->salary = stod(tokens[10]);
            emp->role = ROLE_EMPLOYEE;
            employees.push_back(emp);
        }
    }
    file.close();
    return employees;
}