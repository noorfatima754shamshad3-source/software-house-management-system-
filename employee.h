#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include "User.h"
#include "Task.h"
#include "Attendance.h"
#include <vector>

class Team;

class Employee : public User {
private:
    int age;
    string gender;
    string position;
    string department;
    double salary;
    vector<string> skills;
    Team* assignedTeam;
    vector<Project*> assignedProjects;
    vector<Task*> assignedTasks;
    vector<Attendance*> attendanceRecords;
    int teamId;
public:
    Employee();
    Employee(int id, string name, string email, string phone,
             string username, string password, int age, string gender,
             string position, string department, double salary);
    ~Employee();

    // Getters
    int getAge() const;
    string getGender() const;
    string getPosition() const;
    string getDepartment() const;
    double getSalary() const;
    vector<string> getSkills() const;
    Team* getAssignedTeam() const;
    int getProjectCount() const;
    int getTaskCount() const;

    // Setters
    void setAge(int age);
    void setGender(string gender);
    void setPosition(string position);
    void setDepartment(string department);
    void setSalary(double salary);
    void addSkill(string skill);
    void removeSkill(string skill);

    // Override Virtual Functions
    void displayProfile() const override;
    void saveToFile() const override;
    bool loadFromFile(int id) override;

    // Business Logic
    void assignProject(Project* project);
    void removeProject(Project* project);
    void assignTask(Task* task);
    void updateTaskProgress(int taskID, string status);
    void markAttendance(string date, string checkIn, string checkOut);
    double calculateAttendancePercentage() const;
    double calculateSalaryWithBonus() const;
    void viewAttendanceRecord() const;
    void viewAssignedProjects() const;
    void viewAssignedTasks() const;
    void viewTeamInfo() const;

    // Employee Dashboard
    void showDashboard();

    // Static methods
    static Employee* searchEmployee(vector<Employee*>& employees, int id);
    static vector<Employee*> loadAllEmployees();
};

#endif