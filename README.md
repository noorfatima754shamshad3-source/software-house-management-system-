# software-house-management-system-
**Software House Management System** is a comprehensive application that automates the daily operations of a software company by managing clients, employees, projects, teams, tasks, attendance, andpayroll. It provides secure role-based access for Admin, Employees, and Clients, ensuring efficient collaboration, data management, and project tracking.
**Software House Management System – Project Explanation**

The **Software House Management System** is a console-based application developed in **C++** that simulates the real-world operations of a software company. The system provides secure **Sign Up** and **Sign In** functionality with role-based access for **Admin**, **Employee**, and **Client**. Each user has a separate dashboard with specific permissions. The Admin has complete control over employee, client, project, team, task, attendance, payroll, reports, and company data, while Employees can manage their assigned tasks, projects, attendance, and profile, and Clients can track their projects, communicate with the company, and view project progress.

This project is built using the principles of **Object-Oriented Programming (OOP)** in C++. It demonstrates **classes and objects** to represent different entities, **encapsulation** to protect data using private members and public functions, **inheritance** to derive Admin, Employee, and Client classes from a common User class, and **polymorphism** through virtual functions for role-specific behavior. The project also utilizes **constructors**, **destructors**, **file handling** for permanent data storage using text files, **exception handling** for error management, and modular programming using separate **header (.h)** and **implementation (.cpp)** files. These OOP concepts make the system organized, reusable, maintainable, and similar to a real software house management application.


=>The txt files you have to c raete is :
data/
│
├── users.txt          ← All user accounts (Admin, Employee, Client)
├── admin.txt          ← Admin specific data
├── employees.txt      ← Employee details
├── clients.txt        ← Client details
├── projects.txt       ← Project information
├── teams.txt          ← Team information
├── tasks.txt          ← Task details
├── attendance.txt     ← Attendance records
├── payroll.txt        ← Salary/payroll records
├── messages.txt       ← Internal messages
├── knowledgebase.txt  ← Knowledge base documents
└── reports.txt        ← Generated reports

=>And for joing all the files in vs code, enter this on terminal :
g++ -std=c++11 *.cpp -o software_house.exe
.\software_house.exe
