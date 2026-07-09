#include "project.h"
#include "client.h"
#include "team.h"
#include "employee.h"
#include "task.h"
#include <fstream>
#include <sstream>
#include <iomanip>

static int nextProjectID = 1;

// Default Constructor
Project::Project() {
    projectID = 0;
    projectName = "";
    projectType = "";
    description = "";
    client = nullptr;
    budget = 0.0;
    deadline = "";
    status = PROJECT_PENDING;  //  Changed from STATUS_PENDING
    assignedTeam = nullptr;
    projectManager = nullptr;
    completionPercentage = 0.0;
}

// Parameterized Constructor
Project::Project(int id, string name, string type, string desc,
                 Client* client, double budget, string deadline) {
    this->projectID = id;
    this->projectName = name;
    this->projectType = type;
    this->description = desc;
    this->client = client;
    this->budget = budget;
    this->deadline = deadline;
    this->status = PROJECT_PENDING;  //  Changed from STATUS_PENDING
    this->assignedTeam = nullptr;
    this->projectManager = nullptr;
    this->completionPercentage = 0.0;
}

// Destructor
Project::~Project() {
    for(Task* task : tasks) {
        delete task;
    }
    tasks.clear();
}

// Getters
int Project::getProjectID() const { return projectID; }
string Project::getProjectName() const { return projectName; }
string Project::getProjectType() const { return projectType; }
string Project::getDescription() const { return description; }
Client* Project::getClient() const { return client; }
double Project::getBudget() const { return budget; }
string Project::getDeadline() const { return deadline; }

string Project::getStatusString() const {
    switch(status) {
        case PROJECT_PENDING: return "PENDING";        
        case PROJECT_IN_PROGRESS: return "IN_PROGRESS"; 
        case PROJECT_TESTING: return "TESTING";        
        case PROJECT_COMPLETED: return "COMPLETED";     
        case PROJECT_DELIVERED: return "DELIVERED";     
        default: return "UNKNOWN";
    }
}

ProjectStatus Project::getStatus() const { return status; }
Team* Project::getAssignedTeam() const { return assignedTeam; }
Employee* Project::getProjectManager() const { return projectManager; }
double Project::getCompletionPercentage() const { return completionPercentage; }
int Project::getTaskCount() const { return tasks.size(); }

// Setters
void Project::setProjectName(string name) {
    if(name.empty()) throw invalid_argument("Project name cannot be empty!");
    projectName = name;
}

void Project::setProjectType(string type) {
    projectType = type;
}

void Project::setDescription(string desc) {
    description = desc;
}

void Project::setBudget(double budget) {
    if(budget < 0) throw invalid_argument("Budget cannot be negative!");
    this->budget = budget;
}

void Project::setDeadline(string deadline) {
    this->deadline = deadline;
}

void Project::setStatus(ProjectStatus status) {
    this->status = status;
    if(status == PROJECT_COMPLETED || status == PROJECT_DELIVERED) {  
        completionPercentage = 100.0;
    }
}

// Business Logic
void Project::assignClient(Client* client) {
    this->client = client;
    client->addProject(this);
}

void Project::assignTeam(Team* team) {
    this->assignedTeam = team;
    team->assignProject(this);
}

void Project::assignProjectManager(Employee* manager) {
    this->projectManager = manager;
}

void Project::addTeamMember(Employee* member) {
    teamMembers.push_back(member);
}

void Project::removeTeamMember(Employee* member) {
    auto it = find(teamMembers.begin(), teamMembers.end(), member);
    if(it != teamMembers.end()) {
        teamMembers.erase(it);
    }
}

void Project::addTask(Task* task) {
    tasks.push_back(task);
    calculateCompletion();
}

void Project::calculateCompletion() {
    if(tasks.empty()) {
        completionPercentage = 0.0;
        return;
    }
    
    int completedTasks = 0;
    for(Task* task : tasks) {
        if(task->getStatus() == TASK_COMPLETED) {
            completedTasks++;
        }
    }
    completionPercentage = (double)completedTasks / tasks.size() * 100;
}

bool Project::isOverdue() const {
    // Simple implementation - would check against current date
    return false;
}


void Project::displayDetails() const {
    cout << "\n+===============================================+" << endl;
    cout << "|           PROJECT DETAILS                     |" << endl;
    cout << "+===============================================+" << endl;
    cout << "| ID          : " << projectID << endl;
    cout << "| Name        : " << projectName << endl;
    cout << "| Type        : " << projectType << endl;
    cout << "| Description : " << description << endl;
    cout << "| Budget      : $" << budget << endl;
    cout << "| Deadline    : " << deadline << endl;
    cout << "| Status      : " << getStatusString() << endl;
    cout << "| Completion  : " << fixed << setprecision(1) << completionPercentage << "%" << endl;
    if(client) {
        cout << "| Client      : " << client->getFullName() << endl;
    }
    if(projectManager) {
        cout << "| Manager     : " << projectManager->getFullName() << endl;
    }
    cout << "| Tasks       : " << tasks.size() << endl;
    cout << "| Team Members: " << teamMembers.size() << endl;
    cout << "+===============================================+" << endl;
}

void Project::saveToFile() const {
    ofstream file("data/projects.txt", ios::app);
    if(file.is_open()) {
        int clientId = client ? client->getUserID() : 0;
        int teamId = assignedTeam ? assignedTeam->getTeamID() : 0;
        int managerId = projectManager ? projectManager->getUserID() : 0;
        file << projectID << "|" << projectName << "|" << projectType << "|"
             << description << "|" << clientId << "|" << budget << "|"
             << deadline << "|" << (int)status << "|" << teamId << "|"
             << managerId << "|" << completionPercentage << endl;
        file.close();
    }
}

bool Project::loadFromFile(int id) {
    ifstream file("data/projects.txt");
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
            projectID = stoi(tokens[0]);
            projectName = tokens[1];
            projectType = tokens[2];
            description = tokens[3];
            budget = stod(tokens[5]);
            deadline = tokens[6];
            status = (ProjectStatus)stoi(tokens[7]);
            completionPercentage = stod(tokens[10]);
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

// Static methods
int Project::getNextProjectID() { return nextProjectID++; }
void Project::setNextProjectID(int id) { nextProjectID = id; }

Project* Project::searchProject(vector<Project*>& projects, int id) {
    for(Project* p : projects) {
        if(p->getProjectID() == id) {
            return p;
        }
    }
    return nullptr;
}

vector<Project*> Project::loadAllProjects() {
    vector<Project*> projects;
    ifstream file("data/projects.txt");
    if(!file.is_open()) return projects;
    
    string line;
    while(getline(file, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;
        while(getline(ss, token, '|')) {
            tokens.push_back(token);
        }
        
        if(tokens.size() >= 11) {
            Project* p = new Project();
            p->projectID = stoi(tokens[0]);
            p->projectName = tokens[1];
            p->projectType = tokens[2];
            p->description = tokens[3];
            p->budget = stod(tokens[5]);
            p->deadline = tokens[6];
            p->status = (ProjectStatus)stoi(tokens[7]);
            p->completionPercentage = stod(tokens[10]);
            projects.push_back(p);
        }
    }
    file.close();
    return projects;
}