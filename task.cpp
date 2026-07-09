#include "task.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>

static int nextTaskID = 1;

// Default Constructor
Task::Task() {
    taskID = 0;
    projectID = 0;
    employeeID = 0;
    taskName = "";
    description = "";
    deadline = "";
    priority = PRIORITY_MEDIUM;
    status = TASK_PENDING;
    progress = 0;
    assignedDate = "";
}

// Parameterized Constructor
Task::Task(int id, int projectID, int employeeID, string name,
           string desc, string deadline, TaskPriority priority) {
    this->taskID = id;
    this->projectID = projectID;
    this->employeeID = employeeID;
    this->taskName = name;
    this->description = desc;
    this->deadline = deadline;
    this->priority = priority;
    this->status = TASK_PENDING;
    this->progress = 0;
    
    time_t now = time(0);
    assignedDate = ctime(&now);
    assignedDate.pop_back();
}

// Destructor
Task::~Task() {}

// Getters
int Task::getTaskID() const { return taskID; }
int Task::getProjectID() const { return projectID; }
int Task::getEmployeeID() const { return employeeID; }
string Task::getTaskName() const { return taskName; }
string Task::getDescription() const { return description; }
string Task::getDeadline() const { return deadline; }
string Task::getPriorityString() const {
    switch(priority) {
        case PRIORITY_LOW: return "LOW";
        case PRIORITY_MEDIUM: return "MEDIUM";
        case PRIORITY_HIGH: return "HIGH";
        case PRIORITY_CRITICAL: return "CRITICAL";
        default: return "UNKNOWN";
    }
}
TaskPriority Task::getPriority() const { return priority; }
string Task::getStatusString() const {
    switch(status) {
        case TASK_PENDING: return "PENDING";
        case TASK_IN_PROGRESS: return "IN_PROGRESS";
        case TASK_COMPLETED: return "COMPLETED";
        case TASK_BLOCKED: return "BLOCKED";
        default: return "UNKNOWN";
    }
}
TaskStatus Task::getStatus() const { return status; }
int Task::getProgress() const { return progress; }
string Task::getAssignedDate() const { return assignedDate; }

// Setters
void Task::setTaskName(string name) {
    if(name.empty()) throw invalid_argument("Task name cannot be empty!");
    taskName = name;
}

void Task::setDescription(string desc) {
    description = desc;
}

void Task::setDeadline(string deadline) {
    this->deadline = deadline;
}

void Task::setPriority(TaskPriority priority) {
    this->priority = priority;
}

void Task::setStatus(TaskStatus status) {
    this->status = status;
    if(status == TASK_COMPLETED) {
        progress = 100;
    }
}

void Task::setProgress(int progress) {
    if(progress < 0) progress = 0;
    if(progress > 100) progress = 100;
    this->progress = progress;
    if(progress == 100) {
        status = TASK_COMPLETED;
    } else if(progress > 0 && status != TASK_BLOCKED) {
        status = TASK_IN_PROGRESS;
    }
}

// Business Logic
void Task::updateProgress(int newProgress) {
    setProgress(newProgress);
}

void Task::markComplete() {
    setStatus(TASK_COMPLETED);
    setProgress(100);
}

bool Task::isOverdue() const {
    // Simple implementation - would compare with current date
    return false;
}


void Task::displayDetails() const {
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|           TASK DETAILS                     |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| ID          : " << taskID << endl;
    cout << "| Name        : " << taskName << endl;
    cout << "| Description : " << description << endl;
    cout << "| Project ID  : " << projectID << endl;
    cout << "| Employee ID : " << employeeID << endl;
    cout << "| Deadline    : " << deadline << endl;
    cout << "| Priority    : " << getPriorityString() << endl;
    cout << "| Status      : " << getStatusString() << endl;
    cout << "| Progress    : " << progress << "%" << endl;
    cout << "| Assigned    : " << assignedDate << endl;
    cout << "+---------------------------------------------+" << endl;
}
void Task::saveToFile() const {
    ofstream file("data/tasks.txt", ios::app);
    if(file.is_open()) {
        file << taskID << "|" << projectID << "|" << employeeID << "|"
             << taskName << "|" << description << "|" << deadline << "|"
             << (int)priority << "|" << (int)status << "|" << progress << "|"
             << assignedDate << endl;
        file.close();
    }
}

bool Task::loadFromFile(int id) {
    ifstream file("data/tasks.txt");
    if(!file.is_open()) return false;
    
    string line;
    while(getline(file, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;
        while(getline(ss, token, '|')) {
            tokens.push_back(token);
        }
        
        if(tokens.size() >= 10 && stoi(tokens[0]) == id) {
            taskID = stoi(tokens[0]);
            projectID = stoi(tokens[1]);
            employeeID = stoi(tokens[2]);
            taskName = tokens[3];
            description = tokens[4];
            deadline = tokens[5];
            priority = (TaskPriority)stoi(tokens[6]);
            status = (TaskStatus)stoi(tokens[7]);
            progress = stoi(tokens[8]);
            assignedDate = tokens[9];
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

// Static methods
int Task::getNextTaskID() { return nextTaskID++; }
void Task::setNextTaskID(int id) { nextTaskID = id; }

Task* Task::searchTask(vector<Task*>& tasks, int id) {
    for(Task* t : tasks) {
        if(t->getTaskID() == id) {
            return t;
        }
    }
    return nullptr;
}

vector<Task*> Task::loadAllTasks() {
    vector<Task*> tasks;
    ifstream file("data/tasks.txt");
    if(!file.is_open()) return tasks;
    
    string line;
    while(getline(file, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;
        while(getline(ss, token, '|')) {
            tokens.push_back(token);
        }
        
        if(tokens.size() >= 10) {
            Task* t = new Task();
            t->taskID = stoi(tokens[0]);
            t->projectID = stoi(tokens[1]);
            t->employeeID = stoi(tokens[2]);
            t->taskName = tokens[3];
            t->description = tokens[4];
            t->deadline = tokens[5];
            t->priority = (TaskPriority)stoi(tokens[6]);
            t->status = (TaskStatus)stoi(tokens[7]);
            t->progress = stoi(tokens[8]);
            t->assignedDate = tokens[9];
            tasks.push_back(t);
        }
    }
    file.close();
    return tasks;
}