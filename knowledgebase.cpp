#include "knowledgebase.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>

static int nextDocID = 1;

// Default Constructor
KnowledgeBase::KnowledgeBase() {
    docID = 0;
    title = "";
    category = "";
    content = "";
    author = "";
    uploadDate = "";
}

// Parameterized Constructor
KnowledgeBase::KnowledgeBase(int id, string title, string category,
                             string content, string author) {
    this->docID = id;
    this->title = title;
    this->category = category;
    this->content = content;
    this->author = author;
    
    time_t now = time(0);
    uploadDate = ctime(&now);
    uploadDate.pop_back();
}

// Destructor
KnowledgeBase::~KnowledgeBase() {}

// Getters
int KnowledgeBase::getDocID() const { return docID; }
string KnowledgeBase::getTitle() const { return title; }
string KnowledgeBase::getCategory() const { return category; }
string KnowledgeBase::getContent() const { return content; }
string KnowledgeBase::getAuthor() const { return author; }
string KnowledgeBase::getUploadDate() const { return uploadDate; }
vector<string> KnowledgeBase::getTags() const { return tags; }

// Setters
void KnowledgeBase::setTitle(string title) {
    if(title.empty()) throw invalid_argument("Title cannot be empty!");
    this->title = title;
}

void KnowledgeBase::setCategory(string category) {
    this->category = category;
}

void KnowledgeBase::setContent(string content) {
    if(content.empty()) throw invalid_argument("Content cannot be empty!");
    this->content = content;
}

void KnowledgeBase::addTag(string tag) {
    if(!tag.empty()) {
        tags.push_back(tag);
    }
}

bool KnowledgeBase::containsKeyword(string keyword) const {
    if(title.find(keyword) != string::npos) return true;
    if(content.find(keyword) != string::npos) return true;
    for(string tag : tags) {
        if(tag.find(keyword) != string::npos) return true;
    }
    return false;
}


void KnowledgeBase::displayDetails() const {
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         KNOWLEDGE BASE DOCUMENT             |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| ID          : " << docID << endl;
    cout << "| Title       : " << title << endl;
    cout << "| Category    : " << category << endl;
    cout << "| Author      : " << author << endl;
    cout << "| Upload Date : " << uploadDate << endl;
    cout << "| Tags        : ";
    for(size_t i = 0; i < tags.size(); i++) {
        cout << tags[i];
        if(i < tags.size() - 1) cout << ", ";
    }
    cout << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Content:                                    |" << endl;
    cout << "| " << content << endl;
    cout << "+---------------------------------------------+" << endl;
}
void KnowledgeBase::saveToFile() const {
    ofstream file("data/knowledgebase.txt", ios::app);
    if(file.is_open()) {
        file << docID << "|" << title << "|" << category << "|"
             << content << "|" << author << "|" << uploadDate << "|";
        for(size_t i = 0; i < tags.size(); i++) {
            file << tags[i];
            if(i < tags.size() - 1) file << ",";
        }
        file << endl;
        file.close();
    }
}

vector<KnowledgeBase*> KnowledgeBase::loadAllDocuments() {
    vector<KnowledgeBase*> docs;
    ifstream file("data/knowledgebase.txt");
    if(!file.is_open()) return docs;
    
    string line;
    while(getline(file, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;
        while(getline(ss, token, '|')) {
            tokens.push_back(token);
        }
        
        if(tokens.size() >= 6) {
            KnowledgeBase* k = new KnowledgeBase();
            k->docID = stoi(tokens[0]);
            k->title = tokens[1];
            k->category = tokens[2];
            k->content = tokens[3];
            k->author = tokens[4];
            k->uploadDate = tokens[5];
            if(tokens.size() > 6) {
                stringstream tagSS(tokens[6]);
                string tag;
                while(getline(tagSS, tag, ',')) {
                    k->addTag(tag);
                }
            }
            docs.push_back(k);
        }
    }
    file.close();
    return docs;
}

vector<KnowledgeBase*> KnowledgeBase::searchByKeyword(string keyword) {
    vector<KnowledgeBase*> results;
    vector<KnowledgeBase*> all = loadAllDocuments();
    for(KnowledgeBase* k : all) {
        if(k->containsKeyword(keyword)) {
            results.push_back(k);
        }
    }
    return results;
}