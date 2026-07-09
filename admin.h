#ifndef ADMIN_H
#define ADMIN_H

#include "User.h"
#include "Employee.h"
#include "Client.h"
#include "Project.h"
#include "Team.h"
#include "Task.h"
#include "Attendance.h"
#include "Payroll.h"
#include "Message.h"
#include "KnowledgeBase.h"
#include "Report.h"

class Admin : public User {
private:
    string adminLevel;
    vector<Employee*> managedEmployees;
    vector<Client*> managedClients;
    vector<Project*> managedProjects;
    vector<Team*> managedTeams;

public:
    Admin();
    Admin(int id, string name, string email, string phone,
          string username, string password, string level = "Senior");
    ~Admin();

    // Getters
    string getAdminLevel() const;
    
    // Setters
    void setAdminLevel(string level);

    // Override Virtual Functions
    void displayProfile() const override;
    void saveToFile() const override;
    bool loadFromFile(int id) override;

    // Employee Management
    void addEmployee();
    void updateEmployee();
    void deleteEmployee();
    void searchEmployee() const;
    void viewAllEmployees() const;
    void viewEmployeeDetails() const;
    void assignDepartment();
    void assignTeam();
    void viewPerformance() const;

    // Client Management
    void addClient();
    void updateClient();
    void deleteClient();
    void searchClient() const;
    void viewAllClients() const;
    void viewClientDetails() const;

    // Project Management
    void createProject();
    void updateProject();
    void deleteProject();
    void searchProject() const;
    void viewAllProjects() const;
    void viewProjectDetails() const;
    void updateProjectStatus();

    // Team Management
    void createTeam();
    void addTeamMember();
    void removeTeamMember();
    void assignTeamLeader();
    void assignProjectToTeam();
    void viewTeamPerformance() const;
    void viewAllTeams() const;

    // Task Management
    void createTask();
    void assignTask();
    void updateTask();
    void viewAllTasks() const;
    void trackProgress() const;

    // Attendance Management
    void markAttendance();
    void viewAttendance() const;
    void generateMonthlyAttendanceReport() const;

    // Payroll Management
    void generateSalary();
    void viewPayrollHistory() const;
    void addBonus();
    void addDeduction();

    // Reports
    void generateEmployeeReport() const;
    void generateClientReport() const;
    void generateProjectReport() const;
    void generateTeamReport() const;
    void generateFinancialReport() const;
    void generateAttendanceReport() const;

    // Admin Dashboard
    void showDashboard();
    void displayStatistics() const;
};

#endif