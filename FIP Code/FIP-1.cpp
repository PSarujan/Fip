#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Function declarations
void login();
void mainMenu();
void showServices();
void addCustomer();
void viewCustomers();
void deleteCustomer();
void addOrder();
void viewOrders();
void updateOrderStatus();
void companyDetails();

int main()
{
    login();
    mainMenu();
    return 0;
}

// Login function
void login()
{
    string user, pass;

    while (true)
    {
        cout << "==== Eco-Clean Login ====" << endl;
        cout << "Username: ";
        cin >> user;
        cout << "Password: ";
        cin >> pass;

        if (user == "Username" && pass == "PASSWORD")
        {
            cout << "Login successful!\n";
            break;
        }
        else
        {
            cout << "Wrong username or password. Try again.\n\n";
        }
    }
}

// Main menu
void mainMenu()
{
    int choice;

    do
    {
        cout << "\n===== MAIN MENU =====" << endl;
        cout << "1. View Services" << endl;
        cout << "2. Add Customer" << endl;
        cout << "3. View Customers" << endl;
        cout << "4. Delete Customer" << endl;
        cout << "5. Add Order" << endl;
        cout << "6. View Orders" << endl;
        cout << "7. Update Order Status" << endl;
        cout << "8. Company Details" << endl;
        cout << "9. Exit" << endl;
        cout << "Enter your choice: ";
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
        case 8: companyDetails(); break;
        case 9: cout << "Exiting program...\n"; break;
        default: cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 9);
}

// Show services
void showServices()
{
    cout << "\n--- Available Services ---" << endl;
    cout << "1. Wash and Fold" << endl;
    cout << "2. Dry Cleaning" << endl;
    cout << "3. Ironing" << endl;
}

// Add customer
void addCustomer()
{
    ofstream file("customers.txt", ios::app);

    int id;
    string name, phone;

    cout << "Enter customer ID: ";
    cin >> id;
    cout << "Enter name: ";
    cin >> name;
    cout << "Enter phone: ";
    cin >> phone;

    file << id << " " << name << " " << phone << endl;
    file.close();

    cout << "Customer added successfully.\n";
}

// View customers
void viewCustomers()
{
    ifstream file("customers.txt");

    int id;
    string name, phone;

    cout << "\n--- Customer List ---" << endl;

    while (file >> id >> name >> phone)
    {
        cout << "ID: " << id << " Name: " << name << " Phone: " << phone << endl;
    }

    file.close();
}

// Delete customer
void deleteCustomer()
{
    int delID, id;
    string name, phone;

    ifstream file("customers.txt");
    ofstream temp("temp.txt");

    cout << "Enter customer ID to delete: ";
    cin >> delID;

    while (file >> id >> name >> phone)
    {
        if (id != delID)
        {
            temp << id << " " << name << " " << phone << endl;
        }
    }

    file.close();
    temp.close();

    remove("customers.txt");
    rename("temp.txt", "customers.txt");

    cout << "Customer deleted (if ID existed).\n";
}

// Add order
void addOrder()
{
    ofstream file("orders.txt", ios::app);

    int orderID, customerID;
    string service;
    string status = "Pending";

    cout << "Enter order ID: ";
    cin >> orderID;
    cout << "Enter customer ID: ";
    cin >> customerID;
    cout << "Enter service type: ";
    cin >> service;

    file << orderID << " " << customerID << " " << service << " " << status << endl;
    file.close();

    cout << "Order added successfully.\n";
}

// View orders
void viewOrders()
{
    ifstream file("orders.txt");

    int orderID, customerID;
    string service, status;

    cout << "\n--- Order List ---" << endl;

    while (file >> orderID >> customerID >> service >> status)
    {
        cout << "OrderID: " << orderID
             << " CustomerID: " << customerID
             << " Service: " << service
             << " Status: " << status << endl;
    }

    file.close();
}

// Update order status
void updateOrderStatus()
{
    int searchID, orderID, customerID;
    string service, status;

    ifstream file("orders.txt");
    ofstream temp("temp.txt");

    cout << "Enter order ID to update: ";
    cin >> searchID;

    while (file >> orderID >> customerID >> service >> status)
    {
        if (orderID == searchID)
        {
            cout << "Enter new status: ";
            cin >> status;
        }

        temp << orderID << " " << customerID << " " << service << " " << status << endl;
    }

    file.close();
    temp.close();

    remove("orders.txt");
    rename("temp.txt", "orders.txt");

    cout << "Order updated.\n";
}

// Company details
void companyDetails()
{
    cout << "\nEco-Clean Laundry Service" << endl;
    cout << "We provide quality and eco-friendly laundry services.\n";
}