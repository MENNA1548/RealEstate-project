#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
#include <limits>

using namespace std;

// User structure to store user information
struct User {
    string id;
    string username;
    string password;
    string email;
    bool isAdmin;
    vector<string> favoriteProperties;

    void displayProfile() const {
        cout << "\n=== User Profile ===\n";
        cout << "User ID: " << id << "\n";
        cout << "Username: " << username << "\n";
        cout << "Email: " << email << "\n";
        cout << "Account Type: " << (isAdmin ? "Administrator" : "Regular User") << "\n";
    }
};

const string USER_DATABASE = "users.dat";
const string ADMIN_SUFFIX = "@admin.com";
vector<User> userDatabase;

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void loadUserData() {
    ifstream inputFile(USER_DATABASE);
    if (inputFile.is_open()) {
        User tempUser;
        while (inputFile >> tempUser.id >> tempUser.username >> tempUser.password
            >> tempUser.email >> tempUser.isAdmin) {
            userDatabase.push_back(tempUser);
        }
        inputFile.close();
    }
}

void saveUserData() {
    ofstream outputFile(USER_DATABASE);
    if (outputFile.is_open()) {
        for (const auto& user : userDatabase) {
            outputFile << user.id << " " << user.username << " " << user.password
                << " " << user.email << " " << user.isAdmin << "\n";
        }
        outputFile.close();
    }
}

string generateUserId() {
    if (userDatabase.empty()) return "U1001";
    int lastId = stoi(userDatabase.back().id.substr(1));
    return "U" + to_string(lastId + 1);
}

bool isEmailRegistered(const string& email) {
    string lowerEmail = email;
    transform(lowerEmail.begin(), lowerEmail.end(), lowerEmail.begin(), ::tolower);

    for (const auto& user : userDatabase) {
        string userEmail = user.email;
        transform(userEmail.begin(), userEmail.end(), userEmail.begin(), ::tolower);

        if (userEmail == lowerEmail) {
            return true;
        }
    }
    return false;
}

bool isValidPassword(const string& password) {
    if (password.length() < 6) return false;
    bool hasDigit = false, hasAlpha = false;

    for (char c : password) {
        if (isdigit(c)) hasDigit = true;
        if (isalpha(c)) hasAlpha = true;
    }

    return hasDigit && hasAlpha;
}

bool isValidEmail(const string& email) {
    // Check for @ symbol
    size_t at_pos = email.find('@');
    if (at_pos == string::npos || at_pos == 0 || at_pos == email.length() - 1) {
        return false;
    }

    // Check for . after @
    size_t dot_pos = email.find('.', at_pos);
    if (dot_pos == string::npos || dot_pos == at_pos + 1 || dot_pos == email.length() - 1) {
        return false;
    }

    // Check for invalid characters
    for (char c : email) {
        if (!isalnum(c) && c != '.' && c != '@' && c != '_' && c != '-') {
            return false;
        }
    }

    return true;
}

void registerNewUser() {
    User newUser;
    newUser.id = generateUserId();

    cout << "\n=== Create New Account ===\n";

    // Get username
    while (true) {
        cout << "Enter username (3-20 characters): ";
        getline(cin, newUser.username);

        if (newUser.username.length() >= 3 && newUser.username.length() <= 20) {
            break;
        }
        cout << "Username must be between 3 and 20 characters.\n";
    }

    // Get email with strict validation
    while (true) {
        cout << "Enter email address (e.g., example@gmail.com): ";
        getline(cin, newUser.email);

        if (newUser.email.empty()) {
            cout << "Email cannot be empty.\n";
            continue;
        }

        if (!isValidEmail(newUser.email)) {
            cout << "Invalid email format. Please use format: username@domain.com\n";
            continue;
        }

        if (isEmailRegistered(newUser.email)) {
            cout << "This email is already registered.\n";
        }
        else {
            break;
        }
    }

    // Get password
    while (true) {
        cout << "Enter password (min 6 chars, at least 1 letter and 1 number): ";
        getline(cin, newUser.password);

        if (isValidPassword(newUser.password)) {
            break;
        }
        cout << "Password must be at least 6 characters with at least 1 letter and 1 number.\n";
    }

    // Determine if admin
    string lowerEmail = newUser.email;
    transform(lowerEmail.begin(), lowerEmail.end(), lowerEmail.begin(), ::tolower);
    newUser.isAdmin = (lowerEmail.length() >= ADMIN_SUFFIX.length() &&
        lowerEmail.substr(lowerEmail.length() - ADMIN_SUFFIX.length()) == ADMIN_SUFFIX);

    userDatabase.push_back(newUser);
    saveUserData();

    cout << "\nRegistration successful!\n";
    newUser.displayProfile();
}

User* authenticateUser() {
    string email, password;
    int attempts = 3;

    cout << "\n=== Login ===\n";

    while (attempts > 0) {
        cout << "Email: ";
        getline(cin, email);
        cout << "Password: ";
        getline(cin, password);

        transform(email.begin(), email.end(), email.begin(), ::tolower);

        for (auto& user : userDatabase) {
            string userEmail = user.email;
            transform(userEmail.begin(), userEmail.end(), userEmail.begin(), ::tolower);

            if (userEmail == email && user.password == password) {
                cout << "\nWelcome back, " << user.username << "!\n";
                return &user;
            }
        }

        attempts--;
        if (attempts > 0) {
            cout << "\nInvalid credentials. " << attempts << " attempts remaining.\n\n";
        }
    }

    cout << "\nToo many failed attempts. Please try again later.\n";
    return nullptr;
}

void userDashboard(User* user) {
    while (true) {
        cout << "\n=== User Dashboard ===\n";
        cout << "1. View Profile\n";
        cout << "2. Edit Profile\n";
        cout << "3. Logout\n";
        cout << "Enter your choice: ";

        int choice;
        cin >> choice;
        clearInputBuffer();

        switch (choice) {
        case 1:
            user->displayProfile();
            break;

        case 2: {
            cout << "\n=== Edit Profile ===\n";

            cout << "Current username: " << user->username << "\n";
            cout << "New username (leave blank to keep current): ";
            string newUsername;
            getline(cin, newUsername);
            if (!newUsername.empty()) {
                user->username = newUsername;
            }

            while (true) {
                cout << "Current email: " << user->email << "\n";
                cout << "New email (leave blank to keep current): ";
                string newEmail;
                getline(cin, newEmail);

                if (newEmail.empty()) {
                    break;
                }

                if (!isValidEmail(newEmail)) {
                    cout << "Invalid email format. Please use format: username@domain.com\n";
                    continue;
                }

                if (!isEmailRegistered(newEmail)) {
                    user->email = newEmail;
                    string lowerEmail = newEmail;
                    transform(lowerEmail.begin(), lowerEmail.end(), lowerEmail.begin(), ::tolower);
                    user->isAdmin = (lowerEmail.length() >= ADMIN_SUFFIX.length() &&
                        lowerEmail.substr(lowerEmail.length() - ADMIN_SUFFIX.length()) == ADMIN_SUFFIX);
                    break;
                }

                cout << "This email is already registered. Please try another.\n";
            }

            cout << "Change password? (y/n): ";
            char changePass;
            cin >> changePass;
            clearInputBuffer();

            if (tolower(changePass) == 'y') {
                while (true) {
                    cout << "New password (min 6 chars, at least 1 letter and 1 number): ";
                    string newPassword;
                    getline(cin, newPassword);

                    if (isValidPassword(newPassword)) {
                        user->password = newPassword;
                        break;
                    }
                    cout << "Password must be at least 6 characters with at least 1 letter and 1 number.\n";
                }
            }

            saveUserData();
            cout << "Profile updated successfully!\n";
            break;
        }

        case 3:
            cout << "Logging out...\n";
            return;

        default:
            cout << "Invalid choice. Please try again.\n";
        }
    }
}

void adminDashboard(User* admin) {
    while (true) {
        cout << "\n=== Admin Dashboard ===\n";
        cout << "1. View Profile\n";
        cout << "2. View All Users\n";
        cout << "3. Logout\n";
        cout << "Enter your choice: ";

        int choice;
        cin >> choice;
        clearInputBuffer();

        switch (choice) {
        case 1:
            admin->displayProfile();
            break;

        case 2:
            cout << "\n=== Registered Users ===\n";
            for (const auto& user : userDatabase) {
                cout << "ID: " << user.id << " | Username: " << user.username
                    << " | Email: " << user.email << " | Type: "
                    << (user.isAdmin ? "Admin" : "User") << "\n";
            }
            break;

        case 3:
            cout << "Logging out...\n";
            return;

        default:
            cout << "Invalid choice. Please try again.\n";
        }
    }
}

void showMainMenu() {
    while (true) {
        cout << "\n=== Real Estate Portal ===\n";
        cout << "1. Login\n";
        cout << "2. Register\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";

        int choice;
        cin >> choice;
        clearInputBuffer();

        switch (choice) {
        case 1: {
            User* loggedInUser = authenticateUser();
            if (loggedInUser) {
                if (loggedInUser->isAdmin) {
                    adminDashboard(loggedInUser);
                }
                else {
                    userDashboard(loggedInUser);
                }
            }
            break;
        }

        case 2:
            registerNewUser();
            break;

        case 3:
            cout << "Thank you for using the Real Estate Portal. Goodbye!\n";
            return;

        default:
            cout << "Invalid choice. Please try again.\n";
        }
    }
}

int main() {
    loadUserData();
    showMainMenu();
    return 0;
}