Bank Management System (C) — With File Handling + Header File

📌 Overview
This version of the **Bank Management System** is built with **file handling** for permanent data storage and uses a **header file** for better code organization.  
It separates the program into multiple files:
- main.c → Handles user interface and menu navigation
- bank.h → Header file containing function prototypes, constants, and structures
- bank.c → Implementation file with actual function definitions and file handling logic

🛠 Features
- Create a new account and save it permanently in a file
- Deposit and withdraw money with updates saved in the file
- Search for accounts by account number
- Display account details
- Delete or update account details
- Modular code structure for easy maintenance

📂 File Structure
project\_folder/
│
├── main.cpp       # Main program file (menu and user interface)
├── bank.cpp       # Implementation of all banking operations
├── bank.h         # Header file with declarations
└── accounts.dat   # Data file storing account information (created at runtime)

🧠 How It Works
1. **Main Menu** is displayed from `main.cpp`
2. User selects an operation (e.g., create account, deposit money)
3. The chosen function is called from `bank.cpp` via declarations in `bank.h`
4. Data is read from or written to the **accounts.dat** file using `<fstream>`

🖥 Compilation & Execution
Make sure all three files (`main.cpp`, `bank.cpp`, `bank.h`) are in the same folder.

✅ Advantages of This Version

* Persistent Storage: Data is saved permanently using files.
* Modular Design: Logic separated into `.cpp` and `.h` files for better readability.
* Scalability: Easy to add new features without touching unrelated code.
* Maintainability: Errors are easier to locate and fix in a modular setup.

⚠ Possible Limitations

* Requires understanding of multi-file projects
* Slightly more complex than single-file versions
* File corruption risk if program crashes during a write operation

📌 Example Menu

===== BANK MANAGEMENT SYSTEM =====
1. Create New Account
2. Deposit Money
3. Withdraw Money
4. Search Account
5. Display All Accounts
6. Delete Account
7. Update Account
0. Exit
==================================
👨‍💻 Author
Sudharshan P
GitHub: [Sudharshan16052004](https://github.com/Sudharshan16052004)



