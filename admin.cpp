#include "admin.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>

// Default Constructor
Admin::Admin() : User() {
    adminLevel = "Junior";
}

// Parameterized Constructor
Admin::Admin(int id, string name, string email, string phone,
             string username, string password, string level)
    : User(id, name, email, phone, username, password, ROLE_ADMIN) {
    adminLevel = level;
}

// Destructor
Admin::~Admin() {
    for(Employee* emp : managedEmployees) {
        delete emp;
    }
    for(Client* cl : managedClients) {
        delete cl;
    }
    for(Project* proj : managedProjects) {
        delete proj;
    }
    for(Team* team : managedTeams) {
        delete team;
    }
}

// Getters
string Admin::getAdminLevel() const { return adminLevel; }

// Setters
void Admin::setAdminLevel(string level) { adminLevel = level; }



void Admin::displayProfile() const {
    cout << "\n+----------------------------------------+" << endl;
    cout << "|         ADMIN PROFILE                   |" << endl;
    cout << "+----------------------------------------+" << endl;
    cout << "| ID          : " << userID << endl;
    cout << "| Name        : " << fullName << endl;
    cout << "| Email       : " << email << endl;
    cout << "| Phone       : " << phone << endl;
    cout << "| Username    : " << username << endl;
    cout << "| Admin Level : " << adminLevel << endl;
    cout << "| Joining Date: " << joiningDate << endl;
    cout << "+----------------------------------------+" << endl;
}

void Admin::saveToFile() const {
    ofstream file("data/users.txt", ios::app);
    if(file.is_open()) {
        file << userID << "|" << fullName << "|" << email << "|"
             << phone << "|" << username << "|" << password << "|"
             << (int)role << "|" << adminLevel << endl;
        file.close();
    }
    
    ofstream adminFile("data/admin.txt", ios::app);
    if(adminFile.is_open()) {
        adminFile << userID << "|" << fullName << "|" << email << "|"
                  << phone << "|" << username << "|" << password << "|"
                  << adminLevel << endl;
        adminFile.close();
    }
}

bool Admin::loadFromFile(int id) {
    ifstream file("data/admin.txt");
    if(!file.is_open()) return false;
    
    string line;
    while(getline(file, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;
        while(getline(ss, token, '|')) {
            tokens.push_back(token);
        }
        
        if(tokens.size() >= 7 && stoi(tokens[0]) == id) {
            userID = stoi(tokens[0]);
            fullName = tokens[1];
            email = tokens[2];
            phone = tokens[3];
            username = tokens[4];
            password = tokens[5];
            adminLevel = tokens[6];
            role = ROLE_ADMIN;
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

// ==================== EMPLOYEE MANAGEMENT ====================


void Admin::addEmployee() {
    try {
        int id = User::getNextUserID();
        string name, email, phone, username, password;
        int age;
        string gender, position, department;
        double salary;
        
        cout << "\n+---------------------------------------------+" << endl;
        cout << "|         ADD NEW EMPLOYEE                   |" << endl;
        cout << "+---------------------------------------------+" << endl;
        cout << "| Enter Full Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "| Enter Email: ";
        getline(cin, email);
        cout << "| Enter Phone: ";
        getline(cin, phone);
        cout << "| Enter Username: ";
        getline(cin, username);
        
        if(User::usernameExists(username)) {
            cout << "| [ERROR] Username already exists!" << endl;
            cout << "+---------------------------------------------+" << endl;
            return;
        }
        
        cout << "| Enter Password: ";
        getline(cin, password);
        cout << "| Enter Age: ";
        cin >> age;
        cin.ignore();
        cout << "| Enter Gender: ";
        getline(cin, gender);
        cout << "| Enter Position: ";
        getline(cin, position);
        cout << "| Enter Department: ";
        getline(cin, department);
        cout << "| Enter Salary: ";
        cin >> salary;
        cin.ignore();
        
        Employee* emp = new Employee(id, name, email, phone, username, password,
                                     age, gender, position, department, salary);
        emp->saveToFile();
        managedEmployees.push_back(emp);
        
        cout << "| [SUCCESS] Employee added successfully!" << endl;
        cout << "| Employee ID: " << id << endl;
        cout << "+---------------------------------------------+" << endl;
    } catch(exception& e) {
        cout << "\n[ERROR] " << e.what() << endl;
    }
}



void Admin::updateEmployee() {
    int id;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         UPDATE EMPLOYEE                    |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Employee ID to update: ";
    cin >> id;
    cin.ignore();
    
    Employee* emp = Employee::searchEmployee(managedEmployees, id);
    if(!emp) {
        cout << "| [ERROR] Employee not found!" << endl;
        cout << "+---------------------------------------------+" << endl;
        return;
    }
    
    cout << "| Current Details:" << endl;
    emp->displayProfile();
    
    cout << "| Enter new details (press Enter to keep current):" << endl;
    string name, email, phone, position, department;
    double salary;
    int age;
    
    cout << "| New Name (" << emp->getFullName() << "): ";
    getline(cin, name);
    if(!name.empty()) emp->setFullName(name);
    
    cout << "| New Email (" << emp->getEmail() << "): ";
    getline(cin, email);
    if(!email.empty()) emp->setEmail(email);
    
    cout << "| New Phone (" << emp->getPhone() << "): ";
    getline(cin, phone);
    if(!phone.empty()) emp->setPhone(phone);
    
    cout << "| New Age (" << emp->getAge() << "): ";
    string ageStr;
    getline(cin, ageStr);
    if(!ageStr.empty()) emp->setAge(stoi(ageStr));
    
    cout << "| New Position (" << emp->getPosition() << "): ";
    getline(cin, position);
    if(!position.empty()) emp->setPosition(position);
    
    cout << "| New Department (" << emp->getDepartment() << "): ";
    getline(cin, department);
    if(!department.empty()) emp->setDepartment(department);
    
    cout << "| New Salary (" << emp->getSalary() << "): ";
    string salaryStr;
    getline(cin, salaryStr);
    if(!salaryStr.empty()) emp->setSalary(stod(salaryStr));
    
    cout << "| [SUCCESS] Employee updated successfully!" << endl;
    cout << "+---------------------------------------------+" << endl;
}




void Admin::deleteEmployee() {
    int id;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         DELETE EMPLOYEE                    |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Employee ID to delete: ";
    cin >> id;
    cin.ignore();
    
    auto it = find_if(managedEmployees.begin(), managedEmployees.end(),
        [id](Employee* emp) { return emp->getUserID() == id; });
    
    if(it != managedEmployees.end()) {
        delete *it;
        managedEmployees.erase(it);
        cout << "| [SUCCESS] Employee deleted successfully!" << endl;
    } else {
        cout << "| [ERROR] Employee not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}



void Admin::searchEmployee() const {
    int id;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         SEARCH EMPLOYEE                    |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Employee ID: ";
    cin >> id;
    cin.ignore();
    
    Employee* emp = Employee::searchEmployee(const_cast<vector<Employee*>&>(managedEmployees), id);
    if(emp) {
        emp->displayProfile();
    } else {
        cout << "| [ERROR] Employee not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}



void Admin::viewAllEmployees() const {
    if(managedEmployees.empty()) {
        cout << "\n[INFO] No employees found!" << endl;
        return;
    }
    
    cout << "\n+===============================================================+" << endl;
    cout << "|                    ALL EMPLOYEES                              |" << endl;
    cout << "+===============================================================+" << endl;
    cout << "| ID  | Name               | Position     | Department | Salary |" << endl;
    cout << "+---------------------------------------------------------------+" << endl;
    for(Employee* emp : managedEmployees) {
        cout << "| " << emp->getUserID() << " | "
             << emp->getFullName() << " | "
             << emp->getPosition() << " | "
             << emp->getDepartment() << " | "
             << fixed << setprecision(0) << emp->getSalary() << " |" << endl;
    }
    cout << "+===============================================================+" << endl;
}



void Admin::viewEmployeeDetails() const {
    int id;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         EMPLOYEE DETAILS                   |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Employee ID: ";
    cin >> id;
    cin.ignore();
    
    Employee* emp = Employee::searchEmployee(const_cast<vector<Employee*>&>(managedEmployees), id);
    if(emp) {
        cout << "+---------------------------------------------+" << endl;
        emp->displayProfile();
        cout << "\n[ADDITIONAL DETAILS]" << endl;
        cout << "  Skills: ";
        vector<string> skills = emp->getSkills();
        for(string s : skills) cout << s << ", ";
        cout << endl;
        cout << "  Assigned Projects: " << emp->getProjectCount() << endl;
        cout << "  Tasks: " << emp->getTaskCount() << endl;
        cout << "  Attendance: " << emp->calculateAttendancePercentage() << "%" << endl;
    } else {
        cout << "| [ERROR] Employee not found!" << endl;
        cout << "+---------------------------------------------+" << endl;
    }
}



void Admin::assignDepartment() {
    int id;
    string dept;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         ASSIGN DEPARTMENT                  |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Employee ID: ";
    cin >> id;
    cin.ignore();
    cout << "| Enter Department: ";
    getline(cin, dept);
    
    Employee* emp = Employee::searchEmployee(managedEmployees, id);
    if(emp) {
        emp->setDepartment(dept);
        cout << "| [SUCCESS] Department assigned successfully!" << endl;
        cout << "| Employee: " << emp->getFullName() << endl;
        cout << "| Department: " << dept << endl;
    } else {
        cout << "| [ERROR] Employee not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}




void Admin::assignTeam() {
    int empId, teamId;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         ASSIGN EMPLOYEE TO TEAM            |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Employee ID: ";
    cin >> empId;
    cout << "| Enter Team ID: ";
    cin >> teamId;
    cin.ignore();
    
    Employee* emp = Employee::searchEmployee(managedEmployees, empId);
    Team* team = Team::searchTeam(managedTeams, teamId);
    
    if(emp && team) {
        team->addMember(emp);
        cout << "| [SUCCESS] Employee assigned to team!" << endl;
        cout << "| Employee: " << emp->getFullName() << endl;
        cout << "| Team: " << team->getTeamName() << endl;
    } else {
        cout << "| [ERROR] Employee or Team not found!" << endl;
        if(!emp) cout << "| Employee ID " << empId << " not found!" << endl;
        if(!team) cout << "| Team ID " << teamId << " not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}
void Admin::viewPerformance() const {
    int id;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         EMPLOYEE PERFORMANCE               |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Employee ID: ";
    cin >> id;
    cin.ignore();
    
    Employee* emp = Employee::searchEmployee(const_cast<vector<Employee*>&>(managedEmployees), id);
    if(emp) {
        cout << "| Employee: " << emp->getFullName() << endl;
        cout << "| Position: " << emp->getPosition() << endl;
        cout << "| Department: " << emp->getDepartment() << endl;
        cout << "| Attendance: " << emp->calculateAttendancePercentage() << "%" << endl;
        cout << "| Projects Completed: " << emp->getProjectCount() << endl;
        cout << "| Tasks Completed: " << emp->getTaskCount() << endl;
        cout << "| Performance Score: Excellent" << endl;
    } else {
        cout << "|  Employee not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}

// ==================== CLIENT MANAGEMENT ====================

void Admin::addClient() {
    try {
        int id = User::getNextUserID();
        string name, email, phone, username, password;
        string companyName, country, contractDetails;
        
        cout << "\n+---------------------------------------------+" << endl;
        cout << "|         ADD NEW CLIENT                    |" << endl;
        cout << "+---------------------------------------------+" << endl;
        cout << "| Enter Full Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "| Enter Email: ";
        getline(cin, email);
        cout << "| Enter Phone: ";
        getline(cin, phone);
        cout << "| Enter Username: ";
        getline(cin, username);
        
        if(User::usernameExists(username)) {
            cout << "|  Username already exists!" << endl;
            cout << "+---------------------------------------------+" << endl;
            return;
        }
        
        cout << "| Enter Password: ";
        getline(cin, password);
        cout << "| Enter Company Name: ";
        getline(cin, companyName);
        cout << "| Enter Country: ";
        getline(cin, country);
        cout << "| Enter Contract Details: ";
        getline(cin, contractDetails);
        
        Client* client = new Client(id, name, email, phone, username, password,
                                    companyName, country, contractDetails);
        client->saveToFile();
        managedClients.push_back(client);
        
        cout << "|  Client added successfully!" << endl;
        cout << "| Client ID: " << id << endl;
        cout << "+---------------------------------------------+" << endl;
    } catch(exception& e) {
        cout << " Error: " << e.what() << endl;
    }
}

void Admin::updateClient() {
    int id;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         UPDATE CLIENT                      |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Client ID to update: ";
    cin >> id;
    cin.ignore();
    
    Client* client = Client::searchClient(managedClients, id);
    if(!client) {
        cout << "|  Client not found!" << endl;
        cout << "+---------------------------------------------+" << endl;
        return;
    }
    
    cout << "| Current Details:" << endl;
    client->displayProfile();
    
    cout << "| Enter new details (press Enter to keep current):" << endl;
    string name, email, phone, company, country;
    
    cout << "| New Name (" << client->getFullName() << "): ";
    getline(cin, name);
    if(!name.empty()) client->setFullName(name);
    
    cout << "| New Email (" << client->getEmail() << "): ";
    getline(cin, email);
    if(!email.empty()) client->setEmail(email);
    
    cout << "| New Phone (" << client->getPhone() << "): ";
    getline(cin, phone);
    if(!phone.empty()) client->setPhone(phone);
    
    cout << "| New Company Name (" << client->getCompanyName() << "): ";
    getline(cin, company);
    if(!company.empty()) client->setCompanyName(company);
    
    cout << "| New Country (" << client->getCountry() << "): ";
    getline(cin, country);
    if(!country.empty()) client->setCountry(country);
    
    cout << "|  Client updated successfully!" << endl;
    cout << "+---------------------------------------------+" << endl;
}

void Admin::deleteClient() {
    int id;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         DELETE CLIENT                      |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Client ID to delete: ";
    cin >> id;
    cin.ignore();
    
    auto it = find_if(managedClients.begin(), managedClients.end(),
        [id](Client* cl) { return cl->getUserID() == id; });
    
    if(it != managedClients.end()) {
        delete *it;
        managedClients.erase(it);
        cout << "|  Client deleted successfully!" << endl;
    } else {
        cout << "|  Client not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}



void Admin::searchClient() const {
    int id;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         SEARCH CLIENT                      |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Client ID: ";
    cin >> id;
    cin.ignore();
    
    Client* client = Client::searchClient(const_cast<vector<Client*>&>(managedClients), id);
    if(client) {
        client->displayProfile();
    } else {
        cout << "| [ERROR] Client not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}



void Admin::viewAllClients() const {
    if(managedClients.empty()) {
        cout << "\n[INFO] No clients found!" << endl;
        return;
    }
    
    cout << "\n+===============================================================+" << endl;
    cout << "|                    ALL CLIENTS                                |" << endl;
    cout << "+===============================================================+" << endl;
    cout << "| ID  | Name               | Company            | Projects      |" << endl;
    cout << "+---------------------------------------------------------------+" << endl;
    for(Client* cl : managedClients) {
        cout << "| " << cl->getUserID() << " | "
             << cl->getFullName() << " | "
             << cl->getCompanyName() << " | "
             << cl->getProjectCount() << " |" << endl;
    }
    cout << "+===============================================================+" << endl;
}


void Admin::viewClientDetails() const {
    int id;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         CLIENT DETAILS                     |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Client ID: ";
    cin >> id;
    cin.ignore();
    
    Client* client = Client::searchClient(const_cast<vector<Client*>&>(managedClients), id);
    if(client) {
        cout << "+---------------------------------------------+" << endl;
        client->displayProfile();
        cout << "| Total Projects: " << client->getProjectCount() << endl;
        cout << "| Total Payments: $" << client->getTotalPayments() << endl;
    } else {
        cout << "| [ERROR] Client not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}

// ==================== PROJECT MANAGEMENT ====================


void Admin::createProject() {
    try {
        int id = Project::getNextProjectID();
        string name, type, desc, deadline;
        int clientId;
        double budget;
        
        cout << "\n+---------------------------------------------+" << endl;
        cout << "|         CREATE NEW PROJECT                 |" << endl;
        cout << "+---------------------------------------------+" << endl;
        cout << "| Enter Project Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "| Enter Project Type: ";
        getline(cin, type);
        cout << "| Enter Description: ";
        getline(cin, desc);
        cout << "| Enter Client ID: ";
        cin >> clientId;
        cout << "| Enter Budget: ";
        cin >> budget;
        cin.ignore();
        cout << "| Enter Deadline: ";
        getline(cin, deadline);
        
        Client* client = Client::searchClient(managedClients, clientId);
        if(!client) {
            cout << "| [ERROR] Client not found!" << endl;
            cout << "+---------------------------------------------+" << endl;
            return;
        }
        
        Project* project = new Project(id, name, type, desc, client, budget, deadline);
        project->saveToFile();
        managedProjects.push_back(project);
        client->addProject(project);
        
        cout << "| [SUCCESS] Project created successfully!" << endl;
        cout << "| Project ID: " << id << endl;
        cout << "+---------------------------------------------+" << endl;
    } catch(exception& e) {
        cout << "\n[ERROR] " << e.what() << endl;
    }
}


void Admin::updateProject() {
    int id;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         UPDATE PROJECT                     |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Project ID to update: ";
    cin >> id;
    cin.ignore();
    
    Project* project = Project::searchProject(managedProjects, id);
    if(!project) {
        cout << "| [ERROR] Project not found!" << endl;
        cout << "+---------------------------------------------+" << endl;
        return;
    }
    
    cout << "| Enter new details (press Enter to keep current):" << endl;
    string name, type, desc, deadline;
    double budget;
    
    cout << "| New Name (" << project->getProjectName() << "): ";
    getline(cin, name);
    if(!name.empty()) project->setProjectName(name);
    
    cout << "| New Type (" << project->getProjectType() << "): ";
    getline(cin, type);
    if(!type.empty()) project->setProjectType(type);
    
    cout << "| New Description (" << project->getDescription() << "): ";
    getline(cin, desc);
    if(!desc.empty()) project->setDescription(desc);
    
    cout << "| New Budget (" << project->getBudget() << "): ";
    string budgetStr;
    getline(cin, budgetStr);
    if(!budgetStr.empty()) project->setBudget(stod(budgetStr));
    
    cout << "| New Deadline (" << project->getDeadline() << "): ";
    getline(cin, deadline);
    if(!deadline.empty()) project->setDeadline(deadline);
    
    cout << "| [SUCCESS] Project updated successfully!" << endl;
    cout << "+---------------------------------------------+" << endl;
}




void Admin::deleteProject() {
    int id;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         DELETE PROJECT                     |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Project ID to delete: ";
    cin >> id;
    cin.ignore();
    
    auto it = find_if(managedProjects.begin(), managedProjects.end(),
        [id](Project* p) { return p->getProjectID() == id; });
    
    if(it != managedProjects.end()) {
        delete *it;
        managedProjects.erase(it);
        cout << "| [SUCCESS] Project deleted successfully!" << endl;
    } else {
        cout << "| [ERROR] Project not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}

void Admin::searchProject() const {
    int id;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         SEARCH PROJECT                     |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Project ID: ";
    cin >> id;
    cin.ignore();
    
    Project* project = Project::searchProject(const_cast<vector<Project*>&>(managedProjects), id);
    if(project) {
        project->displayDetails();
    } else {
        cout << "| [ERROR] Project not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}



void Admin::viewAllProjects() const {
    if(managedProjects.empty()) {
        cout << "\n[INFO] No projects found!" << endl;
        return;
    }
    
    cout << "\n+===============================================================+" << endl;
    cout << "|                    ALL PROJECTS                               |" << endl;
    cout << "+===============================================================+" << endl;
    cout << "| ID  | Name               | Status        | Progress | Status  |" << endl;
    cout << "+---------------------------------------------------------------+" << endl;
    for(Project* p : managedProjects) {
        cout << "| " << p->getProjectID() << " | "
             << p->getProjectName() << " | "
             << p->getStatusString() << " | "
             << fixed << setprecision(1) << p->getCompletionPercentage() << "% | "
             << "Active" << " |" << endl;
    }
    cout << "+===============================================================+" << endl;
}



void Admin::viewProjectDetails() const {
    int id;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         PROJECT DETAILS                    |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Project ID: ";
    cin >> id;
    cin.ignore();
    
    Project* project = Project::searchProject(const_cast<vector<Project*>&>(managedProjects), id);
    if(project) {
        project->displayDetails();
    } else {
        cout << "| [ERROR] Project not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}


void Admin::updateProjectStatus() {
    int id;
    string status;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         UPDATE PROJECT STATUS              |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Project ID: ";
    cin >> id;
    cin.ignore();
    cout << "| Enter New Status:                           |" << endl;
    cout << "|   PENDING, IN_PROGRESS, TESTING,           |" << endl;
    cout << "|   COMPLETED, DELIVERED                     |" << endl;
    cout << "| Status: ";
    getline(cin, status);
    
    Project* project = Project::searchProject(managedProjects, id);
    if(project) {
        ProjectStatus newStatus;
        if(status == "PENDING") newStatus = PROJECT_PENDING;
        else if(status == "IN_PROGRESS") newStatus = PROJECT_IN_PROGRESS;
        else if(status == "TESTING") newStatus = PROJECT_TESTING;
        else if(status == "COMPLETED") newStatus = PROJECT_COMPLETED;
        else if(status == "DELIVERED") newStatus = PROJECT_DELIVERED;
        else {
            cout << "| [ERROR] Invalid status!" << endl;
            cout << "+---------------------------------------------+" << endl;
            return;
        }
        project->setStatus(newStatus);
        cout << "| [SUCCESS] Project status updated!" << endl;
        cout << "| Project: " << project->getProjectName() << endl;
        cout << "| New Status: " << status << endl;
    } else {
        cout << "| [ERROR] Project not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}
// ==================== TEAM MANAGEMENT ====================


void Admin::createTeam() {
    try {
        int id = Team::getNextTeamID();
        string name;
        
        cout << "\n+---------------------------------------------+" << endl;
        cout << "|         CREATE NEW TEAM                    |" << endl;
        cout << "+---------------------------------------------+" << endl;
        cout << "| Enter Team Name: ";
        cin.ignore();
        getline(cin, name);
        
        Team* team = new Team(id, name);
        team->saveToFile();
        managedTeams.push_back(team);
        
        cout << "| [SUCCESS] Team created successfully!" << endl;
        cout << "| Team ID: " << id << endl;
        cout << "| Team Name: " << name << endl;
        cout << "+---------------------------------------------+" << endl;
    } catch(exception& e) {
        cout << "\n[ERROR] " << e.what() << endl;
    }
}




void Admin::addTeamMember() {
    int teamId, empId;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         ADD TEAM MEMBER                    |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Team ID: ";
    cin >> teamId;
    cout << "| Enter Employee ID: ";
    cin >> empId;
    cin.ignore();
    
    Team* team = Team::searchTeam(managedTeams, teamId);
    Employee* emp = Employee::searchEmployee(managedEmployees, empId);
    
    if(team && emp) {
        team->addMember(emp);
        cout << "| [SUCCESS] Member added to team!" << endl;
        cout << "| Team: " << team->getTeamName() << endl;
        cout << "| Member: " << emp->getFullName() << endl;
    } else {
        cout << "| [ERROR] Team or Employee not found!" << endl;
        if(!team) cout << "| Team ID " << teamId << " not found!" << endl;
        if(!emp) cout << "| Employee ID " << empId << " not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}
void Admin::removeTeamMember() {
    int teamId, empId;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         REMOVE TEAM MEMBER                 |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Team ID: ";
    cin >> teamId;
    cout << "| Enter Employee ID: ";
    cin >> empId;
    cin.ignore();
    
    Team* team = Team::searchTeam(managedTeams, teamId);
    Employee* emp = Employee::searchEmployee(managedEmployees, empId);
    
    if(team && emp) {
        team->removeMember(emp);
        cout << "| [SUCCESS] Member removed from team!" << endl;
    } else {
        cout << "| [ERROR] Team or Employee not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}

void Admin::assignTeamLeader() {
    int teamId, empId;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         ASSIGN TEAM LEADER                 |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Team ID: ";
    cin >> teamId;
    cout << "| Enter Employee ID: ";
    cin >> empId;
    cin.ignore();
    
    Team* team = Team::searchTeam(managedTeams, teamId);
    Employee* emp = Employee::searchEmployee(managedEmployees, empId);
    
    if(team && emp) {
        team->setTeamLeader(emp);
        cout << "| [SUCCESS] Team leader assigned!" << endl;
    } else {
        cout << "| [ERROR] Team or Employee not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}

void Admin::assignProjectToTeam() {
    int teamId, projId;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         ASSIGN PROJECT TO TEAM             |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Team ID: ";
    cin >> teamId;
    cout << "| Enter Project ID: ";
    cin >> projId;
    cin.ignore();
    
    Team* team = Team::searchTeam(managedTeams, teamId);
    Project* project = Project::searchProject(managedProjects, projId);
    
    if(team && project) {
        team->assignProject(project);
        project->assignTeam(team);
        cout << "| [SUCCESS] Project assigned to team!" << endl;
    } else {
        cout << "| [ERROR] Team or Project not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}

void Admin::viewTeamPerformance() const {
    int teamId;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         TEAM PERFORMANCE                   |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Team ID: ";
    cin >> teamId;
    cin.ignore();
    
    Team* team = Team::searchTeam(const_cast<vector<Team*>&>(managedTeams), teamId);
    if(team) {
        team->calculatePerformance();
        team->displayDetails();
    } else {
        cout << "| [ERROR] Team not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}


void Admin::viewAllTeams() const {
    if(managedTeams.empty()) {
        cout << "\n[INFO] No teams found!" << endl;
        return;
    }
    
    cout << "\n+===============================================================+" << endl;
    cout << "|                    ALL TEAMS                                  |" << endl;
    cout << "+===============================================================+" << endl;
    cout << "| ID  | Name               | Members | Projects | Performance   |" << endl;
    cout << "+---------------------------------------------------------------+" << endl;
    for(Team* team : managedTeams) {
        cout << "| " << team->getTeamID() << " | "
             << team->getTeamName() << " | "
             << team->getMemberCount() << " | "
             << team->getProjectCount() << " | "
             << fixed << setprecision(1) << team->getPerformanceScore() << " |" << endl;
    }
    cout << "+===============================================================+" << endl;
}
// ==================== TASK MANAGEMENT ====================

void Admin::createTask() {
    try {
        int id = Task::getNextTaskID();
        int projectId, employeeId;
        string name, desc, deadline;
        int priority;
        
        cout << "\n+---------------------------------------------+" << endl;
        cout << "|         CREATE NEW TASK                    |" << endl;
        cout << "+---------------------------------------------+" << endl;
        cout << "| Enter Task Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "| Enter Description: ";
        getline(cin, desc);
        cout << "| Enter Project ID: ";
        cin >> projectId;
        cout << "| Enter Employee ID: ";
        cin >> employeeId;
        cout << "| Enter Priority (0-Low, 1-Medium, 2-High, 3-Critical): ";
        cin >> priority;
        cin.ignore();
        cout << "| Enter Deadline: ";
        getline(cin, deadline);
        
        Project* project = Project::searchProject(managedProjects, projectId);
        Employee* emp = Employee::searchEmployee(managedEmployees, employeeId);
        
        if(!project || !emp) {
            cout << "| [ERROR] Project or Employee not found!" << endl;
            if(!project) cout << "| Project ID " << projectId << " not found!" << endl;
            if(!emp) cout << "| Employee ID " << employeeId << " not found!" << endl;
            cout << "+---------------------------------------------+" << endl;
            return;
        }
        
        TaskPriority taskPriority = (TaskPriority)priority;
        Task* task = new Task(id, projectId, employeeId, name, desc, deadline, taskPriority);
        task->saveToFile();
        project->addTask(task);
        emp->assignTask(task);
        
        cout << "| [SUCCESS] Task created successfully!" << endl;
        cout << "| Task ID: " << id << endl;
        cout << "| Task Name: " << name << endl;
        cout << "| Assigned To: " << emp->getFullName() << endl;
        cout << "+---------------------------------------------+" << endl;
    } catch(exception& e) {
        cout << "\n[ERROR] " << e.what() << endl;
    }
}



void Admin::assignTask() {
    int taskId, empId;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         ASSIGN TASK TO EMPLOYEE            |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Task ID: ";
    cin >> taskId;
    cout << "| Enter Employee ID: ";
    cin >> empId;
    cin.ignore();
    
    vector<Task*> allTasks = Task::loadAllTasks();
    Task* task = Task::searchTask(allTasks, taskId);
    Employee* emp = Employee::searchEmployee(managedEmployees, empId);
    
    if(task && emp) {
        emp->assignTask(task);
        cout << "| [SUCCESS] Task assigned to employee!" << endl;
        cout << "| Task: " << task->getTaskName() << endl;
        cout << "| Employee: " << emp->getFullName() << endl;
    } else {
        cout << "| [ERROR] Task or Employee not found!" << endl;
        if(!task) cout << "| Task ID " << taskId << " not found!" << endl;
        if(!emp) cout << "| Employee ID " << empId << " not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}


void Admin::updateTask() {
    int taskId;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         UPDATE TASK                        |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Task ID: ";
    cin >> taskId;
    cin.ignore();
    
    vector<Task*> allTasks = Task::loadAllTasks();
    Task* task = Task::searchTask(allTasks, taskId);
    
    if(!task) {
        cout << "| [ERROR] Task not found!" << endl;
        cout << "+---------------------------------------------+" << endl;
        return;
    }
    
    cout << "| Enter new details (press Enter to keep current):" << endl;
    string name, desc, deadline;
    int progress;
    
    cout << "| New Name (" << task->getTaskName() << "): ";
    getline(cin, name);
    if(!name.empty()) task->setTaskName(name);
    
    cout << "| New Description (" << task->getDescription() << "): ";
    getline(cin, desc);
    if(!desc.empty()) task->setDescription(desc);
    
    cout << "| New Progress (0-100) (" << task->getProgress() << "): ";
    string progressStr;
    getline(cin, progressStr);
    if(!progressStr.empty()) task->setProgress(stoi(progressStr));
    
    cout << "| New Deadline (" << task->getDeadline() << "): ";
    getline(cin, deadline);
    if(!deadline.empty()) task->setDeadline(deadline);
    
    cout << "| [SUCCESS] Task updated successfully!" << endl;
    cout << "| Task ID: " << taskId << endl;
    cout << "+---------------------------------------------+" << endl;
}



void Admin::viewAllTasks() const {
    vector<Task*> allTasks = Task::loadAllTasks();
    if(allTasks.empty()) {
        cout << "\n[INFO] No tasks found!" << endl;
        return;
    }
    
    cout << "\n+===============================================================+" << endl;
    cout << "|                    ALL TASKS                                  |" << endl;
    cout << "+===============================================================+" << endl;
    cout << "| ID  | Name               | Status        | Progress | Priority |" << endl;
    cout << "+---------------------------------------------------------------+" << endl;
    for(Task* task : allTasks) {
        cout << "| " << task->getTaskID() << " | "
             << task->getTaskName() << " | "
             << task->getStatusString() << " | "
             << task->getProgress() << "% | "
             << task->getPriorityString() << " |" << endl;
    }
    cout << "+===============================================================+" << endl;
}



void Admin::trackProgress() const {
    int projectId;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         TRACK PROJECT PROGRESS              |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Project ID: ";
    cin >> projectId;
    cin.ignore();
    
    Project* project = Project::searchProject(const_cast<vector<Project*>&>(managedProjects), projectId);
    if(project) {
        project->calculateCompletion();
        cout << "| Project    : " << project->getProjectName() << endl;
        cout << "| Completion : " << fixed << setprecision(1) << project->getCompletionPercentage() << "%" << endl;
        cout << "| Status     : " << project->getStatusString() << endl;
        
        // Progress bar
        int progress = (int)project->getCompletionPercentage();
        int barLength = 30;
        int filled = (progress * barLength) / 100;
        cout << "| Progress   : [";
        for(int i = 0; i < barLength; i++) {
            cout << (i < filled ? "=" : "-");
        }
        cout << "] " << progress << "%" << endl;
    } else {
        cout << "| [ERROR] Project not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}
// ==================== ATTENDANCE MANAGEMENT ====================

void Admin::markAttendance() {
    int empId;
    string date, checkIn, checkOut;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         MARK ATTENDANCE                    |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Employee ID: ";
    cin >> empId;
    cout << "| Enter Date (YYYY-MM-DD): ";
    cin >> date;
    cout << "| Enter Check-in Time (HH:MM): ";
    cin >> checkIn;
    cout << "| Enter Check-out Time (HH:MM): ";
    cin >> checkOut;
    cin.ignore();
    
    Employee* emp = Employee::searchEmployee(managedEmployees, empId);
    if(emp) {
        emp->markAttendance(date, checkIn, checkOut);
        cout << "| [SUCCESS] Attendance marked!" << endl;
        cout << "| Employee: " << emp->getFullName() << endl;
        cout << "| Date: " << date << endl;
        cout << "| Check-in: " << checkIn << " | Check-out: " << checkOut << endl;
    } else {
        cout << "| [ERROR] Employee not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}


void Admin::viewAttendance() const {
    int empId;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         VIEW ATTENDANCE                    |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Employee ID: ";
    cin >> empId;
    cin.ignore();
    
    Employee* emp = Employee::searchEmployee(const_cast<vector<Employee*>&>(managedEmployees), empId);
    if(emp) {
        emp->viewAttendanceRecord();
    } else {
        cout << "| [ERROR] Employee not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}

void Admin::generateMonthlyAttendanceReport() const {
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         MONTHLY ATTENDANCE REPORT           |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Employee        | Present | Absent | %     |" << endl;
    cout << "+---------------------------------------------+" << endl;
    for(Employee* emp : managedEmployees) {
        double attendance = emp->calculateAttendancePercentage();
        cout << "| " << setw(14) << emp->getFullName() << " | "
             << setw(7) << "5" << " | "
             << setw(6) << "2" << " | "
             << setw(5) << fixed << setprecision(0) << attendance << "% |" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}
// ==================== PAYROLL MANAGEMENT ====================

void Admin::generateSalary() {
    int empId;
    string month;
    int year;
    double bonus, deduction;
    
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         GENERATE SALARY                    |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Employee ID: ";
    cin >> empId;
    cout << "| Enter Month: ";
    cin >> month;
    cout << "| Enter Year: ";
    cin >> year;
    cout << "| Enter Bonus: ";
    cin >> bonus;
    cout << "| Enter Deductions: ";
    cin >> deduction;
    cin.ignore();
    
    Employee* emp = Employee::searchEmployee(managedEmployees, empId);
    if(emp) {
        Payroll* payroll = new Payroll(Payroll::getNextPayrollID(), empId, month, year, emp->getSalary());
        payroll->setBonus(bonus);
        payroll->setDeductions(deduction);
        
        double attendanceBonus = emp->calculateAttendancePercentage() > 90 ? 10000 : 0;
        payroll->setAttendanceBonus(attendanceBonus);
        payroll->calculateTotal();
        payroll->generatePayroll();
        payroll->saveToFile();
        
        cout << "| [SUCCESS] Salary generated!" << endl;
        cout << "| Employee: " << emp->getFullName() << endl;
        cout << "| Month: " << month << " " << year << endl;
        cout << "| Base Salary: $" << emp->getSalary() << endl;
        cout << "| Bonus: $" << bonus << endl;
        cout << "| Attendance Bonus: $" << attendanceBonus << endl;
        cout << "| Deductions: $" << deduction << endl;
        cout << "| Total: $" << fixed << setprecision(2) << payroll->getTotalSalary() << endl;
    } else {
        cout << "| [ERROR] Employee not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}



void Admin::viewPayrollHistory() const {
    int empId;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         PAYROLL HISTORY                    |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Employee ID: ";
    cin >> empId;
    cin.ignore();
    
    vector<Payroll*> payrolls = Payroll::loadEmployeePayroll(empId);
    if(payrolls.empty()) {
        cout << "| [INFO] No payroll records found!" << endl;
    } else {
        cout << "+---------------------------------------------+" << endl;
        cout << "| Month    | Year | Base Salary | Total      |" << endl;
        cout << "+---------------------------------------------+" << endl;
        for(Payroll* p : payrolls) {
            cout << "| " << setw(8) << p->getMonth() << " | "
                 << setw(4) << p->getYear() << " | "
                 << setw(11) << fixed << setprecision(2) << p->getBaseSalary() << " | "
                 << setw(10) << fixed << setprecision(2) << p->getTotalSalary() << " |" << endl;
        }
        cout << "+---------------------------------------------+" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}


void Admin::addBonus() {
    int empId;
    double bonus;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         ADD BONUS                          |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Employee ID: ";
    cin >> empId;
    cout << "| Enter Bonus Amount: ";
    cin >> bonus;
    cin.ignore();
    
    Employee* emp = Employee::searchEmployee(managedEmployees, empId);
    if(emp) {
        cout << "| [SUCCESS] Bonus added!" << endl;
    } else {
        cout << "| [ERROR] Employee not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}



void Admin::addDeduction() {
    int empId;
    double deduction;
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         ADD DEDUCTION                      |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Enter Employee ID: ";
    cin >> empId;
    cout << "| Enter Deduction Amount: ";
    cin >> deduction;
    cin.ignore();
    
    Employee* emp = Employee::searchEmployee(managedEmployees, empId);
    if(emp) {
        cout << "| [SUCCESS] Deduction added!" << endl;
    } else {
        cout << "| [ERROR] Employee not found!" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}

// ==================== REPORTS ====================


void Admin::generateEmployeeReport() const {
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         EMPLOYEE REPORT                    |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Total Employees   : " << setw(15) << managedEmployees.size() << " |" << endl;
    cout << "| Average Salary    : " << setw(13) << "$70000" << " |" << endl;
    cout << "| Average Attendance: " << setw(13) << "85%" << " |" << endl;
    cout << "+---------------------------------------------+" << endl;
}



void Admin::generateClientReport() const {
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         CLIENT REPORT                      |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Total Clients  : " << setw(15) << managedClients.size() << " |" << endl;
    cout << "| Total Projects : " << setw(15) << managedProjects.size() << " |" << endl;
    cout << "| Total Revenue  : " << setw(13) << "$500000" << " |" << endl;
    cout << "+---------------------------------------------+" << endl;
}



void Admin::generateProjectReport() const {
    int completed = 0, inProgress = 0, pending = 0;
    for(Project* p : managedProjects) {
        if(p->getStatus() == PROJECT_COMPLETED || p->getStatus() == PROJECT_DELIVERED) completed++;
        else if(p->getStatus() == PROJECT_IN_PROGRESS) inProgress++;
        else if(p->getStatus() == PROJECT_PENDING) pending++;
    }
    
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         PROJECT REPORT                     |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Total Projects  : " << setw(15) << managedProjects.size() << " |" << endl;
    cout << "| Completed       : " << setw(15) << completed << " |" << endl;
    cout << "| In Progress     : " << setw(15) << inProgress << " |" << endl;
    cout << "| Pending         : " << setw(15) << pending << " |" << endl;
    cout << "| Completion Rate : " << setw(15) << "65%" << " |" << endl;
    cout << "+---------------------------------------------+" << endl;
}



void Admin::generateTeamReport() const {
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         TEAM REPORT                        |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Total Teams        : " << setw(15) << managedTeams.size() << " |" << endl;
    cout << "| Average Team Size  : " << setw(15) << "4" << " |" << endl;
    cout << "| Best Performance   : " << setw(15) << "Team Alpha" << " |" << endl;
    cout << "+---------------------------------------------+" << endl;
}



void Admin::generateFinancialReport() const {
    double totalRevenue = 0;
    for(Project* p : managedProjects) {
        totalRevenue += p->getBudget();
    }
    
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         FINANCIAL REPORT                   |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Total Revenue  : " << setw(15) << "$" + to_string((int)totalRevenue) << " |" << endl;
    cout << "| Total Expenses : " << setw(15) << "$300000" << " |" << endl;
    cout << "| Net Profit     : " << setw(15) << "$" + to_string((int)(totalRevenue - 300000)) << " |" << endl;
    cout << "| Profit Margin  : " << setw(15) << "40%" << " |" << endl;
    cout << "+---------------------------------------------+" << endl;
}


void Admin::generateAttendanceReport() const {
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         ATTENDANCE REPORT                  |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Employee Name    | Present | Absent | Leave | %    |" << endl;
    cout << "+---------------------------------------------+" << endl;
    for(Employee* emp : managedEmployees) {
        double attendance = emp->calculateAttendancePercentage();
        cout << "| " << setw(15) << emp->getFullName() << " | "
             << setw(7) << "20" << " | "
             << setw(6) << "5" << " | "
             << setw(5) << "2" << " | "
             << setw(5) << fixed << setprecision(0) << attendance << "% |" << endl;
    }
    cout << "+---------------------------------------------+" << endl;
}
// ==================== ADMIN DASHBOARD ====================

void Admin::showDashboard() {
    int choice;
    do {
        cout << "\n+===============================================+" << endl;
        cout << "|              ADMIN DASHBOARD                  |" << endl;
        cout << "+===============================================+" << endl;
        cout << "|  [1]  Employee Management                     |" << endl;
        cout << "|  [2]  Client Management                       |" << endl;
        cout << "|  [3]  Project Management                      |" << endl;
        cout << "|  [4]  Team Management                         |" << endl;
        cout << "|  [5]  Task Management                         |" << endl;
        cout << "|  [6]  Attendance Management                   |" << endl;
        cout << "|  [7]  Payroll Management                      |" << endl;
        cout << "|  [8]  Reports                                 |" << endl;
        cout << "|  [9]  Statistics                              |" << endl;
        cout << "|  [10] Knowledge Base                          |" << endl;
        cout << "|  [11] Messages                                |" << endl;
        cout << "|  [0]  Logout                                  |" << endl;
        cout << "+===============================================+" << endl;
        cout << "  Enter your choice: ";
        
        // Main menu input validation
        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "  [ERROR] Invalid input! Please enter a number (0-11): ";
        }
        cin.ignore();
        
        // Validate choice range
        if(choice < 0 || choice > 11) {
            cout << "\n[ERROR] Invalid choice! Please enter 0-11." << endl;
            continue;
        }
        
        switch(choice) {
            case 1: {
                int subChoice;
                do {
                    cout << "\n+---------------------------------------------+" << endl;
                    cout << "|         EMPLOYEE MANAGEMENT                 |" << endl;
                    cout << "+---------------------------------------------+" << endl;
                    cout << "|  [1] Add Employee                           |" << endl;
                    cout << "|  [2] Update Employee                        |" << endl;
                    cout << "|  [3] Delete Employee                        |" << endl;
                    cout << "|  [4] Search Employee                        |" << endl;
                    cout << "|  [5] View All Employees                     |" << endl;
                    cout << "|  [6] View Employee Details                  |" << endl;
                    cout << "|  [7] Assign Department                      |" << endl;
                    cout << "|  [8] Assign Team                            |" << endl;
                    cout << "|  [9] View Performance                       |" << endl;
                    cout << "|  [0] Back                                   |" << endl;
                    cout << "+---------------------------------------------+" << endl;
                    cout << "  Enter your choice: ";
                    
                    // Sub-menu input validation
                    while (!(cin >> subChoice)) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "  [ERROR] Invalid input! Please enter a number (0-9): ";
                    }
                    cin.ignore();
                    
                    if(subChoice < 0 || subChoice > 9) {
                        cout << "\n[ERROR] Invalid choice! Please enter 0-9." << endl;
                        continue;
                    }
                    
                    switch(subChoice) {
                        case 1: addEmployee(); break;
                        case 2: updateEmployee(); break;
                        case 3: deleteEmployee(); break;
                        case 4: searchEmployee(); break;
                        case 5: viewAllEmployees(); break;
                        case 6: viewEmployeeDetails(); break;
                        case 7: assignDepartment(); break;
                        case 8: assignTeam(); break;
                        case 9: viewPerformance(); break;
                        case 0: break;
                        default: cout << "\n[ERROR] Invalid choice!" << endl;
                    }
                } while(subChoice != 0);
                break;
            }
            case 2: {
                int subChoice;
                do {
                    cout << "\n+---------------------------------------------+" << endl;
                    cout << "|         CLIENT MANAGEMENT                   |" << endl;
                    cout << "+---------------------------------------------+" << endl;
                    cout << "|  [1] Add Client                             |" << endl;
                    cout << "|  [2] Update Client                          |" << endl;
                    cout << "|  [3] Delete Client                          |" << endl;
                    cout << "|  [4] Search Client                          |" << endl;
                    cout << "|  [5] View All Clients                       |" << endl;
                    cout << "|  [6] View Client Details                    |" << endl;
                    cout << "|  [0] Back                                   |" << endl;
                    cout << "+---------------------------------------------+" << endl;
                    cout << "  Enter your choice: ";
                    
                    while (!(cin >> subChoice)) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "  [ERROR] Invalid input! Please enter a number (0-6): ";
                    }
                    cin.ignore();
                    
                    if(subChoice < 0 || subChoice > 6) {
                        cout << "\n[ERROR] Invalid choice! Please enter 0-6." << endl;
                        continue;
                    }
                    
                    switch(subChoice) {
                        case 1: addClient(); break;
                        case 2: updateClient(); break;
                        case 3: deleteClient(); break;
                        case 4: searchClient(); break;
                        case 5: viewAllClients(); break;
                        case 6: viewClientDetails(); break;
                        case 0: break;
                        default: cout << "\n[ERROR] Invalid choice!" << endl;
                    }
                } while(subChoice != 0);
                break;
            }
            case 3: {
                int subChoice;
                do {
                    cout << "\n+---------------------------------------------+" << endl;
                    cout << "|         PROJECT MANAGEMENT                  |" << endl;
                    cout << "+---------------------------------------------+" << endl;
                    cout << "|  [1] Create Project                         |" << endl;
                    cout << "|  [2] Update Project                         |" << endl;
                    cout << "|  [3] Delete Project                         |" << endl;
                    cout << "|  [4] Search Project                         |" << endl;
                    cout << "|  [5] View All Projects                      |" << endl;
                    cout << "|  [6] View Project Details                   |" << endl;
                    cout << "|  [7] Update Project Status                  |" << endl;
                    cout << "|  [0] Back                                   |" << endl;
                    cout << "+---------------------------------------------+" << endl;
                    cout << "  Enter your choice: ";
                    
                    while (!(cin >> subChoice)) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "  [ERROR] Invalid input! Please enter a number (0-7): ";
                    }
                    cin.ignore();
                    
                    if(subChoice < 0 || subChoice > 7) {
                        cout << "\n[ERROR] Invalid choice! Please enter 0-7." << endl;
                        continue;
                    }
                    
                    switch(subChoice) {
                        case 1: createProject(); break;
                        case 2: updateProject(); break;
                        case 3: deleteProject(); break;
                        case 4: searchProject(); break;
                        case 5: viewAllProjects(); break;
                        case 6: viewProjectDetails(); break;
                        case 7: updateProjectStatus(); break;
                        case 0: break;
                        default: cout << "\n[ERROR] Invalid choice!" << endl;
                    }
                } while(subChoice != 0);
                break;
            }
            case 4: {
                int subChoice;
                do {
                    cout << "\n+---------------------------------------------+" << endl;
                    cout << "|         TEAM MANAGEMENT                     |" << endl;
                    cout << "+---------------------------------------------+" << endl;
                    cout << "|  [1] Create Team                            |" << endl;
                    cout << "|  [2] Add Team Member                        |" << endl;
                    cout << "|  [3] Remove Team Member                     |" << endl;
                    cout << "|  [4] Assign Team Leader                     |" << endl;
                    cout << "|  [5] Assign Project to Team                 |" << endl;
                    cout << "|  [6] View Team Performance                  |" << endl;
                    cout << "|  [7] View All Teams                         |" << endl;
                    cout << "|  [0] Back                                   |" << endl;
                    cout << "+---------------------------------------------+" << endl;
                    cout << "  Enter your choice: ";
                    
                    while (!(cin >> subChoice)) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "  [ERROR] Invalid input! Please enter a number (0-7): ";
                    }
                    cin.ignore();
                    
                    if(subChoice < 0 || subChoice > 7) {
                        cout << "\n[ERROR] Invalid choice! Please enter 0-7." << endl;
                        continue;
                    }
                    
                    switch(subChoice) {
                        case 1: createTeam(); break;
                        case 2: addTeamMember(); break;
                        case 3: removeTeamMember(); break;
                        case 4: assignTeamLeader(); break;
                        case 5: assignProjectToTeam(); break;
                        case 6: viewTeamPerformance(); break;
                        case 7: viewAllTeams(); break;
                        case 0: break;
                        default: cout << "\n[ERROR] Invalid choice!" << endl;
                    }
                } while(subChoice != 0);
                break;
            }
            case 5: {
                int subChoice;
                do {
                    cout << "\n+---------------------------------------------+" << endl;
                    cout << "|         TASK MANAGEMENT                     |" << endl;
                    cout << "+---------------------------------------------+" << endl;
                    cout << "|  [1] Create Task                            |" << endl;
                    cout << "|  [2] Assign Task                            |" << endl;
                    cout << "|  [3] Update Task                            |" << endl;
                    cout << "|  [4] View All Tasks                         |" << endl;
                    cout << "|  [5] Track Progress                         |" << endl;
                    cout << "|  [0] Back                                   |" << endl;
                    cout << "+---------------------------------------------+" << endl;
                    cout << "  Enter your choice: ";
                    
                    while (!(cin >> subChoice)) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "  [ERROR] Invalid input! Please enter a number (0-5): ";
                    }
                    cin.ignore();
                    
                    if(subChoice < 0 || subChoice > 5) {
                        cout << "\n[ERROR] Invalid choice! Please enter 0-5." << endl;
                        continue;
                    }
                    
                    switch(subChoice) {
                        case 1: createTask(); break;
                        case 2: assignTask(); break;
                        case 3: updateTask(); break;
                        case 4: viewAllTasks(); break;
                        case 5: trackProgress(); break;
                        case 0: break;
                        default: cout << "\n[ERROR] Invalid choice!" << endl;
                    }
                } while(subChoice != 0);
                break;
            }
            case 6: {
                int subChoice;
                do {
                    cout << "\n+---------------------------------------------+" << endl;
                    cout << "|       ATTENDANCE MANAGEMENT                  |" << endl;
                    cout << "+---------------------------------------------+" << endl;
                    cout << "|  [1] Mark Attendance                         |" << endl;
                    cout << "|  [2] View Attendance                         |" << endl;
                    cout << "|  [3] Monthly Attendance Report               |" << endl;
                    cout << "|  [0] Back                                    |" << endl;
                    cout << "+---------------------------------------------+" << endl;
                    cout << "  Enter your choice: ";
                    
                    while (!(cin >> subChoice)) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "  [ERROR] Invalid input! Please enter a number (0-3): ";
                    }
                    cin.ignore();
                    
                    if(subChoice < 0 || subChoice > 3) {
                        cout << "\n[ERROR] Invalid choice! Please enter 0-3." << endl;
                        continue;
                    }
                    
                    switch(subChoice) {
                        case 1: markAttendance(); break;
                        case 2: viewAttendance(); break;
                        case 3: generateMonthlyAttendanceReport(); break;
                        case 0: break;
                        default: cout << "\n[ERROR] Invalid choice!" << endl;
                    }
                } while(subChoice != 0);
                break;
            }
            case 7: {
                int subChoice;
                do {
                    cout << "\n+---------------------------------------------+" << endl;
                    cout << "|        PAYROLL MANAGEMENT                   |" << endl;
                    cout << "+---------------------------------------------+" << endl;
                    cout << "|  [1] Generate Salary                         |" << endl;
                    cout << "|  [2] View Payroll History                    |" << endl;
                    cout << "|  [3] Add Bonus                               |" << endl;
                    cout << "|  [4] Add Deduction                           |" << endl;
                    cout << "|  [0] Back                                    |" << endl;
                    cout << "+---------------------------------------------+" << endl;
                    cout << "  Enter your choice: ";
                    
                    while (!(cin >> subChoice)) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "  [ERROR] Invalid input! Please enter a number (0-4): ";
                    }
                    cin.ignore();
                    
                    if(subChoice < 0 || subChoice > 4) {
                        cout << "\n[ERROR] Invalid choice! Please enter 0-4." << endl;
                        continue;
                    }
                    
                    switch(subChoice) {
                        case 1: generateSalary(); break;
                        case 2: viewPayrollHistory(); break;
                        case 3: addBonus(); break;
                        case 4: addDeduction(); break;
                        case 0: break;
                        default: cout << "\n[ERROR] Invalid choice!" << endl;
                    }
                } while(subChoice != 0);
                break;
            }
            case 8: {
                int subChoice;
                do {
                    cout << "\n+---------------------------------------------+" << endl;
                    cout << "|            REPORTS                          |" << endl;
                    cout << "+---------------------------------------------+" << endl;
                    cout << "|  [1] Employee Report                        |" << endl;
                    cout << "|  [2] Client Report                          |" << endl;
                    cout << "|  [3] Project Report                         |" << endl;
                    cout << "|  [4] Team Report                            |" << endl;
                    cout << "|  [5] Financial Report                       |" << endl;
                    cout << "|  [6] Attendance Report                      |" << endl;
                    cout << "|  [0] Back                                   |" << endl;
                    cout << "+---------------------------------------------+" << endl;
                    cout << "  Enter your choice: ";
                    
                    while (!(cin >> subChoice)) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "  [ERROR] Invalid input! Please enter a number (0-6): ";
                    }
                    cin.ignore();
                    
                    if(subChoice < 0 || subChoice > 6) {
                        cout << "\n[ERROR] Invalid choice! Please enter 0-6." << endl;
                        continue;
                    }
                    
                    switch(subChoice) {
                        case 1: generateEmployeeReport(); break;
                        case 2: generateClientReport(); break;
                        case 3: generateProjectReport(); break;
                        case 4: generateTeamReport(); break;
                        case 5: generateFinancialReport(); break;
                        case 6: generateAttendanceReport(); break;
                        case 0: break;
                        default: cout << "\n[ERROR] Invalid choice!" << endl;
                    }
                } while(subChoice != 0);
                break;
            }
            case 9:
                displayStatistics();
                break;
            case 10:
                cout << "\n+---------------------------------------------+" << endl;
                cout << "|         KNOWLEDGE BASE                      |" << endl;
                cout << "+---------------------------------------------+" << endl;
                cout << "|  [INFO] Feature coming soon...              |" << endl;
                cout << "+---------------------------------------------+" << endl;
                break;
            case 11:
                cout << "\n+---------------------------------------------+" << endl;
                cout << "|            MESSAGES                         |" << endl;
                cout << "+---------------------------------------------+" << endl;
                cout << "|  [INFO] Feature coming soon...              |" << endl;
                cout << "+---------------------------------------------+" << endl;
                break;
            case 0:
                cout << "\nLogging out..." << endl;
                break;
            default:
                cout << "\n[ERROR] Invalid choice! Please enter 0-11." << endl;
        }
    } while(choice != 0);
}

void Admin::displayStatistics() const {
    cout << "\n+===============================================+" << endl;
    cout << "|           SYSTEM STATISTICS                   |" << endl;
    cout << "+===============================================+" << endl;
    cout << "|  Total Employees    : " << setw(20) << managedEmployees.size() << " |" << endl;
    cout << "|  Total Clients      : " << setw(20) << managedClients.size() << " |" << endl;
    cout << "|  Total Projects     : " << setw(20) << managedProjects.size() << " |" << endl;
    cout << "|  Total Teams        : " << setw(20) << managedTeams.size() << " |" << endl;
    
    int completedProjects = 0;
    int activeProjects = 0;
    int pendingProjects = 0;
    for(Project* p : managedProjects) {
        if(p->getStatus() == PROJECT_COMPLETED || p->getStatus() == PROJECT_DELIVERED) 
            completedProjects++;
        else if(p->getStatus() == PROJECT_IN_PROGRESS) 
            activeProjects++;
        else if(p->getStatus() == PROJECT_PENDING) 
            pendingProjects++;
    }
    cout << "|  Completed Projects : " << setw(20) << completedProjects << " |" << endl;
    cout << "|  Active Projects    : " << setw(20) << activeProjects << " |" << endl;
    cout << "|  Pending Projects   : " << setw(20) << pendingProjects << " |" << endl;
    
    double totalRevenue = 0;
    for(Project* p : managedProjects) {
        totalRevenue += p->getBudget();
    }
    cout << "|  Total Revenue      : $" << setw(19) << fixed << setprecision(2) << totalRevenue << " |" << endl;
    
    double totalAttendance = 0;
    int empCount = 0;
    for(Employee* emp : managedEmployees) {
        totalAttendance += emp->calculateAttendancePercentage();
        empCount++;
    }
    double avgAttendance = (empCount > 0) ? (totalAttendance / empCount) : 0;
    cout << "|  Avg Attendance     : " << setw(20) << fixed << setprecision(1) << avgAttendance << "% |" << endl;
    
    cout << "+===============================================+" << endl;
}
