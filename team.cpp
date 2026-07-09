#include "team.h"
#include "employee.h"
#include "project.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>

static int nextTeamID = 1;

// Default Constructor
Team::Team() {
    teamID = 0;
    teamName = "";
    teamLeader = nullptr;
    performanceScore = 0.0;
}

// Parameterized Constructor
Team::Team(int id, string name) {
    teamID = id;
    teamName = name;
    teamLeader = nullptr;
    performanceScore = 0.0;
}

// Destructor
Team::~Team() {
    // Don't delete members - they're managed by Admin
}

// Getters
int Team::getTeamID() const { return teamID; }
string Team::getTeamName() const { return teamName; }
Employee* Team::getTeamLeader() const { return teamLeader; }
int Team::getMemberCount() const { return members.size(); }
int Team::getProjectCount() const { return assignedProjects.size(); }
double Team::getPerformanceScore() const { return performanceScore; }

// Setters
void Team::setTeamName(string name) {
    if(name.empty()) throw invalid_argument("Team name cannot be empty!");
    teamName = name;
}

void Team::setTeamLeader(Employee* leader) {
    teamLeader = leader;
    // Add leader to members if not already present
    if(leader && find(members.begin(), members.end(), leader) == members.end()) {
        members.push_back(leader);
    }
}

// Business Logic
void Team::addMember(Employee* employee) {
    if(!employee) return;
    if(find(members.begin(), members.end(), employee) == members.end()) {
        members.push_back(employee);
    }
}

void Team::removeMember(Employee* employee) {
    auto it = find(members.begin(), members.end(), employee);
    if(it != members.end()) {
        members.erase(it);
    }
    if(teamLeader == employee) {
        teamLeader = nullptr;
    }
}

void Team::assignProject(Project* project) {
    if(project && find(assignedProjects.begin(), assignedProjects.end(), project) == assignedProjects.end()) {
        assignedProjects.push_back(project);
    }
}

void Team::removeProject(Project* project) {
    auto it = find(assignedProjects.begin(), assignedProjects.end(), project);
    if(it != assignedProjects.end()) {
        assignedProjects.erase(it);
    }
}

void Team::calculatePerformance() {
    if(assignedProjects.empty()) {
        performanceScore = 0.0;
        return;
    }
    
    double totalCompletion = 0.0;
    for(Project* p : assignedProjects) {
        totalCompletion += p->getCompletionPercentage();
    }
    performanceScore = totalCompletion / assignedProjects.size();
}




void Team::displayDetails() const {
    cout << "\n+===============================================+" << endl;
    cout << "|           TEAM DETAILS                       |" << endl;
    cout << "+===============================================+" << endl;
    cout << "| ID          : " << teamID << endl;
    cout << "| Name        : " << teamName << endl;
    if(teamLeader) {
        cout << "| Leader      : " << teamLeader->getFullName() << endl;
    }
    cout << "| Members     : " << members.size() << endl;
    cout << "| Projects    : " << assignedProjects.size() << endl;
    cout << "| Performance : " << fixed << setprecision(1) << performanceScore << endl;
    cout << "+-----------------------------------------------+" << endl;
    cout << "| Members:                                      |" << endl;
    for(Employee* emp : members) {
        cout << "|   - " << emp->getFullName() << endl;
    }
    cout << "+-----------------------------------------------+" << endl;
    cout << "| Projects:                                     |" << endl;
    for(Project* p : assignedProjects) {
        cout << "|   - " << p->getProjectName() << endl;
    }
    cout << "+===============================================+" << endl;
}

void Team::saveToFile() const {
    ofstream file("data/teams.txt", ios::app);
    if(file.is_open()) {
        int leaderId = teamLeader ? teamLeader->getUserID() : 0;
        file << teamID << "|" << teamName << "|" << leaderId << "|"
             << members.size() << "|" << performanceScore << endl;
        file.close();
    }
}

bool Team::loadFromFile(int id) {
    ifstream file("data/teams.txt");
    if(!file.is_open()) return false;
    
    string line;
    while(getline(file, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;
        while(getline(ss, token, '|')) {
            tokens.push_back(token);
        }
        
        if(tokens.size() >= 5 && stoi(tokens[0]) == id) {
            teamID = stoi(tokens[0]);
            teamName = tokens[1];
            performanceScore = stod(tokens[4]);
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

//  Static methods implementation
int Team::getNextTeamID() { 
    return nextTeamID++; 
}

void Team::setNextTeamID(int id) { 
    nextTeamID = id; 
}

Team* Team::searchTeam(vector<Team*>& teams, int id) {
    for(Team* t : teams) {
        if(t->getTeamID() == id) {
            return t;
        }
    }
    return nullptr;
}

vector<Team*> Team::loadAllTeams() {
    vector<Team*> teams;
    ifstream file("data/teams.txt");
    if(!file.is_open()) return teams;
    
    string line;
    while(getline(file, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;
        while(getline(ss, token, '|')) {
            tokens.push_back(token);
        }
        
        if(tokens.size() >= 5) {
            Team* t = new Team();
            t->teamID = stoi(tokens[0]);
            t->teamName = tokens[1];
            t->performanceScore = stod(tokens[4]);
            teams.push_back(t);
        }
    }
    file.close();
    return teams;
}