#ifndef TEAM_H
#define TEAM_H

#include <iostream>
#include <string>
#include <vector>  
using namespace std;

class Employee;
class Project;

class Team {
private:
    int teamID;
    string teamName;
    Employee* teamLeader;
    vector<Employee*> members;
    vector<Project*> assignedProjects;
    double performanceScore;

public:
    // Constructors
    Team();
    Team(int id, string name);
    ~Team();

    // Getters
    int getTeamID() const;
    string getTeamName() const;
    Employee* getTeamLeader() const;
    int getMemberCount() const;
    int getProjectCount() const;
    double getPerformanceScore() const;

    // Setters
    void setTeamName(string name);
    void setTeamLeader(Employee* leader);

    // Business Logic
    void addMember(Employee* employee);
    void removeMember(Employee* employee);
    void assignProject(Project* project);
    void removeProject(Project* project);
    void calculatePerformance();
    void displayDetails() const;

    // File Operations
    void saveToFile() const;
    bool loadFromFile(int id);

    // ADD THESE STATIC FUNCTIONS
    static int getNextTeamID();
    static void setNextTeamID(int id);
    static Team* searchTeam(vector<Team*>& teams, int id);
    static vector<Team*> loadAllTeams();
};

#endif