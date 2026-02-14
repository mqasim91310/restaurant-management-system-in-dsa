#include <iostream>
#include <conio.h>
#include <windows.h>
#include <vector>
#include <algorithm>
#include <fstream>
#include <iomanip>
using namespace std;

struct User
{
    string firstName;
    string lastName;
    string username;
    string phone;
    string cnic;
    string gender;
    string password;
    string role;         // customer, admin, employee
    string assignedRole; // for employees (Waiter/Chef/Cashier/Manager)
    float salary = 0.0;
    int rating = 0;
    string feedback;
    int age = 0;             // For age-based discounts
    string shift;            // Morning/Evening/Night
    vector<string> tasks;    // Task list
    vector<bool> taskStatus; // Task completion status
};

struct TableReservation
{
    string purpose;  // Family/Business/Friends/Alone
    string mealType; // Breakfast/Lunch/TeaTime/Dinner/Birthday
    int totalSeats;
    vector<string> menuItems; // Pre-selected items
    string decoration;        // For Birthday
    string specialRequests;
    string reservationDate; // DD-MM-YYYY
    string timeSlot;        // e.g., 12:00 PM
};

struct MenuItem
{
    string name;
    float price;
    string category; // Appetizer/MainCourse/Dessert/Beverage
};

struct Order
{
    int orderNumber;
    string customerUsername;         // Link to customer
    vector<pair<string, int>> items; // Item name, quantity
    float totalCost;
    string paymentMethod; // Cash/Card
    int feedbackRating;   // 1-5 stars
    string feedbackComments;
    string employeeFeedback; // Feedback for assigned employee
    string adminResponse;    // Admin response to feedback
    string orderDate;        // DD-MM-YYYY
    string status;           // Pending/Prepared/Served/Paid
};

vector<User> users;
vector<TableReservation> reservations;
vector<MenuItem> menu;
vector<Order> orders;
User currentUser;
int nextOrderNumber = 1000; // Starting order number

// Utility Functions
void clearScreen()
{
    system("cls");
}
void setColor(int color) { system(("color " + to_string(color)).c_str()); }
void pressEnterToContinue()
{
    cout << "\nPress ENTER to continue...";
    while (_getch() != 13)
    {
    }
}

// Screens
void welcomeScreen()
{
    clearScreen();
    setColor(30);
    cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\n\n\t\tWELCOME TO RESTAURANT MANAGEMENT SYSTEM\n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    pressEnterToContinue();
}

void showCreators()
{
    clearScreen();
    cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    cout << "\t\t      RESTURANT MANAGEMENT SYSTEM          \n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\n\n\t\tSYSTEM DEVELOPED BY:                   \n";
    cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\t\tM. Qasim (SAP ID: 59857)                   \n";
    cout << "\t\tAndleeb Shehzadi  (SAP ID: 54997)          \n";
    cout << "\t\tDepartment of Computer Science             \n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    pressEnterToContinue();
}

bool isUsernameExists(const string &username)
{
    for (const auto &user : users)
        if (user.username == username)
            return true;
    return false;
}

// Generic SignUp
void genericSignUp(string role)
{
    clearScreen();
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\t\t     HOTAL MANAGEMENT SYSTEM               \n";
    cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    User newUser;
    newUser.role = role;
    cout << "\n\t\t" << role << " SIGN UP                   \n";
    cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    cout << "\tFirst Name:                                    ";
    cin >> newUser.firstName;
    cout << "\tLast Name:                                     ";
    cin >> newUser.lastName;
    while (true)
    {
        cout << "\tUsername:                                      ";
        cin >> newUser.username;
        if (isUsernameExists(newUser.username))
            cout << "\tUsername already exists. Try another.        \n";
        else
            break;
    }
    cout << "\tPhone:                                         ";
    cin >> newUser.phone;
    cout << "\tCNIC:                                          ";
    cin >> newUser.cnic;
    cout << "\tGender:                                        ";
    cin >> newUser.gender;
    if (role == "customer")
    {
        cout << "\tAge:                                           ";
        cin >> newUser.age;
    }
    string confirmPassword;
    while (true)
    {
        cout << "\tPassword:                                  ";
        cin >> newUser.password;
        cout << "\tConfirm Password:                          ";
        cin >> confirmPassword;
        if (newUser.password != confirmPassword)
            cout << "\tPasswords do not match. Try again.    \n";
        else
            break;
    }
    if (role == "employee")
    {
        cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\tAssigned Role (Waiter/Chef/Cashier/Manager):   ";
        cin >> newUser.assignedRole;
        cout << "\tInitial Salary:                                ";
        cin >> newUser.salary;
        cout << "\tShift (Morning/Evening/Night):                 ";
        cin >> newUser.shift;
    }
    users.push_back(newUser);
    cout << "\n\tRegistration successful!                       \n";
    pressEnterToContinue();
}

bool genericSignIn(string role)
{
    clearScreen();
    string username, password;
    cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    cout << "\t\t    RESTURANT MANAGEMENT SYSTEM            \n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\n\t\t" << role << " SIGN IN\n";
    cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    cout << "\tUsername: ";
    cin >> username;
    cout << "\tPassword: ";
    cin >> password;
    for (auto &user : users)
    {
        if (user.username == username && user.password == password && user.role == role)
        {
            currentUser = user;
            return true;
        }
    }
    cout << "\n\tInvalid credentials!\n";
    pressEnterToContinue();
    return false;
}

void reserveTable()
{
    clearScreen();
    TableReservation newReservation;

    cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\n\t\tRESERVE A TABLE                          \n";
    cout << "\t\t---------------\n";
    cout << "\tPurpose (Family/Business/Friends/Alone): ";
    cin >> newReservation.purpose;

    cout << "\tMeal Type (Breakfast/Lunch/TeaTime/Dinner/Birthday): ";
    cin >> newReservation.mealType;

    if (newReservation.mealType == "Birthday")
    {
        cout << "\tDecoration Preferences: ";
        cin.ignore();
        getline(cin, newReservation.decoration);
    }

    cout << "\tTotal Members: ";
    cin >> newReservation.totalSeats;

    cout << "\tReservation Date (DD-MM-YYYY): ";
    cin >> newReservation.reservationDate;

    cout << "\tTime Slot (e.g., 12:00 PM): ";
    cin.ignore();
    getline(cin, newReservation.timeSlot);

    cout << "\tSpecial Requests: ";
    getline(cin, newReservation.specialRequests);

    reservations.push_back(newReservation);
    cout << "\n\tTable reserved successfully!\n";
    pressEnterToContinue();
}

void placeOrder()
{
    clearScreen();
    Order newOrder;
    cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    newOrder.orderNumber = nextOrderNumber++;
    newOrder.customerUsername = currentUser.username;
    newOrder.orderDate = "17-06-2025"; // Hardcoded; replace with dynamic date
    newOrder.status = "Pending";

    cout << "\n\t\tPLACE AN ORDER\n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";

    // Display menu
    cout << "\tMenu:\n";
    for (const auto &item : menu)
    {
        cout << "\t- " << item.name << " (" << item.category << "): Rs." << item.price << "\n";
    }

    // Select items
    cout << "\tAdd Items (enter 'done' when finished):\n";
    string itemName;
    int quantity;
    while (true)
    {
        cout << "\tItem Name:                           ";
        cin >> itemName;
        if (itemName == "done")
            break;
        cout << "\tQuantity:                            ";
        cin >> quantity;

        // Validate item
        bool found = false;
        for (const auto &item : menu)
        {
            if (item.name == itemName)
            {
                newOrder.items.push_back({itemName, quantity});
                newOrder.totalCost += item.price * quantity;
                found = true;
                break;
            }
        }
        if (!found)
        {
            cout << "\tItem not found. Try again.          \n";
        }
    }

    // Apply age-based discount
    float discount = 0;
    if (currentUser.age > 60)
    {
        discount = newOrder.totalCost * 0.1; // 10% discount
        newOrder.totalCost -= discount;
    }

    // Apply 5% tax
    float tax = newOrder.totalCost * 0.05;
    newOrder.totalCost += tax;

    cout << "\tPayment Method (Cash/Card):                ";
    cin >> newOrder.paymentMethod;
    cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\n\tOrder Summary:\n";
    cout << "\tOrder Number: " << newOrder.orderNumber << "\n";
    cout << "\tBase Cost: Rs." << (newOrder.totalCost - tax + discount) << "\n";
    cout << "\tDiscount (if applicable): Rs." << discount << "\n";
    cout << "\tTax (5%): Rs." << tax << "\n";
    cout << "\tTotal: Rs." << newOrder.totalCost << "\n";

    // Feedback
    cout << "\tPlease provide feedback (1-5 stars): ";
    cin >> newOrder.feedbackRating;
    cout << "\tComments: ";
    cin.ignore();
    getline(cin, newOrder.feedbackComments);
    cout << "\tProvide feedback for assigned employee (if any): ";
    getline(cin, newOrder.employeeFeedback);

    orders.push_back(newOrder);
    cout << "\n\tOrder placed successfully!\n";
    pressEnterToContinue();
}

void viewCustomerOrders()
{
    clearScreen();

    cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\n\t\tYOUR ORDERS                              \n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";

    bool found = false;
    for (const auto &order : orders)
    {
        if (order.customerUsername == currentUser.username)
        {
            cout << "\tOrder #" << order.orderNumber << " (" << order.orderDate << ")\n";
            cout << "\tItems:\n";
            for (const auto &item : order.items)
            {
                cout << "\t- " << item.first << " x" << item.second << "\n";
            }
            cout << "\tTotal: Rs." << order.totalCost << "\n";
            cout << "\tStatus: " << order.status << "\n\n";
            found = true;
        }
    }

    if (!found)
    {
        cout << "\tNo orders found.                             \n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    }

    pressEnterToContinue();
}

void customerPortal()
{
    while (true)
    {
        clearScreen();
        cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\n\t\tCUSTOMER PORTAL                          \n";
        cout << "\t\t--------------\n";
        cout << "\tWelcome, " << currentUser.firstName << "!\n";
        cout << "\t1. Reserve a Table\n";
        cout << "\t2. Place an Order\n";
        cout << "\t3. View My Orders\n";
        cout << "\t4. Logout\n\tChoice: ";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        int choice;
        cin >> choice;
        switch (choice)
        {
        case 1:
            reserveTable();
            break;
        case 2:
            placeOrder();
            break;
        case 3:
            viewCustomerOrders();
            break;
        case 4:
            return;
        default:
            cout << "\n\tInvalid choice!               \n";
            pressEnterToContinue();
        }
    }
}

void manageMenu()
{
    while (true)
    {
        clearScreen();
        cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\n\t\tMENU MANAGEMENT                          \n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        cout << "\t1. View Menu                                 \n";
        cout << "\t2. Add Menu Item                             \n";
        cout << "\t3. Edit Menu Item                            \n";
        cout << "\t4. Remove Menu Item                          \n";
        cout << "\t5. Back\n\tChoice:                             ";
        int choice;
        cin >> choice;

        if (choice == 1)
        {
            clearScreen();

            cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
            cout << "\t\t                                           \n";
            cout << "\t\t                                           \n";
            cout << "\t\t                                           \n";
            cout << "\n\t\tCURRENT MENU                             \n";
            cout << "\t\t                                           \n";
            cout << "\t\t                                           \n";
            cout << "\t\t                                           \n";
            cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
            for (const auto &item : menu)
            {
                cout << "\tName: " << item.name << "\n";
                cout << "\tPrice: Rs." << item.price << "\n";
                cout << "\tCategory: " << item.category << "\n\n";
            }
            pressEnterToContinue();
        }
        else if (choice == 2)
        {
            clearScreen();
            MenuItem newItem;

            cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
            cout << "\t\t                                           \n";
            cout << "\t\t                                           \n";
            cout << "\t\t                                           \n";
            cout << "\n\t\tADD MENU ITEM                            \n";
            cout << "\t\t                                           \n";
            cout << "\t\t                                           \n";
            cout << "\t\t                                           \n";
            cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
            cout << "\tName: ";
            cin >> newItem.name;
            cout << "\tPrice: ";
            cin >> newItem.price;
            cout << "\tCategory (Appetizer/MainCourse/Dessert/Beverage): ";
            cin >> newItem.category;
            menu.push_back(newItem);
            cout << "\n\tMenu item added successfully!\n";
            pressEnterToContinue();
        }
        else if (choice == 3)
        {
            clearScreen();
            string itemName;

            cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
            cout << "\t\t                                           \n";
            cout << "\t\t                                           \n";
            cout << "\t\t                                           \n";
            cout << "\n\tEnter item name to edit:                     ";
            cin >> itemName;

            for (auto &item : menu)
            {
                if (item.name == itemName)
                {
                    cout << "\tNew Name: ";
                    cin >> item.name;
                    cout << "\tNew Price: ";
                    cin >> item.price;
                    cout << "\tNew Category: ";
                    cin >> item.category;
                    cout << "\n\tMenu item updated successfully!\n";
                    pressEnterToContinue();
                    break;
                }
            }
        }
        else if (choice == 4)
        {
            clearScreen();
            string itemName;
            cout << "\n\tEnter item name to remove: ";
            cin >> itemName;

            for (auto it = menu.begin(); it != menu.end(); ++it)
            {
                if (it->name == itemName)
                {
                    menu.erase(it);
                    cout << "\n\tMenu item removed successfully!\n";
                    pressEnterToContinue();
                    break;
                }
            }
        }
        else if (choice == 5)
        {
            return;
        }
    }
}

void manageEmployees()
{
    while (true)
    {
        clearScreen();
        cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\n\t\tEMPLOYEE MANAGEMENT                      \n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        cout << "\t1. View All Employees                        \n";
        cout << "\t2. Add New Employee                          \n";
        cout << "\t3. Edit Employee                             \n";
        cout << "\t4. Remove Employee                           \n";
        cout << "\t5. Back\n\tChoice: ";
        int choice;
        cin >> choice;

        if (choice == 1)
        {
            clearScreen();
            for (const auto &u : users)
            {
                if (u.role == "employee")
                {
                    cout << "\nName: " << u.firstName << " " << u.lastName;
                    cout << "\nRole: " << u.assignedRole;
                    cout << "\nSalary: Rs." << u.salary;
                    cout << "\nShift: " << u.shift;
                    cout << "\nRating: " << u.rating << "/5";
                    cout << "\nFeedback: " << u.feedback << "\n";
                }
            }
            pressEnterToContinue();
        }
        else if (choice == 2)
        {
            genericSignUp("employee");
        }
        else if (choice == 3)
        {
            clearScreen();
            string username;
            cout << "\n\tEnter employee username to edit: ";
            cin >> username;

            for (auto &u : users)
            {
                if (u.role == "employee" && u.username == username)
                {
                    cout << "\tNew First Name: ";
                    cin >> u.firstName;
                    cout << "\tNew Last Name: ";
                    cin >> u.lastName;
                    cout << "\tNew Role: ";
                    cin >> u.assignedRole;
                    cout << "\tNew Salary: ";
                    cin >> u.salary;
                    cout << "\tNew Shift: ";
                    cin >> u.shift;
                    cout << "\tNew Rating (1-5): ";
                    cin >> u.rating;
                    cout << "\tFeedback: ";
                    cin.ignore();
                    getline(cin, u.feedback);
                    cout << "\n\tEmployee updated successfully!\n";
                    cout << "\t\t                                           \n";
                    cout << "\t\t                                           \n";
                    cout << "\t\t                                           \n";
                    cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
                    pressEnterToContinue();
                    break;
                }
            }
        }
        else if (choice == 4)
        {
            clearScreen();
            string username;
            cout << "\n\tEnter employee username to remove: ";
            cin >> username;

            for (auto it = users.begin(); it != users.end(); ++it)
            {
                if (it->role == "employee" && it->username == username)
                {
                    users.erase(it);
                    cout << "\n\tEmployee removed successfully!\n";
                    pressEnterToContinue();
                    break;
                }
            }
        }
        else if (choice == 5)
        {
            return;
        }
    }
}

void manageCustomers()
{
    while (true)
    {
        clearScreen();
        cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\n\t\tCUSTOMER MANAGEMENT                      \n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        cout << "\t1. View All Customers                        \n";
        cout << "\t2. Search Customer                           \n";
        cout << "\t3. Edit Customer                             \n";
        cout << "\t4. Remove Customer                           \n";
        cout << "\t5. Back\n\tChoice:                             ";
        int choice;
        cin >> choice;

        if (choice == 1)
        {
            clearScreen();
            for (const auto &u : users)
            {
                if (u.role == "customer")
                {
                    cout << "\nName: " << u.firstName << " " << u.lastName;
                    cout << "\nCNIC: " << u.cnic;
                    cout << "\nPhone: " << u.phone;
                    cout << "\nAge: " << u.age << "\n";
                }
            }
            pressEnterToContinue();
        }
        else if (choice == 2)
        {
            clearScreen();
            string searchTerm;
            cout << "\n\tEnter CNIC or username to search: ";
            cin >> searchTerm;

            bool found = false;
            for (const auto &u : users)
            {
                if (u.role == "customer" && (u.cnic == searchTerm || u.username == searchTerm))
                {
                    cout << "\nName: " << u.firstName << " " << u.lastName;
                    cout << "\nCNIC: " << u.cnic;
                    cout << "\nPhone: " << u.phone;
                    cout << "\nAge: " << u.age << "\n";
                    found = true;
                    break;
                }
            }

            if (!found)
            {
                cout << "\n\tCustomer not found.\n";
            }
            pressEnterToContinue();
        }
        else if (choice == 3)
        {
            clearScreen();
            string username;
            cout << "\n\tEnter customer username to edit: ";
            cin >> username;

            bool found = false;
            for (auto &u : users)
            {
                if (u.role == "customer" && u.username == username)
                {
                    cout << "\tNew First Name: ";
                    cin >> u.firstName;
                    cout << "\tNew Last Name: ";
                    cin >> u.lastName;
                    cout << "\tNew Phone: ";
                    cin >> u.phone;
                    cout << "\tNew CNIC: ";
                    cin >> u.cnic;
                    cout << "\tNew Age: ";
                    cin >> u.age;
                    cout << "\n\tCustomer updated successfully!\n";
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                cout << "\n\tCustomer not found.\n";
            }
            pressEnterToContinue();
        }
        else if (choice == 4)
        {
            clearScreen();
            string username;
            cout << "\n\tEnter customer username to remove: ";
            cin >> username;

            for (auto it = users.begin(); it != users.end(); ++it)
            {
                if (it->role == "customer" && it->username == username)
                {
                    users.erase(it);
                    cout << "\n\tCustomer removed successfully!\n";
                    pressEnterToContinue();
                    break;
                }
            }
        }
        else if (choice == 5)
        {
            return;
        }
    }
}

void generateReports()
{
    clearScreen();
    cout << "\n\t\tREPORTS\n";
    cout << "\t\t-------\n";

    float totalRevenue = 0, dailyRevenue = 0;
    int totalOrders = 0, dailyOrders = 0, totalReservations = 0, dailyReservations = 0;
    string today = "17-06-2025"; // Replace with dynamic date

    for (const auto &order : orders)
    {
        totalRevenue += order.totalCost;
        totalOrders++;
        if (order.orderDate == today)
        {
            dailyRevenue += order.totalCost;
            dailyOrders++;
        }
    }

    for (const auto &reservation : reservations)
    {
        totalReservations++;
        if (reservation.reservationDate == today)
        {
            dailyReservations++;
        }
    }
    cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\t\t                                           \n";
    cout << "\tTotal Orders: " << totalOrders << "\n";
    cout << "\tOrders Today: " << dailyOrders << "\n";
    cout << "\tTotal Table Reservations: " << totalReservations << "\n";
    cout << "\tReservations Today: " << dailyReservations << "\n";
    cout << "\tTotal Revenue: Rs." << totalRevenue << "\n";
    cout << "\tDaily Revenue: Rs." << dailyRevenue << "\n";

    pressEnterToContinue();
}

void adminPortal()
{
    if (!genericSignIn("admin"))
        return;
    while (true)
    {
        clearScreen();
        cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\n\t\tADMIN DASHBOARD                          \n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        cout << "\t1. Customer Management                       \n";
        cout << "\t2. Employee Management                       \n";
        cout << "\t3. Menu Management                           \n";
        cout << "\t4. View Feedback                             \n";
        cout << "\t5. Generate Reports                          \n";
        cout << "\t6. Logout\n\tChoice:                           ";
        int choice;
        cin >> choice;
        switch (choice)
        {
        case 1:
            manageCustomers();
            break;
        case 2:
            manageEmployees();
            break;
        case 3:
            manageMenu();
            break;
        case 4:
        {
            clearScreen();
            cout << "\n\t\tFEEDBACK\n";
            cout << "\t\t                                           \n";
            cout << "\t\t                                           \n";
            cout << "\t\t                                           \n";
            cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
            for (auto &order : orders)
            {
                if (!order.feedbackComments.empty())
                {
                    cout << "\nOrder #" << order.orderNumber << ": " << order.feedbackRating << "/5";
                    cout << "\nCustomer Feedback: " << order.feedbackComments;
                    cout << "\nEmployee Feedback: " << (order.employeeFeedback.empty() ? "None" : order.employeeFeedback);
                    cout << "\nCurrent Response: " << (order.adminResponse.empty() ? "None" : order.adminResponse);
                    cout << "\nEnter new response (or 'skip' to skip): ";
                    string response;
                    getline(cin, response);
                    if (response != "skip")
                    {
                        order.adminResponse = response;
                        cout << "\nResponse updated!\n";
                    }
                }
            }
            pressEnterToContinue();
            break;
        }
        case 5:
            generateReports();
            break;
        case 6:
            return;
        default:
            cout << "\n\tInvalid choice!\n";
            pressEnterToContinue();
        }
    }
}

void employeePortal()
{
    if (!genericSignIn("employee"))
        return;
    while (true)
    {
        clearScreen();
        cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\n\t\tEMPLOYEE DASHBOARD                       \n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        cout << "\tWelcome " << currentUser.firstName << "!     \n";
        cout << "\tAssigned Role: " << currentUser.assignedRole << "\n";
        cout << "\tSalary: Rs." << currentUser.salary << "\n";
        cout << "\tRating: " << currentUser.rating << "/5       \n";
        cout << "\tFeedback: " << currentUser.feedback << "   \n\n";

        // Initialize tasks if empty
        if (currentUser.tasks.empty())
        {
            if (currentUser.assignedRole == "Waiter")
            {
                currentUser.tasks = {"Serve Order #1000", "Serve Order #1001", "Clear Table 5"};
            }
            else if (currentUser.assignedRole == "Chef")
            {
                currentUser.tasks = {"Prepare Order #1000", "Prepare Order #1001"};
            }
            else if (currentUser.assignedRole == "Cashier")
            {
                currentUser.tasks = {"Process Payment #1000", "Issue Receipt #1001"};
            }
            else if (currentUser.assignedRole == "Manager")
            {
                currentUser.tasks = {"Oversee Operations", "Handle Complaints"};
            }
            currentUser.taskStatus.resize(currentUser.tasks.size(), false);
        }

        // Display tasks
        cout << "\tToday's Tasks:\n";
        for (size_t i = 0; i < currentUser.tasks.size(); i++)
        {
            cout << "\t" << i + 1 << ". " << currentUser.tasks[i]
                 << " [" << (currentUser.taskStatus[i] ? "Completed" : "Pending") << "]\n";
        }

        // Display assigned orders
        cout << "\n\tAssigned Orders:\n";
        for (auto &order : orders)
        {
            if (order.status == "Pending" && currentUser.assignedRole == "Chef")
            {
                cout << "\tOrder #" << order.orderNumber << " - Prepare\n";
            }
            else if (order.status == "Prepared" && currentUser.assignedRole == "Waiter")
            {
                cout << "\tOrder #" << order.orderNumber << " - Serve\n";
            }
            else if (order.status == "Served" && currentUser.assignedRole == "Cashier")
            {
                cout << "\tOrder #" << order.orderNumber << " - Process Payment\n";
            }
        }

        cout << "\n\t1. Mark Task as Complete\n";
        cout << "\t2. Update Order Status\n";
        cout << "\t3. Logout\n\tChoice: ";
        int choice;
        cin >> choice;

        if (choice == 1)
        {
            cout << "\n\tEnter task number to mark complete: ";
            int taskNum;
            cin >> taskNum;
            if (taskNum > 0 && taskNum <= (int)currentUser.tasks.size())
            {
                currentUser.taskStatus[taskNum - 1] = true;
                cout << "\n\tTask '" << currentUser.tasks[taskNum - 1] << "' marked as complete!\n";
            }
            else
            {
                cout << "\n\tInvalid task number!\n";
            }
            pressEnterToContinue();
        }
        else if (choice == 2)
        {
            cout << "\n\tEnter order number: ";
            int orderNum;
            cin >> orderNum;
            for (auto &order : orders)
            {
                if (order.orderNumber == orderNum)
                {
                    if (currentUser.assignedRole == "Chef" && order.status == "Pending")
                    {
                        order.status = "Prepared";
                        cout << "\n\tOrder #" << orderNum << " marked as Prepared!\n";
                    }
                    else if (currentUser.assignedRole == "Waiter" && order.status == "Prepared")
                    {
                        order.status = "Served";
                        cout << "\n\tOrder #" << orderNum << " marked as Served!\n";
                    }
                    else if (currentUser.assignedRole == "Cashier" && order.status == "Served")
                    {
                        order.status = "Paid";
                        cout << "\n\tOrder #" << orderNum << " marked as Paid!\n";
                    }
                    else
                    {
                        cout << "\n\tInvalid action for your role or order status!\n";
                    }
                    break;
                }
            }
            pressEnterToContinue();
        }
        else if (choice == 3)
        {
            return;
        }
    }
}

void mainMenu()
{
    // Initialize sample menu
    if (menu.empty())
    {
        menu = {
            {"SpringRoll", 150, "Appetizer"},
            {"Biryani", 500, "MainCourse"},
            {"Cake", 200, "Dessert"},
            {"Coffee", 100, "Beverage"}};
    }

    while (true)
    {
        clearScreen();
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        cout << "\n\t\tMAIN MENU                                \n";
        cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        cout << "\t1. Customer Portal                           \n";
        cout << "\t2. Admin Portal                              \n";
        cout << "\t3. Employee Portal                           \n";
        cout << "\t4. Exit\n\tChoice:                             ";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t                                           \n";
        cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";

        int choice;
        cin >> choice;
        switch (choice)
        {
        case 1:
        {
            int opt;
            do
            {
                clearScreen();
                cout << "\t\t                                           \n";
                cout << "\t\t                                           \n";
                cout << "\t\t                                           \n";
                cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
                cout << "\n\t1. Sign Up\n\t2. Sign In\n\t3. Back\n\tChoice: ";
                cin >> opt;
                if (opt == 1)
                    genericSignUp("customer");
                else if (opt == 2 && genericSignIn("customer"))
                    customerPortal();
            } while (opt != 3);
            break;
        }
        case 2:
        {
            int opt;
            do
            {
                clearScreen();
                cout << "\t\t                                           \n";
                cout << "\t\t                                           \n";
                cout << "\t\t                                           \n";
                cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
                cout << "\n\t1. Sign Up\n\t2. Sign In\n\t3. Back\n\tChoice: ";
                cin >> opt;
                if (opt == 1)
                    genericSignUp("admin");
                else if (opt == 2)
                    adminPortal();
            } while (opt != 3);
            break;
        }
        case 3:
        {
            int opt;
            do
            {
                clearScreen();
                cout << "\t\t                                           \n";
                cout << "\t\t                                           \n";
                cout << "\t\t                                           \n";
                cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
                cout << "\n\t1. Sign Up\n\t2. Sign In\n\t3. Back\n\tChoice: ";
                cin >> opt;
                if (opt == 1)
                    genericSignUp("employee");
                else if (opt == 2)
                    employeePortal();
            } while (opt != 3);
            break;
        }
        case 4:
            return;
            cout << "\t\t                                           \n";
            cout << "\t\t                                           \n";
            cout << "\t\t                                           \n";
            cout << "\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        default:
            cout << "\n\tInvalid choice!                           \n";
            pressEnterToContinue();
        }
    }
}

int main()
{
    welcomeScreen();
    showCreators();
    mainMenu();
    return 0;
}