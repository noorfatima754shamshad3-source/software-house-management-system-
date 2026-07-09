#include "client.h"
#include "project.h"
#include <fstream>
#include <sstream>
#include <iomanip>

// Default Constructor
Client::Client() : User() {
    companyName = "";
    country = "";
    contractDetails = "";
}

// Parameterized Constructor
Client::Client(int id, string name, string email, string phone,
               string username, string password, string companyName,
               string country, string contractDetails)
    : User(id, name, email, phone, username, password, ROLE_CLIENT) {
    this->companyName = companyName;
    this->country = country;
    this->contractDetails = contractDetails;
}

// Destructor
Client::~Client() {
    for(Project* p : projects) {
        // Don't delete projects here, they're managed by Admin
    }
}

// Getters
string Client::getCompanyName() const { return companyName; }
string Client::getCountry() const { return country; }
string Client::getContractDetails() const { return contractDetails; }
int Client::getProjectCount() const { return projects.size(); }
double Client::getTotalPayments() const {
    double total = 0;
    for(double p : payments) total += p;
    return total;
}

// Setters
void Client::setCompanyName(string name) {
    if(name.empty()) throw invalid_argument("Company name cannot be empty!");
    companyName = name;
}

void Client::setCountry(string country) {
    this->country = country;
}

void Client::setContractDetails(string details) {
    this->contractDetails = details;
}


void Client::displayProfile() const {
    cout << "\n+===============================================+" << endl;
    cout << "|           CLIENT PROFILE                      |" << endl;
    cout << "+===============================================+" << endl;
    cout << "| ID        : " << userID << endl;
    cout << "| Name      : " << fullName << endl;
    cout << "| Email     : " << email << endl;
    cout << "| Phone     : " << phone << endl;
    cout << "| Company   : " << companyName << endl;
    cout << "| Country   : " << country << endl;
    cout << "| Contract  : " << contractDetails << endl;
    cout << "| Projects  : " << projects.size() << endl;
    cout << "| Payments  : $" << getTotalPayments() << endl;
    cout << "+===============================================+" << endl;
}
void Client::saveToFile() const {
    ofstream file("data/users.txt", ios::app);
    if(file.is_open()) {
        file << userID << "|" << fullName << "|" << email << "|"
             << phone << "|" << username << "|" << password << "|"
             << (int)role << "|" << companyName << "|" << country << "|"
             << contractDetails << endl;
        file.close();
    }
    
    ofstream clientFile("data/clients.txt", ios::app);
    if(clientFile.is_open()) {
        clientFile << userID << "|" << fullName << "|" << email << "|"
                   << phone << "|" << username << "|" << password << "|"
                   << companyName << "|" << country << "|" << contractDetails << endl;
        clientFile.close();
    }
}

bool Client::loadFromFile(int id) {
    ifstream file("data/clients.txt");
    if(!file.is_open()) return false;
    
    string line;
    while(getline(file, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;
        while(getline(ss, token, '|')) {
            tokens.push_back(token);
        }
        
        if(tokens.size() >= 9 && stoi(tokens[0]) == id) {
            userID = stoi(tokens[0]);
            fullName = tokens[1];
            email = tokens[2];
            phone = tokens[3];
            username = tokens[4];
            password = tokens[5];
            companyName = tokens[6];
            country = tokens[7];
            contractDetails = tokens[8];
            role = ROLE_CLIENT;
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

// Business Logic
void Client::addProject(Project* project) {
    projects.push_back(project);
}

void Client::makePayment(double amount) {
    if(amount <= 0) {
        throw invalid_argument("Payment amount must be positive!");
    }
    payments.push_back(amount);
    cout << " Payment of $" << amount << " recorded!" << endl;
}

void Client::sendFeedback(string message) {
    cout << " Feedback sent: " << message << endl;
    // Would save to file in real implementation
}

void Client::submitRequirements(string projectName, string requirements) {
    cout << " Requirements submitted for " << projectName << endl;
    cout << "Requirements: " << requirements << endl;
}



void Client::viewProjects() const {
    if(projects.empty()) {
        cout << "\n[WARNING] No projects found!" << endl;
        return;
    }
    
    cout << "\n+---------------------------------------------------------------+" << endl;
    cout << "|                   YOUR PROJECTS                               |" << endl;
    cout << "+---------------------------------------------------------------+" << endl;
    cout << "| ID  | Name               | Status        | Progress           |" << endl;
    cout << "+---------------------------------------------------------------+" << endl;
    for(Project* p : projects) {
        cout << "| " << p->getProjectID() << " | "
             << p->getProjectName() << " | "
             << p->getStatusString() << " | "
             << fixed << setprecision(1) << p->getCompletionPercentage() << "% |" << endl;
    }
    cout << "+---------------------------------------------------------------+" << endl;
}
void Client::viewProjectProgress(int projectID) const {
    for(Project* p : projects) {
        if(p->getProjectID() == projectID) {
            cout << "\nProject: " << p->getProjectName() << endl;
            cout << "Status: " << p->getStatusString() << endl;
            cout << "Completion: " << p->getCompletionPercentage() << "%" << endl;
            cout << "Deadline: " << p->getDeadline() << endl;
            if(p->isOverdue()) {
                cout << " This project is overdue!" << endl;
            }
            return;
        }
    }
    cout << " Project not found!" << endl;
}



void Client::showDashboard() {
    int choice;
    do {
        cout << "\n+================================================+" << endl;
        cout << "|           CLIENT DASHBOARD                    |" << endl;
        cout << "+================================================+" << endl;
        cout << "|  Welcome, " << setw(38) << fullName << " |" << endl;
        cout << "|  Company: " << setw(38) << companyName << " |" << endl;
        cout << "+------------------------------------------------+" << endl;
        cout << "|  [1] View Profile                             |" << endl;
        cout << "|  [2] Update Profile                           |" << endl;
        cout << "|  [3] View My Projects                         |" << endl;
        cout << "|  [4] View Project Progress                    |" << endl;
        cout << "|  [5] Send Feedback                            |" << endl;
        cout << "|  [6] Submit Requirements                      |" << endl;
        cout << "|  [7] View Billing                             |" << endl;
        cout << "|  [8] Make Payment                             |" << endl;
        cout << "|  [0] Logout                                   |" << endl;
        cout << "+================================================+" << endl;
        cout << "  Enter your choice: ";
        
        // Menu input validation
        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "  [ERROR] Invalid input! Please enter a number (0-8): ";
        }
        cin.ignore();
        
        switch(choice) {
            case 1:
                displayProfile();
                break;
                
            case 2: {
                string name, email, phone, company, country;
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
                    size_t atPos = email.find('@');
                    size_t dotPos = email.find('.', atPos);
                    bool isValid = (atPos != string::npos && dotPos != string::npos && 
                                   atPos > 0 && dotPos > atPos + 1 && dotPos < email.length() - 1);
                    if(isValid) {
                        validEmail = true;
                    } else {
                        cout << "| [ERROR] Invalid email! Use user@domain.com" << endl;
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
                
                // Company name validation
                cout << "| Enter New Company (" << companyName << "): ";
                getline(cin, company);
                if(!company.empty()) {
                    bool isValid = true;
                    if(company.length() < 2) isValid = false;
                    if(isValid) setCompanyName(company);
                    else cout << "| [ERROR] Invalid company name! Min 2 characters." << endl;
                }
                
                // Country validation
                cout << "| Enter New Country (" << country << "): ";
                getline(cin, country);
                if(!country.empty()) {
                    bool isValid = true;
                    if(country.length() < 2) isValid = false;
                    for(char c : country) {
                        if(!isalpha(c) && !isspace(c)) {
                            isValid = false;
                            break;
                        }
                    }
                    if(isValid) setCountry(country);
                    else cout << "| [ERROR] Invalid country! Use only letters and spaces." << endl;
                }
                
                cout << "| [SUCCESS] Profile updated successfully!" << endl;
                cout << "+---------------------------------------------+" << endl;
                break;
            }
            
            case 3:
                if(projects.empty()) {
                    cout << "\n[INFO] No projects found!" << endl;
                } else {
                    viewProjects();
                }
                break;
                
            case 4: {
                if(projects.empty()) {
                    cout << "\n[INFO] No projects to view progress!" << endl;
                    break;
                }
                
                int id;
                cout << "\n+---------------------------------------------+" << endl;
                cout << "|         VIEW PROJECT PROGRESS               |" << endl;
                cout << "+---------------------------------------------+" << endl;
                
                // Display available projects
                cout << "| Your Projects:                              |" << endl;
                for(Project* p : projects) {
                    cout << "|   " << p->getProjectID() << ". " << p->getProjectName() 
                         << " [" << p->getStatusString() << "]" << endl;
                }
                
                // Project ID validation
                bool validProject = false;
                do {
                    cout << "| Enter Project ID: ";
                    while (!(cin >> id)) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "| [ERROR] Invalid input! Please enter a number: ";
                    }
                    cin.ignore();
                    
                    for(Project* p : projects) {
                        if(p->getProjectID() == id) {
                            validProject = true;
                            break;
                        }
                    }
                    if(!validProject) {
                        cout << "| [ERROR] Invalid Project ID! Choose from your list." << endl;
                    }
                } while(!validProject);
                
                viewProjectProgress(id);
                cout << "+---------------------------------------------+" << endl;
                break;
            }
            
            case 5: {
                string feedback;
                cout << "\n+---------------------------------------------+" << endl;
                cout << "|         SEND FEEDBACK                      |" << endl;
                cout << "+---------------------------------------------+" << endl;
                
                // Feedback validation
                bool validFeedback = false;
                do {
                    cout << "| Enter your feedback (min 10 chars): ";
                    getline(cin, feedback);
                    if(feedback.length() >= 10) {
                        validFeedback = true;
                    } else {
                        cout << "| [ERROR] Feedback too short! Minimum 10 characters." << endl;
                    }
                } while(!validFeedback);
                
                sendFeedback(feedback);
                cout << "| [SUCCESS] Feedback sent successfully!" << endl;
                cout << "+---------------------------------------------+" << endl;
                break;
            }
            
            case 6: {
                string projectName, requirements;
                cout << "\n+---------------------------------------------+" << endl;
                cout << "|         SUBMIT REQUIREMENTS                 |" << endl;
                cout << "+---------------------------------------------+" << endl;
                
                // Project name validation
                bool validProjectName = false;
                do {
                    cout << "| Enter Project Name: ";
                    getline(cin, projectName);
                    if(projectName.length() >= 3) {
                        validProjectName = true;
                    } else {
                        cout << "| [ERROR] Project name too short! Minimum 3 characters." << endl;
                    }
                } while(!validProjectName);
                
                // Requirements validation
                bool validRequirements = false;
                do {
                    cout << "| Enter Requirements (min 20 chars): ";
                    getline(cin, requirements);
                    if(requirements.length() >= 20) {
                        validRequirements = true;
                    } else {
                        cout << "| [ERROR] Requirements too short! Minimum 20 characters." << endl;
                    }
                } while(!validRequirements);
                
                submitRequirements(projectName, requirements);
                cout << "| [SUCCESS] Requirements submitted successfully!" << endl;
                cout << "+---------------------------------------------+" << endl;
                break;
            }
            
            case 7: {
                cout << "\n+---------------------------------------------+" << endl;
                cout << "|         BILLING INFORMATION                |" << endl;
                cout << "+---------------------------------------------+" << endl;
                cout << "| Total Projects: " << projects.size() << endl;
                cout << "| Total Payments: $" << fixed << setprecision(2) << getTotalPayments() << endl;
                
                // Project-wise billing
                if(!projects.empty()) {
                    cout << "+---------------------------------------------+" << endl;
                    cout << "| Project-wise Breakdown:                    |" << endl;
                    for(Project* p : projects) {
                        cout << "|   " << p->getProjectName() 
                             << ": $" << fixed << setprecision(2) << p->getBudget() << endl;
                    }
                }
                cout << "+---------------------------------------------+" << endl;
                break;
            }
            
            case 8: {
                double amount;
                cout << "\n+---------------------------------------------+" << endl;
                cout << "|         MAKE PAYMENT                       |" << endl;
                cout << "+---------------------------------------------+" << endl;
                
                // Payment amount validation
                bool validAmount = false;
                do {
                    cout << "| Enter Payment Amount: $";
                    while (!(cin >> amount)) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "| [ERROR] Invalid input! Please enter a number: $";
                    }
                    cin.ignore();
                    
                    if(amount <= 0) {
                        cout << "| [ERROR] Amount must be greater than 0!" << endl;
                    } else if(amount > getTotalPayments() && getTotalPayments() > 0) {
                        cout << "| [ERROR] Amount exceeds total billing amount!" << endl;
                    } else {
                        validAmount = true;
                    }
                } while(!validAmount);
                
                try {
                    makePayment(amount);
                    cout << "| [SUCCESS] Payment of $" << fixed << setprecision(2) << amount << " made!" << endl;
                } catch(exception& e) {
                    cout << "| [ERROR] " << e.what() << endl;
                }
                cout << "+---------------------------------------------+" << endl;
                break;
            }
            
            case 0:
                cout << "\nLogging out..." << endl;
                break;
                
            default:
                cout << "\n[ERROR] Invalid choice! Please enter 0-8." << endl;
        }
    } while(choice != 0);
}
// Static methods
Client* Client::searchClient(vector<Client*>& clients, int id) {
    for(Client* cl : clients) {
        if(cl->getUserID() == id) {
            return cl;
        }
    }
    return nullptr;
}

vector<Client*> Client::loadAllClients() {
    vector<Client*> clients;
    ifstream file("data/clients.txt");
    if(!file.is_open()) return clients;
    
    string line;
    while(getline(file, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;
        while(getline(ss, token, '|')) {
            tokens.push_back(token);
        }
        
        if(tokens.size() >= 9) {
            Client* cl = new Client();
            cl->userID = stoi(tokens[0]);
            cl->fullName = tokens[1];
            cl->email = tokens[2];
            cl->phone = tokens[3];
            cl->username = tokens[4];
            cl->password = tokens[5];
            cl->companyName = tokens[6];
            cl->country = tokens[7];
            cl->contractDetails = tokens[8];
            cl->role = ROLE_CLIENT;
            clients.push_back(cl);
        }
    }
    file.close();
    return clients;
}