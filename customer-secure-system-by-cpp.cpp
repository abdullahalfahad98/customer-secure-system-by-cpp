/*
    Customer Secure System
    Admin:
    Username: admin
    Password: admin123

    Added feature:
    - Admin can update customer details: name, email, phone, and address.
*/

/*
    Customer Secure System
    Admin:
    Username: admin
    Password: admin123

    Added features:
    1. Customer can change password
    2. Customer login has 3 attempt limit
    3. Admin can search customer by ID, email, or name
    4. Customer can update phone, email, and address
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>
#include <ctime>
#include <random>
#include <algorithm>
#include <limits>

using namespace std;

struct Customer {
    int id;
    string name;
    string email;
    string phone;
    string address;
    string salt;
    string passwordHash;
};

vector<Customer> customers;
const string FILE_NAME = "customers.txt";

// ---------- Utility Functions ----------

string trim(const string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");
    size_t end = text.find_last_not_of(" \t\r\n");

    if (start == string::npos) {
        return "";
    }

    return text.substr(start, end - start + 1);
}

string toLowerText(string text) {
    transform(text.begin(), text.end(), text.begin(), ::tolower);
    return text;
}

vector<string> split(const string& line, char delimiter) {
    vector<string> parts;
    string item;
    stringstream ss(line);

    while (getline(ss, item, delimiter)) {
        parts.push_back(item);
    }

    return parts;
}

string getLineInput(const string& message) {
    string input;
    cout << message;
    getline(cin, input);
    return trim(input);
}

int getIntInput(const string& message) {
    int number;

    while (true) {
        cout << message;
        cin >> number;

        if (!cin.fail()) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return number;
        }

        cout << "Invalid input. Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Simple FNV-1a hash for class demonstration
string hashText(const string& text) {
    unsigned long long hash = 14695981039346656037ULL;

    for (char c : text) {
        hash ^= static_cast<unsigned char>(c);
        hash *= 1099511628211ULL;
    }

    stringstream ss;
    ss << hex << hash;
    return ss.str();
}

string generateSalt() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(100000, 999999);

    return to_string(time(nullptr)) + to_string(dist(gen));
}

string makePasswordHash(const string& password, const string& salt) {
    return hashText(salt + password);
}

string maskPhone(const string& phone) {
    if (phone.length() <= 4) {
        return phone;
    }

    string masked(phone.length() - 4, '*');
    return masked + phone.substr(phone.length() - 4);
}

int getNextCustomerId() {
    int maxId = 1000;

    for (const Customer& c : customers) {
        if (c.id > maxId) {
            maxId = c.id;
        }
    }

    return maxId + 1;
}

int findCustomerIndexByEmail(const string& email) {
    string targetEmail = toLowerText(email);

    for (int i = 0; i < static_cast<int>(customers.size()); i++) {
        if (toLowerText(customers[i].email) == targetEmail) {
            return i;
        }
    }

    return -1;
}

int findCustomerIndexById(int id) {
    for (int i = 0; i < static_cast<int>(customers.size()); i++) {
        if (customers[i].id == id) {
            return i;
        }
    }

    return -1;
}

// ---------- File Handling ----------

void loadCustomers() {
    customers.clear();

    ifstream file(FILE_NAME);

    if (!file) {
        return;
    }

    string line;

    while (getline(file, line)) {
        vector<string> parts = split(line, '|');

        if (parts.size() == 7) {
            Customer c;
            c.id = stoi(parts[0]);
            c.name = parts[1];
            c.email = parts[2];
            c.phone = parts[3];
            c.address = parts[4];
            c.salt = parts[5];
            c.passwordHash = parts[6];

            customers.push_back(c);
        }

        else if (parts.size() == 6) {
            Customer c;
            c.id = stoi(parts[0]);
            c.name = parts[1];
            c.email = parts[2];
            c.phone = parts[3];
            c.address = "Not added";
            c.salt = parts[4];
            c.passwordHash = parts[5];

            customers.push_back(c);
        }
    }

    file.close();
}

void saveCustomers() {
    ofstream file(FILE_NAME);

    for (const Customer& c : customers) {
        file << c.id << "|"
             << c.name << "|"
             << c.email << "|"
             << c.phone << "|"
             << c.address << "|"
             << c.salt << "|"
             << c.passwordHash << "\n";
    }

    file.close();
}

// ---------- Customer Functions ----------

void registerCustomer() {
    Customer c;
    string password;

    cout << "\n========== Customer Registration ==========\n";

    c.id = getNextCustomerId();

    c.name = getLineInput("Enter full name: ");
    c.email = getLineInput("Enter email: ");

    if (findCustomerIndexByEmail(c.email) != -1) {
        cout << "\nThis email is already registered.\n";
        return;
    }

    c.phone = getLineInput("Enter phone number: ");
    c.address = getLineInput("Enter address: ");
    password = getLineInput("Create password: ");

    if (c.name.empty() || c.email.empty() || c.phone.empty() || c.address.empty() || password.empty()) {
        cout << "\nAll fields are required.\n";
        return;
    }

    c.salt = generateSalt();
    c.passwordHash = makePasswordHash(password, c.salt);

    customers.push_back(c);
    saveCustomers();

    cout << "\nRegistration successful!";
    cout << "\nYour Customer ID is: " << c.id << "\n";
}

void viewCustomerProfile(const Customer& c) {
    cout << "\n========== Customer Profile ==========\n";
    cout << "Customer ID : " << c.id << "\n";
    cout << "Name        : " << c.name << "\n";
    cout << "Email       : " << c.email << "\n";
    cout << "Phone       : " << maskPhone(c.phone) << "\n";
    cout << "Address     : " << c.address << "\n";
}

void updateCustomerPhone(int customerIndex) {
    string newPhone = getLineInput("\nEnter new phone number: ");

    if (newPhone.empty()) {
        cout << "\nPhone number cannot be empty.\n";
        return;
    }

    customers[customerIndex].phone = newPhone;
    saveCustomers();

    cout << "\nPhone number updated successfully.\n";
}

void updateCustomerEmail(int customerIndex) {
    string newEmail = getLineInput("\nEnter new email: ");

    if (newEmail.empty()) {
        cout << "\nEmail cannot be empty.\n";
        return;
    }

    int existingIndex = findCustomerIndexByEmail(newEmail);

    if (existingIndex != -1 && existingIndex != customerIndex) {
        cout << "\nThis email is already used by another customer.\n";
        return;
    }

    customers[customerIndex].email = newEmail;
    saveCustomers();

    cout << "\nEmail updated successfully.\n";
}

void updateCustomerAddress(int customerIndex) {
    string newAddress = getLineInput("\nEnter new address: ");

    if (newAddress.empty()) {
        cout << "\nAddress cannot be empty.\n";
        return;
    }

    customers[customerIndex].address = newAddress;
    saveCustomers();

    cout << "\nAddress updated successfully.\n";
}

void changeCustomerPassword(int customerIndex) {
    string oldPassword = getLineInput("\nEnter current password: ");
    string oldHash = makePasswordHash(oldPassword, customers[customerIndex].salt);

    if (oldHash != customers[customerIndex].passwordHash) {
        cout << "\nCurrent password is wrong.\n";
        return;
    }

    string newPassword = getLineInput("Enter new password: ");
    string confirmPassword = getLineInput("Confirm new password: ");

    if (newPassword.empty()) {
        cout << "\nNew password cannot be empty.\n";
        return;
    }

    if (newPassword != confirmPassword) {
        cout << "\nPassword confirmation does not match.\n";
        return;
    }

    customers[customerIndex].salt = generateSalt();
    customers[customerIndex].passwordHash = makePasswordHash(newPassword, customers[customerIndex].salt);
    saveCustomers();

    cout << "\nPassword changed successfully.\n";
}

void customerDashboard(int customerIndex) {
    int choice;

    do {
        cout << "\n========== Customer Dashboard ==========\n";
        cout << "1. View My Profile\n";
        cout << "2. Update Phone Number\n";
        cout << "3. Update Email\n";
        cout << "4. Update Address\n";
        cout << "5. Change Password\n";
        cout << "6. Logout\n";
        choice = getIntInput("Enter your choice: ");

        switch (choice) {
            case 1:
                viewCustomerProfile(customers[customerIndex]);
                break;

            case 2:
                updateCustomerPhone(customerIndex);
                break;

            case 3:
                updateCustomerEmail(customerIndex);
                break;

            case 4:
                updateCustomerAddress(customerIndex);
                break;

            case 5:
                changeCustomerPassword(customerIndex);
                break;

            case 6:
                cout << "\nLogged out successfully.\n";
                break;

            default:
                cout << "\nInvalid choice. Try again.\n";
        }

    } while (choice != 6);
}

void customerLogin() {
    string email, password;

    cout << "\n========== Customer Login ==========\n";

    email = getLineInput("Enter email: ");

    int index = findCustomerIndexByEmail(email);

    if (index == -1) {
        cout << "\nCustomer not found.\n";
        return;
    }

    const int maxAttempts = 3;

    for (int attempt = 1; attempt <= maxAttempts; attempt++) {
        password = getLineInput("Enter password: ");
        string enteredHash = makePasswordHash(password, customers[index].salt);

        if (enteredHash == customers[index].passwordHash) {
            cout << "\nLogin successful. Welcome, " << customers[index].name << "!\n";
            customerDashboard(index);
            return;
        }

        cout << "\nWrong password. Attempt " << attempt << "/" << maxAttempts << "\n";
    }

    cout << "\nToo many wrong attempts. Login cancelled for security.\n";
}

// ---------- Admin Functions ----------

bool adminLogin() {
    string username, password;

    cout << "\n========== Admin Login ==========\n";

    username = getLineInput("Username: ");
    password = getLineInput("Password: ");

    const string adminUser = "admin";
    const string adminPassHash = hashText("admin123");

    if (username == adminUser && hashText(password) == adminPassHash) {
        cout << "\nAdmin login successful.\n";
        return true;
    }

    cout << "\nInvalid admin username or password.\n";
    return false;
}

void viewAllCustomers() {
    cout << "\n========== All Customers ==========\n";
    cout << "Total Customers: " << customers.size() << "\n\n";

    if (customers.empty()) {
        cout << "No customer records found.\n";
        return;
    }

    cout << left << setw(10) << "ID"
         << setw(25) << "Name"
         << setw(30) << "Email"
         << setw(18) << "Phone"
         << setw(25) << "Address" << "\n";

    cout << string(108, '-') << "\n";

    for (const Customer& c : customers) {
        cout << left << setw(10) << c.id
             << setw(25) << c.name
             << setw(30) << c.email
             << setw(18) << maskPhone(c.phone)
             << setw(25) << c.address << "\n";
    }
}

void viewCustomerFullProfileForAdmin(const Customer& c) {
    cout << "\n========== Customer Details ==========\n";
    cout << "Customer ID : " << c.id << "\n";
    cout << "Name        : " << c.name << "\n";
    cout << "Email       : " << c.email << "\n";
    cout << "Phone       : " << c.phone << "\n";
    cout << "Address     : " << c.address << "\n";
}

void searchCustomerById() {
    int id = getIntInput("\nEnter Customer ID to search: ");

    int index = findCustomerIndexById(id);

    if (index == -1) {
        cout << "\nCustomer not found.\n";
        return;
    }

    viewCustomerFullProfileForAdmin(customers[index]);
}

void searchCustomerByEmail() {
    string email = getLineInput("\nEnter Customer email to search: ");

    int index = findCustomerIndexByEmail(email);

    if (index == -1) {
        cout << "\nCustomer not found.\n";
        return;
    }

    viewCustomerFullProfileForAdmin(customers[index]);
}

void searchCustomerByName() {
    string name = getLineInput("\nEnter Customer name to search: ");
    string searchName = toLowerText(name);
    bool found = false;

    cout << "\n========== Search Result ==========\n";

    for (const Customer& c : customers) {
        string customerName = toLowerText(c.name);

        if (customerName.find(searchName) != string::npos) {
            viewCustomerFullProfileForAdmin(c);
            found = true;
        }
    }

    if (!found) {
        cout << "\nNo customer found with this name.\n";
    }
}

void updateCustomerByAdmin() {
    int id = getIntInput("\nEnter Customer ID to update: ");

    int index = findCustomerIndexById(id);

    if (index == -1) {
        cout << "\nCustomer not found.\n";
        return;
    }

    Customer& c = customers[index];

    cout << "\n========== Update Customer Details ==========\n";
    cout << "Leave input empty to keep old value.\n";

    string newName = getLineInput("New name: ");
    string newEmail = getLineInput("New email: ");
    string newPhone = getLineInput("New phone: ");
    string newAddress = getLineInput("New address: ");

    int existingIndex = findCustomerIndexByEmail(newEmail);

    if (!newEmail.empty() && existingIndex != -1 && existingIndex != index) {
        cout << "\nThis email is already used by another customer.\n";
        return;
    }

    if (!newName.empty()) {
        c.name = newName;
    }

    if (!newEmail.empty()) {
        c.email = newEmail;
    }

    if (!newPhone.empty()) {
        c.phone = newPhone;
    }

    if (!newAddress.empty()) {
        c.address = newAddress;
    }

    saveCustomers();

    cout << "\nCustomer details updated successfully.\n";
}

void deleteCustomer() {
    int id = getIntInput("\nEnter Customer ID to delete: ");

    int index = findCustomerIndexById(id);

    if (index == -1) {
        cout << "\nCustomer not found.\n";
        return;
    }

    viewCustomerFullProfileForAdmin(customers[index]);

    char confirm;
    cout << "\nAre you sure you want to delete this customer? (y/n): ";
    cin >> confirm;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (confirm == 'y' || confirm == 'Y') {
        customers.erase(customers.begin() + index);
        saveCustomers();
        cout << "\nCustomer deleted successfully.\n";
    } else {
        cout << "\nDelete cancelled.\n";
    }
}

void adminDashboard() {
    int choice;

    do {
        cout << "\n========== Admin Dashboard ==========\n";
        cout << "1. View All Customers\n";
        cout << "2. Search Customer by ID\n";
        cout << "3. Search Customer by Email\n";
        cout << "4. Search Customer by Name\n";
        cout << "5. Update Customer Details\n";
        cout << "6. Delete Customer\n";
        cout << "7. Logout\n";
        choice = getIntInput("Enter your choice: ");

        switch (choice) {
            case 1:
                viewAllCustomers();
                break;

            case 2:
                searchCustomerById();
                break;

            case 3:
                searchCustomerByEmail();
                break;

            case 4:
                searchCustomerByName();
                break;

            case 5:
                updateCustomerByAdmin();
                break;

            case 6:
                deleteCustomer();
                break;

            case 7:
                cout << "\nAdmin logged out.\n";
                break;

            default:
                cout << "\nInvalid choice. Try again.\n";
        }

    } while (choice != 7);
}

// ---------- Main Function ----------

int main() {
    loadCustomers();

    int choice;

    do {
        cout << "\n=====================================\n";
        cout << "       CUSTOMER SECURE SYSTEM\n";
        cout << "=====================================\n";
        cout << "1. Admin Login\n";
        cout << "2. Customer Register\n";
        cout << "3. Customer Login\n";
        cout << "4. Exit\n";
        choice = getIntInput("Enter your choice: ");

        switch (choice) {
            case 1:
                if (adminLogin()) {
                    adminDashboard();
                }
                break;

            case 2:
                registerCustomer();
                break;

            case 3:
                customerLogin();
                break;

            case 4:
                cout << "\nThank you for using Customer Secure System.\n";
                break;

            default:
                cout << "\nInvalid choice. Please try again.\n";
        }

    } while (choice != 4);

    return 0;
}
