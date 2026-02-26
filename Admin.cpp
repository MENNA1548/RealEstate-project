#include "Admin.h"
#include "AddEditDelete.h"
#include <iostream>
#include <fstream>

using namespace std;

string Admin::adminUsername = "admin";
string Admin::adminPassword = "admin123";

bool Admin::login(const string& username, const string& password) {
    return (username == adminUsername && password == adminPassword);
}

void Admin::adminDashboard(map<int, property>& pendingProperties, map<int, property>& approvedProperties) {
    int choice;
    do {
        cout << "\n--- ADMIN DASHBOARD ---\n";
        cout << "1. Manage Pending Properties\n";
        cout << "2. Manage Approved Properties\n";
        cout << "3. Save & Logout\n";
        cout << "Choose an option: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1: managePendingProperties(pendingProperties, approvedProperties); break;
        case 2: manageApprovedProperties(approvedProperties); break;
        case 3: cout << "Logging out...\n"; break;
        default: cout << "Invalid option.\n";
        }
    } while (choice != 3);
}

void Admin::managePendingProperties(map<int, property>& pendingProperties, map<int, property>& approvedProperties) {
    int choice;
    do {
        cout << "\n--- PENDING PROPERTIES ---\n";
        property::displayAll(pendingProperties);

        cout << "\n1. Approve Property\n";
        cout << "2. Reject Property\n";
        cout << "3. Back to Dashboard\n";
        cout << "Choose an option: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1 || choice == 2) {
            int id;
            cout << "Enter Property ID: ";
            cin >> id;
            cin.ignore();

            if (pendingProperties.count(id)) {
                if (choice == 1) {
                    // Approve property - move to approved
                    approvedProperties[id] = pendingProperties[id];
                    pendingProperties.erase(id);
                    cout << "Property approved and moved to listings.\n";
                }
                else {
                    // Reject property - delete
                    pendingProperties.erase(id);
                    cout << "Property rejected and removed.\n";
                }
            }
            else {
                cout << "Property ID not found.\n";
            }
        }
        else if (choice != 3) {
            cout << "Invalid option.\n";
        }
    } while (choice != 3);
}

void Admin::manageApprovedProperties(map<int, property>& approvedProperties) {
    int choice;
    do {
        cout << "\n--- APPROVED PROPERTIES ---\n";
        property::displayAll(approvedProperties);

        cout << "\n1. Edit Property\n";
        cout << "2. Delete Property\n";
        cout << "3. Back to Dashboard\n";
        cout << "Choose an option: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            AddEditDelete::editProperty(approvedProperties);
        }
        else if (choice == 2) {
            AddEditDelete::deleteProperty(approvedProperties);
        }
        else if (choice != 3) {
            cout << "Invalid option.\n";
        }
    } while (choice != 3);
}