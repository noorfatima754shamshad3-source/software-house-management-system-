#ifndef KNOWLEDGE_BASE_H
#define KNOWLEDGE_BASE_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class KnowledgeBase {
private:
    int docID;
    string title;
    string category;
    string content;
    string author;
    string uploadDate;
    vector<string> tags;

public:
    KnowledgeBase();
    KnowledgeBase(int id, string title, string category, 
                  string content, string author);
    ~KnowledgeBase();

    // Getters
    int getDocID() const;
    string getTitle() const;
    string getCategory() const;
    string getContent() const;
    string getAuthor() const;
    string getUploadDate() const;
    vector<string> getTags() const;

    // Setters
    void setTitle(string title);
    void setCategory(string category);
    void setContent(string content);
    void addTag(string tag);

    // Search
    bool containsKeyword(string keyword) const;

    // Display
    void displayDetails() const;

    // File Operations
    void saveToFile() const;
    static vector<KnowledgeBase*> loadAllDocuments();
    static vector<KnowledgeBase*> searchByKeyword(string keyword);
};

#endif