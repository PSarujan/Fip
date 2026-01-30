# Eco-Clean Laundry Management System

## Fundamentals in Programming (FIP) Assignment

---

## 1. Introduction

Eco-Clean is a growing laundry service that currently uses a manual method to manage customers, orders, and billing. As the number of customers increases, the manual system becomes slow, inefficient, and more prone to errors such as losing records, miscalculating bills, and forgetting order statuses. To solve these problems, management has decided to implement a simple **menu-driven automated system** using fundamental programming concepts.

This assignment proposes, designs, develops, and tests a **C++ console-based application** to manage Eco-Clean’s operations. The system allows users to:

* Log in and log out
* View service packages
* Manage customer details
* Manage orders
* View company details
* Exit the system safely

The system is developed using **basic programming techniques** such as selection structures, loops, arrays, functions, and file handling. The focus is on **clarity, correctness, and user-friendliness**, and the code is written in a **beginner-friendly style**.

---

## 2. System Objectives

The main objectives of this system are:

* To reduce manual work and human errors
* To store customer and order details safely
* To make the system easy to use through a menu-driven interface
* To improve efficiency and speed of daily operations
* To provide accurate billing and order tracking

---

## 3. System Scope

The system will:

* Store customer details (ID, name, phone)
* Store order details (order ID, customer ID, service type, status)
* Allow adding, updating, deleting, and viewing records
* Use **files** to save data permanently
* Use **functions** to modularize the program

The system will not include:

* Online payments
* Graphical user interface (GUI)
* Network or multi-user features

---

## 4. Task 1 – System Design

### 4.1 Explanation of Control Structures

#### 4.1.1 Selection Structures

Selection structures such as **if**, **if-else**, and **switch** are used to make decisions in the program.

In this system:

* `if` is used to check login details
* `if-else` is used to validate user inputs
* `switch` is used in the main menu to perform different actions based on the user’s choice

**Example:**

* If the user selects option 1 → Show service packages
* If the user selects option 2 → Manage customers

This makes the program **interactive and intelligent**.

#### 4.1.2 Repetition Structures

Repetition structures such as **while** and **do-while** loops are used to repeat operations.

In this system:

* The main menu runs inside a loop until the user chooses “Exit”
* Loops are used to read records from files
* Loops are used to display lists of customers and orders

This allows the system to **keep running continuously** until the user decides to exit.

---

### 4.2 Advantages of Modularization

Modularization means dividing a big program into **small, manageable functions**.

Advantages:

* Easier to understand
* Easier to debug
* Easier to modify
* Code can be reused
* Improves program structure

In this system, separate functions are created for:

* Login
* Main menu
* Customer management
* Order management
* File handling

---

### 4.3 Proposed Modules

* `login()`
* `mainMenu()`
* `showServices()`
* `addCustomer()`
* `viewCustomers()`
* `deleteCustomer()`
* `addOrder()`
* `viewOrders()`
* `updateOrderStatus()`
* `showCompanyDetails()`

---

### 4.4 Flowchart Descriptions (Textual)

#### 4.4.1 Main Program Flow

Start → Login → If success → Show Menu → User selects option → Call relevant function → Return to menu → Exit → End

#### 4.4.2 Login Flow

Start → Enter username & password → Check → If correct → Continue → Else → Try again

#### 4.4.3 Customer Management Flow

Menu → Add / View / Delete → Perform action → Save to file → Return to menu

#### 4.4.4 Order Management Flow

Menu → Add order / View orders / Update status → Perform action → Save to file → Return to menu

---

## 5. Task 2 – C++ Program Implementation

> The following program is written in a **simple beginner style** and uses **files and functions**.

```cpp
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void login();
void mainMenu();
void showServices();
void addCustomer();
void viewCustomers();
void deleteCustomer();
void addOrder();
void viewOrders();
void updateOrderStatus();
void showCompanyDetails();

int main()
{
    login();
    mainMenu();
    return 0;
}

void login()
{
    string user, pass;
    do
    {
        cout << "\n--- Eco-Clean Login ---" << endl;
        cout << "Username: ";
        cin >> user;
        cout << "Password: ";
        cin >> pass;

        if (user == "admin" && pass == "1234")
        {
            cout << "Login successful!" << endl;
            break;
        }
        else
        {
            cout << "Wrong login. Try again!" << endl;
        }
    } while (true);
}

void mainMenu()
{
    int choice;
    do
    {
        cout << "\n--- Main Menu ---" << endl;
        cout << "1. View Services" << endl;
        cout << "2. Add Customer" << endl;
        cout << "3. View Customers" << endl;
        cout << "4. Delete Customer" << endl;
        cout << "5. Add Order" << endl;
        cout << "6. View Orders" << endl;
        cout << "7. Update Order Status" << endl;
        cout << "8. Company Details" << endl;
        cout << "9. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1: showServices(); break;
        case 2: addCustomer(); break;
        case 3: viewCustomers(); break;
        case 4: deleteCustomer(); break;
        case 5: addOrder(); break;
        case 6: viewOrders(); break;
        case 7: updateOrderStatus(); break;
        case 8: showCompanyDetails(); break;
        case 9: cout << "Exiting program..." << endl; break;
        default: cout << "Invalid choice!" << endl;
        }

    } while (choice != 9);
}

void showServices()
{
    cout << "\n--- Services ---" << endl;
    cout << "1. Wash and Fold" << endl;
    cout << "2. Dry Cleaning" << endl;
    cout << "3. Ironing" << endl;
}

void addCustomer()
{
    ofstream file("customers.txt", ios::app);
    int id;
    string name, phone;

    cout << "Enter Customer ID: ";
    cin >> id;
    cout << "Enter Name: ";
    cin >> name;
    cout << "Enter Phone: ";
    cin >> phone;

    file << id << " " << name << " " << phone << endl;
    file.close();

    cout << "Customer added successfully!" << endl;
}

void viewCustomers()
{
    ifstream file("customers.txt");
    int id;
    string name, phone;

    cout << "\n--- Customer List ---" << endl;
    while (file >> id >> name >> phone)
    {
        cout << id << " " << name << " " << phone << endl;
    }
    file.close();
}

void deleteCustomer()
{
    int delId, id;
    string name, phone;
    ifstream file("customers.txt");
    ofstream temp("temp.txt");

    cout << "Enter Customer ID to delete: ";
    cin >> delId;

    while (file >> id >> name >> phone)
    {
        if (id != delId)
        {
            temp << id << " " << name << " " << phone << endl;
        }
    }

    file.close();
    temp.close();
    remove("customers.txt");
    rename("temp.txt", "customers.txt");

    cout << "Customer deleted (if existed)." << endl;
}

void addOrder()
{
    ofstream file("orders.txt", ios::app);
    int oid, cid;
    string service, status;

    cout << "Enter Order ID: ";
    cin >> oid;
    cout << "Enter Customer ID: ";
    cin >> cid;
    cout << "Enter Service: ";
    cin >> service;
    status = "Pending";

    file << oid << " " << cid << " " << service << " " << status << endl;
    file.close();

    cout << "Order added successfully!" << endl;
}

void viewOrders()
{
    ifstream file("orders.txt");
    int oid, cid;
    string service, status;

    cout << "\n--- Orders List ---" << endl;
    while (file >> oid >> cid >> service >> status)
    {
        cout << oid << " " << cid << " " << service << " " << status << endl;
    }
    file.close();
}

void updateOrderStatus()
{
    int upId, oid, cid;
    string service, status;
    ifstream file("orders.txt");
    ofstream temp("temp.txt");

    cout << "Enter Order ID to update: ";
    cin >> upId;

    while (file >> oid >> cid >> service >> status)
    {
        if (oid == upId)
        {
            cout << "Enter new status: ";
            cin >> status;
        }
        temp << oid << " " << cid << " " << service << " " << status << endl;
    }

    file.close();
    temp.close();
    remove("orders.txt");
    rename("temp.txt", "orders.txt");

    cout << "Order updated." << endl;
}

void showCompanyDetails()
{
    cout << "\nEco-Clean Laundry Service" << endl;
    cout << "Quality and eco-friendly laundry solutions." << endl;
}