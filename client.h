#ifndef CLIENT_H
#define CLIENT_H

#include "User.h"
#include "Project.h"
#include <vector>

class Client : public User {
private:
    string companyName;
    string country;
    string contractDetails;
    vector<Project*> projects;
    vector<double> payments;

public:
    Client();
    Client(int id, string name, string email, string phone,
           string username, string password, string companyName,
           string country, string contractDetails);
    ~Client();

    // Getters
    string getCompanyName() const;
    string getCountry() const;
    string getContractDetails() const;
    int getProjectCount() const;
    double getTotalPayments() const;

    // Setters
    void setCompanyName(string name);
    void setCountry(string country);
    void setContractDetails(string details);

    // Override Virtual Functions
    void displayProfile() const override;
    void saveToFile() const override;
    bool loadFromFile(int id) override;

    // Business Logic
    void addProject(Project* project);
    void makePayment(double amount);
    void sendFeedback(string message);
    void submitRequirements(string projectName, string requirements);
    void viewProjects() const;
    void viewProjectProgress(int projectID) const;

    // Client Dashboard
    void showDashboard();

    // Static methods
    static Client* searchClient(vector<Client*>& clients, int id);
    static vector<Client*> loadAllClients();
};

#endif