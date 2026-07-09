#ifndef MESSAGE_H
#define MESSAGE_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Message {
private:
    int messageID;
    int senderID;
    int receiverID;
    string senderRole;
    string receiverRole;
    string subject;
    string content;
    string timestamp;
    bool isRead;

public:
    Message();
    Message(int id, int sender, int receiver, string senderRole,
            string receiverRole, string subject, string content);
    ~Message();

    // Getters
    int getMessageID() const;
    int getSenderID() const;
    int getReceiverID() const;
    string getSenderRole() const;
    string getReceiverRole() const;
    string getSubject() const;
    string getContent() const;
    string getTimestamp() const;
    bool getIsRead() const;

    // Setters
    void markAsRead();
    void setSubject(string subject);
    void setContent(string content);

    // Display
    void displayMessage() const;

    // File Operations
    void saveToFile() const;
    static vector<Message*> loadUserMessages(int userID);
    static vector<Message*> loadUnreadMessages(int userID);
};

#endif