#include "message.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>

static int nextMessageID = 1;

// Default Constructor
Message::Message() {
    messageID = 0;
    senderID = 0;
    receiverID = 0;
    senderRole = "";
    receiverRole = "";
    subject = "";
    content = "";
    timestamp = "";
    isRead = false;
}

// Parameterized Constructor
Message::Message(int id, int sender, int receiver, string senderRole,
                 string receiverRole, string subject, string content) {
    this->messageID = id;
    this->senderID = sender;
    this->receiverID = receiver;
    this->senderRole = senderRole;
    this->receiverRole = receiverRole;
    this->subject = subject;
    this->content = content;
    this->isRead = false;
    
    time_t now = time(0);
    timestamp = ctime(&now);
    timestamp.pop_back();
}

// Destructor
Message::~Message() {}

// Getters
int Message::getMessageID() const { return messageID; }
int Message::getSenderID() const { return senderID; }
int Message::getReceiverID() const { return receiverID; }
string Message::getSenderRole() const { return senderRole; }
string Message::getReceiverRole() const { return receiverRole; }
string Message::getSubject() const { return subject; }
string Message::getContent() const { return content; }
string Message::getTimestamp() const { return timestamp; }
bool Message::getIsRead() const { return isRead; }

// Setters
void Message::markAsRead() { isRead = true; }

void Message::setSubject(string subject) {
    if(subject.empty()) throw invalid_argument("Subject cannot be empty!");
    this->subject = subject;
}

void Message::setContent(string content) {
    if(content.empty()) throw invalid_argument("Content cannot be empty!");
    this->content = content;
}



void Message::displayMessage() const {
    cout << "\n+---------------------------------------------+" << endl;
    cout << "|         MESSAGE DETAILS                    |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| ID       : " << messageID << endl;
    cout << "| From     : " << senderRole << " [" << senderID << "]" << endl;
    cout << "| To       : " << receiverRole << " [" << receiverID << "]" << endl;
    cout << "| Subject  : " << subject << endl;
    cout << "| Time     : " << timestamp << endl;
    cout << "| Status   : " << (isRead ? "READ" : "UNREAD") << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "| Content:                                    |" << endl;
    cout << "| " << content << endl;
    cout << "+---------------------------------------------+" << endl;
}

void Message::saveToFile() const {
    ofstream file("data/messages.txt", ios::app);
    if(file.is_open()) {
        file << messageID << "|" << senderID << "|" << receiverID << "|"
             << senderRole << "|" << receiverRole << "|" << subject << "|"
             << content << "|" << timestamp << "|" << (isRead ? 1 : 0) << endl;
        file.close();
    }
}

vector<Message*> Message::loadUserMessages(int userID) {
    vector<Message*> messages;
    ifstream file("data/messages.txt");
    if(!file.is_open()) return messages;
    
    string line;
    while(getline(file, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;
        while(getline(ss, token, '|')) {
            tokens.push_back(token);
        }
        
        if(tokens.size() >= 9) {
            int sender = stoi(tokens[1]);
            int receiver = stoi(tokens[2]);
            if(sender == userID || receiver == userID) {
                Message* m = new Message();
                m->messageID = stoi(tokens[0]);
                m->senderID = sender;
                m->receiverID = receiver;
                m->senderRole = tokens[3];
                m->receiverRole = tokens[4];
                m->subject = tokens[5];
                m->content = tokens[6];
                m->timestamp = tokens[7];
                m->isRead = stoi(tokens[8]) == 1;
                messages.push_back(m);
            }
        }
    }
    file.close();
    return messages;
}

vector<Message*> Message::loadUnreadMessages(int userID) {
    vector<Message*> messages;
    ifstream file("data/messages.txt");
    if(!file.is_open()) return messages;
    
    string line;
    while(getline(file, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;
        while(getline(ss, token, '|')) {
            tokens.push_back(token);
        }
        
        if(tokens.size() >= 9) {
            int receiver = stoi(tokens[2]);
            bool isRead = stoi(tokens[8]) == 1;
            if(receiver == userID && !isRead) {
                Message* m = new Message();
                m->messageID = stoi(tokens[0]);
                m->senderID = stoi(tokens[1]);
                m->receiverID = receiver;
                m->senderRole = tokens[3];
                m->receiverRole = tokens[4];
                m->subject = tokens[5];
                m->content = tokens[6];
                m->timestamp = tokens[7];
                m->isRead = false;
                messages.push_back(m);
            }
        }
    }
    file.close();
    return messages;
}