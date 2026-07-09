#ifndef PROJECT_H
#define PROJECT_H

#include <iostream>
#include <string>
#include <vector>
#include "task.h"
using namespace std;

//   Changed enum names to avoid conflicts
enum ProjectStatus {
    PROJECT_PENDING,      // Changed from STATUS_PENDING
    PROJECT_IN_PROGRESS,  // Changed from STATUS_IN_PROGRESS
    PROJECT_TESTING,      // Changed from STATUS_TESTING
    PROJECT_COMPLETED,    // Changed from STATUS_COMPLETED
    PROJECT_DELIVERED     // Changed from STATUS_DELIVERED
};

class Client;
class Employee;
class Team;
class Task;

class Project {
private:
    int projectID;
    string projectName;
    string projectType;
    string description;
    Client* client;
    double budget;
    string deadline;
    ProjectStatus status;
    Team* assignedTeam;
    Employee* projectManager;
    vector<Employee*> teamMembers;
    vector<Task*> tasks;
    double completionPercentage;

public:
    Project();
    Project(int id, string name, string type, string desc,
            Client* client, double budget, string deadline);
    ~Project();

    // Getters
    int getProjectID() const;
    string getProjectName() const;
    string getProjectType() const;
    string getDescription() const;
    Client* getClient() const;
    double getBudget() const;
    string getDeadline() const;
    string getStatusString() const;
    ProjectStatus getStatus() const;
    Team* getAssignedTeam() const;
    Employee* getProjectManager() const;
    double getCompletionPercentage() const;
    int getTaskCount() const;

    // Setters
    void setProjectName(string name);
    void setProjectType(string type);
    void setDescription(string desc);
    void setBudget(double budget);
    void setDeadline(string deadline);
    void setStatus(ProjectStatus status);

    // Business Logic
    void assignClient(Client* client);
    void assignTeam(Team* team);
    void assignProjectManager(Employee* manager);
    void addTeamMember(Employee* member);
    void removeTeamMember(Employee* member);
    void addTask(Task* task);
    void calculateCompletion();
    bool isOverdue() const;
    void displayDetails() const;

    // File Operations
    void saveToFile() const;
    bool loadFromFile(int id);

    // Static methods
    static int getNextProjectID();
    static void setNextProjectID(int id);
    static Project* searchProject(vector<Project*>& projects, int id);
    static vector<Project*> loadAllProjects();
};

#endif