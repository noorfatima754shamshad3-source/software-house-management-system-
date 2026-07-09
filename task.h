#ifndef TASK_H
#define TASK_H

#include <iostream>
#include <string>
#include <vector>  
using namespace std;

enum TaskPriority {
    PRIORITY_LOW,
    PRIORITY_MEDIUM,
    PRIORITY_HIGH,
    PRIORITY_CRITICAL
};

enum TaskStatus {
    TASK_PENDING,
    TASK_IN_PROGRESS,
    TASK_COMPLETED,
    TASK_BLOCKED
};

class Employee;
class Project;

class Task {
private:
    int taskID;
    int projectID;
    int employeeID;
    string taskName;
    string description;
    string deadline;
    TaskPriority priority;
    TaskStatus status;
    int progress;
    string assignedDate;

public:
    Task();
    Task(int id, int projectID, int employeeID, string name,
         string desc, string deadline, TaskPriority priority);
    ~Task();

    // Getters
    int getTaskID() const;
    int getProjectID() const;
    int getEmployeeID() const;
    string getTaskName() const;
    string getDescription() const;
    string getDeadline() const;
    string getPriorityString() const;
    TaskPriority getPriority() const;
    string getStatusString() const;
    TaskStatus getStatus() const;
    int getProgress() const;
    string getAssignedDate() const;

    // Setters
    void setTaskName(string name);
    void setDescription(string desc);
    void setDeadline(string deadline);
    void setPriority(TaskPriority priority);
    void setStatus(TaskStatus status);
    void setProgress(int progress);

    // Business Logic
    void updateProgress(int newProgress);
    void markComplete();
    bool isOverdue() const;
    void displayDetails() const;

    // File Operations
    void saveToFile() const;
    bool loadFromFile(int id);

    // Static methods
    static int getNextTaskID();
    static void setNextTaskID(int id);
    static Task* searchTask(vector<Task*>& tasks, int id);
    static vector<Task*> loadAllTasks();
};

#endif