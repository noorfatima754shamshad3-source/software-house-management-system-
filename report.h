#ifndef REPORT_H
#define REPORT_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Report {
private:
    int reportID;
    string reportName;
    string reportType;
    string generatedDate;
    string content;
    string generatedBy;

public:
    Report();
    Report(int id, string name, string type, string content, string generatedBy);
    ~Report();

    // Getters
    int getReportID() const;
    string getReportName() const;
    string getReportType() const;
    string getGeneratedDate() const;
    string getContent() const;
    string getGeneratedBy() const;

    // Setters
    void setContent(string content);

    // Display
    void displayReport() const;

    // File Operations
    void saveToFile() const;
    static vector<Report*> loadAllReports();
};

#endif