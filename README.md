# 🔐 Customer Secure System

A simple **C++ console-based Customer Management System** that provides secure customer registration, login, profile management, and administrator control using file storage.

---

## 📌 Features

### 👤 Customer Features
- Register a new customer
- Automatic Customer ID generation
- Duplicate email validation
- Secure customer login
- Maximum 3 login attempts
- View customer profile
- Update phone number
- Update email address
- Update address
- Change password
- Logout

### 👨‍💼 Admin Features
- Admin login
- View all customers
- Search customer by:
  - Customer ID
  - Email
  - Name
- Update customer details
- Delete customer records
- Confirmation before deleting records

---

## 🔒 Security Features

- Password hashing
- Random salt generation
- Salted password storage
- Duplicate email protection
- Phone number masking
- Three-attempt login limit
- Role-based access (Admin & Customer)

> **Note:** This project uses a simple hash function for educational purposes. Production systems should use stronger hashing algorithms such as **bcrypt**, **Argon2**, or **PBKDF2**.

---

## 💾 Data Storage

Customer information is stored in a text file named:

```
customers.txt
```

Each record contains:

```
CustomerID | Name | Email | Phone | Address | Salt | PasswordHash
```

---

## 🖥️ Technologies Used

- C++
- Object-Oriented Programming (Struct & Functions)
- File Handling
- STL Vector
- String Processing
- Password Hashing
- Console Application

---

## 📂 Project Structure

```
Customer Secure System/
│
├── main.cpp
├── customers.txt
└── README.md
```

---

## 🚀 How to Run

### Clone the repository

```bash
git clone https://github.com/your-username/customer-secure-system.git
```

### Open the project

Compile using any C++ compiler such as:

- Visual Studio
- CodeBlocks
- Dev-C++
- g++
- VS Code

### Compile

```bash
g++ main.cpp -o CustomerSecureSystem
```

### Run

```bash
./CustomerSecureSystem
```

---

## 🔑 Default Admin Credentials

| Username | Password |
|----------|----------|
| admin | admin123 |

---

## 📋 Main Menu

```
1. Admin Login
2. Customer Register
3. Customer Login
4. Exit
```

---

## 📷 Screenshots

You can add screenshots here.

Example:

```
screenshots/
    main-menu.png
    customer-login.png
    admin-dashboard.png
```

---

## 🔮 Future Improvements

- MySQL / SQLite Database
- GUI Version
- Better Password Encryption (bcrypt/Argon2)
- Email Verification
- Forgot Password
- Activity Logs
- User Roles & Permissions
- Search Filters
- Export Reports
- Audit Trail

---

## 👨‍💻 Author

**Fahad Abdullah Al**

MSc in Network Administration Engineering

Kyoto College of Graduate Studies for Informatics (KCGI)

---

## 📜 License

This project is created for educational purposes.
