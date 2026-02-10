#include <iostream>
#include <conio.h>
#include <fstream>
using namespace std;
// ================= FUNCTION DECLARATIONS =================
void TopHeader();                                                                  // shows title of project
bool SignUp(string UserNames[], string Passwords[], int &UserCount, int MaxUsers); // Create new users account
bool SignIn(string UserNames[], string Passwords[], int UserCount);                // Login to existing account
void ChangePassword(string UserNames[], string Passwords[], int UserCount);
string RoleMenu();
string OwnerMenu();
bool OwnerLogin();   // Allow admin to login
bool ManagerLogin(); // Allow manager to login
void ClearScreen();
bool AddProduct(string ProductName[], int ProductPrice[], int ProductQuantity[], int QuantitySold[], int &ProductCount, int Size);
void DisplayProduct(string ProductName[], int ProductPrice[], int ProductQuantity[], int ProductCount, int LowStock);
bool SearchProduct(string Name[], int Price[], int Quantity[], int ProductCount);
bool DeleteProduct(string Name[], int Price[], int Quantity[], int QuantitySold[], float Revenue[], int &ProductCount);
bool UpdateProduct(string Name[], int Price[], int Quantity[], int ProductCount);
double Billing(string Name[], int Price[], int Quantity[], int QuantitySold[], float Revenue[], int ProductCount, int LowStock);
void DisplaySalesReport(string Name[], int QuantitySold[], float Revenue[], int ProductCount);
// ================= MAIN =================
int main()
{
    const int Size = 100;     // Max number of products
    const int MaxUsers = 100; // Max number of users
    const int LowStock = 5;   // Min number of product available
    int UserCount = 0;        // Number of registered users
    int ProductCount = 0;     // Number of products
    string Name[Size];
    int Price[Size];
    int Quantity[Size];           // Product stock
    int QuantitySold[Size] = {0}; // Sold quantity
    float Revenue[Size] = {0};    // Stores total revenue for each product
    string UserNames[MaxUsers];
    string Passwords[MaxUsers];
    string Role, Choice;
    while (true)
    {
        TopHeader();
        cout << endl;
        Role = RoleMenu(); // Select role
        cout << "-----------------------------" << endl;
        // ================= OWNER =================
        if (Role == "1")
        {
            if (!OwnerLogin())
            {
                ClearScreen();
                continue;
            }
            Choice = "0";
            while (true)
            {
                ClearScreen();
                cout << "============= OWNER MENU =============" << endl;
                Choice = OwnerMenu();
                cout << "--------------------------------------" << endl;
                if (Choice == "1")
                {
                    if (AddProduct(Name, Price, Quantity, QuantitySold, ProductCount, Size))
                    {
                        cout << "Product added successfully!" << endl;
                        cout << "--------------------------------------" << endl;
                    }
                    else
                    {
                        cout << "Failed to add product!" << endl;
                        cout << "--------------------------------------" << endl;
                    }
                }
                else if (Choice == "2")
                {
                    DisplayProduct(Name, Price, Quantity, ProductCount, LowStock);
                    cout<<endl;
                    cout << "--------------------------------------" << endl;
                }
                else if (Choice == "3")
                {
                    if (SearchProduct(Name, Price, Quantity, ProductCount))
                    {
                        cout << "At least one product found during search!" << endl;
                        cout << "--------------------------------------" << endl;
                    }
                    else
                    {
                        cout << "No product found!" << endl;
                        cout << "--------------------------------------" << endl;
                    }
                }
                else if (Choice == "4")
                {
                    if (UpdateProduct(Name, Price, Quantity, ProductCount))
                    {
                        cout << "Product updated successfully!" << endl;
                        cout << "--------------------------------------" << endl;
                    }
                    else
                    {
                        cout << "Product not found!" << endl;
                        cout << "--------------------------------------" << endl;
                    }
                }
                else if (Choice == "5")
                {
                    if (DeleteProduct(Name, Price, Quantity, QuantitySold, Revenue, ProductCount))
                    {
                        cout << "Product deleted successfully!" << endl;
                        cout << "--------------------------------------" << endl;
                    }
                    else
                    {
                        cout << "Product not found!" << endl;
                        cout << "--------------------------------------" << endl;
                    }
                }
                else if (Choice == "6")
                {
                    double TotalBill = Billing(Name, Price, Quantity, QuantitySold, Revenue, ProductCount, LowStock);
                    cout << "Grand Total Payable: " << TotalBill << endl;
                    cout << "--------------------------------------" << endl;
                }
                else if (Choice == "7")
                {
                    DisplaySalesReport(Name, QuantitySold, Revenue, ProductCount);
                    cout << "--------------------------------------" << endl;
                }
                else if (Choice == "8")
                {
                    cout << "Logging out from Owner account..." << endl;
                    cout << "--------------------------------------" << endl;
                    ClearScreen();
                    break;
                }
                else
                {
                    cout << "Invalid choice!" << endl;
                    cout << "--------------------------------------" << endl;
                    continue;
                }
            }
            system("cls");
        }
        // ================= MANAGER =================
        else if (Role == "2")
        {
            if (!ManagerLogin())
            {
                ClearScreen();
                TopHeader();
                continue;
            }
            Choice = "0";
            while (true)
            {
                ClearScreen();
                cout << "============ MANAGER MENU ============" << endl;
                cout << "1. Display Products" << endl;
                cout << "2. Search Product" << endl;
                cout << "3. Display Sales Report" << endl;
                cout << "4. Exit" << endl;
                cout << "Enter your choice: ";
                cin >> Choice;
                cout << "--------------------------------------" << endl;
                if (Choice == "1")
                {
                    DisplayProduct(Name, Price, Quantity, ProductCount, LowStock);
                    cout << "--------------------------------------" << endl;
                }
                else if (Choice == "2")
                {
                    if (SearchProduct(Name, Price, Quantity, ProductCount))
                    {
                        cout << "At least one product found during search!" << endl;
                        cout << "--------------------------------------" << endl;
                    }
                    else
                    {
                        cout << "No product found!" << endl;
                        cout << "--------------------------------------" << endl;
                    }
                }
                else if (Choice == "3")
                {
                    DisplaySalesReport(Name, QuantitySold, Revenue, ProductCount);
                    cout << "--------------------------------------" << endl;
                }
                else if (Choice == "4")
                {
                    cout << "Logging out from Manager account..." << endl;
                    cout << "--------------------------------------" << endl;
                    ClearScreen();
                    break;
                }
                else
                {
                    cout << "Invalid choice!" << endl;
                    cout << "--------------------------------------" << endl;
                    continue;
                }
            }
            system("cls");
        }
        // ================= USER =================
        else if (Role == "3")
        {
            while (true)
            {
                ClearScreen();
                cout << "============ USER MENU ============" << endl;
                cout << "1. Signup" << endl;
                cout << "2. Signin" << endl;
                cout << "3. Change Password" << endl;
                cout << "4. Exit" << endl;
                cout << "Enter your choice: ";
                cin >> Choice;
                if (Choice == "1")
                {
                    if (SignUp(UserNames, Passwords, UserCount, Size))
                    {
                        cout << "Signup successful!" << endl;
                        cout << "-----------------------------" << endl;
                    }
                    else
                    {
                        cout << "User limit reached!" << endl;
                    }
                }
                else if (Choice == "2")
                {
                    if (SignIn(UserNames, Passwords, UserCount))
                    {
                        cout << "Welcome to the system!" << endl;
                        cout << "-----------------------------" << endl;
                        DisplayProduct(Name, Price, Quantity, ProductCount, LowStock);
                        cout << "-----------------------------" << endl;
                    }
                }
                else if (Choice == "3")
                {
                    ChangePassword(UserNames, Passwords, UserCount);
                    cout << "-----------------------------" << endl;
                }
                else if (Choice == "4")
                {
                    cout << "Logging out from User account..." << endl;
                    cout << "-----------------------------" << endl;
                    ClearScreen();
                    break;
                }
                else
                {
                    cout << "Invalid choice!" << endl;
                    cout << "-----------------------------" << endl;
                    continue;
                }
            }
            system("cls");
        }
        // ================= Exit =================
        else if (Role=="4")
          {
               cout <<"Exiting from application..... ";
               break;
          }  
    }
}
// ================= FUNCTIONS =================
void TopHeader()
{
    cout << "***************************************" << endl;
    cout << "*     SHOWROOM MANAGEMENT SYSTEM       *" << endl;
    cout << "***************************************" << endl
         << endl;
}
string RoleMenu()
{
    string Role;
    cout << "1. Owner" << endl;
    cout << "2. Manager" << endl;
    cout << "3. User" << endl;
    cout << "4. Exit" <<endl;
    cout << "Enter your role: ";
    cin >> Role;
    return Role;
}
bool OwnerLogin()
{
    string Password;
    int attempts = 0;
    cin.ignore();
    while (attempts < 3)
    {
        cout << "Enter Owner Password: ";
        getline(cin, Password);

        if (Password == "mOONa1035")
        {
            cout << "Login successful!" << endl;
            return true;
        }
        else
        {
            attempts++;
            cout << "Wrong password! Attempts left: " << (3 - attempts) << endl;
        }
    }

    cout << "Too many failed attempts. Returning to main menu." << endl;
    cout << "-----------------------------" << endl;
    return false;
}
bool ManagerLogin()
{
    ClearScreen();
    string Password;
    int attempts = 0;
    cin.ignore();
    while (attempts < 3)
    {
        cout << "Enter Manager Password: ";
        getline(cin, Password);

        if (Password == "mAnAgEr2025")
        {
            cout << "Login successful!" << endl;
            return true;
        }
        else
        {
            attempts++;
            cout << "Wrong password! Attempts left: " << (3 - attempts) << endl;
        }
    }
    cout << "Too many failed attempts. Returning to main menu." << endl;
    cout << "-----------------------------" << endl;
    return false;
}
bool isValidPassword(string password)
{
    if (password.length() < 6)
        return false;

    bool hasAlpha = false;
    bool hasDigit = false;
    bool hasSpecial = false;

    for (int i = 0; i < password.length(); i++)
    {
        char ch = password[i];

        // Alphabet check (A–Z or a–z)
        if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z'))
            hasAlpha = true;

        // Digit check (0–9)
        else if (ch >= '0' && ch <= '9')
            hasDigit = true;

        // Anything else → special character
        else
            hasSpecial = true;
    }

    return hasAlpha && hasDigit && hasSpecial;
}
bool isUsernameTaken(string uname, string UserNames[], int UserCount)
{
    for (int i = 0; i < UserCount; i++)
    {
        if (UserNames[i] == uname)
            return true;
    }
    return false;
}
bool SignUp(string usernames[], string passwords[], int &userCount, int size)
{
    system("cls");
    cout << "============= SIGN UP =============" << endl;
    if (userCount >= size)
    {
        return false;
    }
    cin.ignore();
    cout << "Enter Username: ";
    getline(cin, usernames[userCount]);
    if (usernames[userCount].empty())
    {
        cout << "Username cannot be empty!" << endl;
        return false;
    }
    if (isUsernameTaken(usernames[userCount], usernames, userCount))
    {
        cout << "Username already exists!" << endl;
        return false;
    }
    cout << "Enter Password: ";
    getline(cin, passwords[userCount]);
    if (passwords[userCount].length() < 6)
    {
        cout << "Password must be at least 6 characters long!" << endl;
        return false;
    }
    if (!isValidPassword(passwords[userCount]))
    {
        cout << "Password must include alphabets, numbers, and special characters (min 6 characters)." << endl;
        return false;
    }
    userCount++;
    fstream file("users.txt", ios::app);
    for (int i = 0; i < userCount; i++)
    {
        file << usernames[i] << endl << passwords[i] << endl;
    }
    file.close();
    return true;
}
bool SignIn(string usernames[], string passwords[], int UserCount)
{
    system("cls");
    cout << "============= SIGN IN =============" << endl;
    if (UserCount == 0)
    {
        cout << "No users registered!" << endl;
        return false;
    }
    cin.ignore();
    while (true)
    {
        string username, password;
        cout << "Enter Username: ";
        getline(cin, username);
        cout << "Enter Password: ";
        getline(cin, password);
        bool found = false;
        for (int i = 0; i < UserCount; i++)
        {
            if (usernames[i] == username && passwords[i] == password)
            {
                found = true;
                break;
            }
        }
        if (found)
        {
            cout << "Login successful!" << endl;
            return true;
        }

        cout << "Invalid username or password!" << endl;
        string more;
        cout << "Try again? (y/n): ";
        cin >> more;
        cin.ignore();
        if (more != "y" && more != "Y")
            break;
    }
    return false;
}
void ChangePassword(string UserNames[], string Passwords[], int UserCount)
{
    ClearScreen();
    string username, oldPass, newPass;
    cout << "=========== CHANGE PASSWORD ===========" << endl;
    cin.ignore();
    cout << "Enter username: ";
    getline(cin, username);
    cout << "Enter old password: ";
    getline(cin, oldPass);

    for (int i = 0; i < UserCount; i++)
    {
        if (UserNames[i] == username && Passwords[i] == oldPass)
        {
            cout << "Enter new password: ";
            getline(cin, newPass);
            if (newPass.length() < 6)
            {
                cout << "Password must be at least 6 characters!" << endl;
                return;
            }
            if (!isValidPassword(Passwords[UserCount]))
            {
                cout << "Password must include alphabets, numbers, and special characters (min 6 characters)." << endl;
                return ;
            }

            Passwords[i] = newPass;
            cout << "Password changed successfully!" << endl;
            return;
        }
    }
    cout << "Invalid username or password!" << endl;
}
string OwnerMenu()
{
    string option;
    cout << "1. Add Product" << endl;
    cout << "2. Display Products" << endl;
    cout << "3. Search Product" << endl;
    cout << "4. Update Product" << endl;
    cout << "5. Delete Product" << endl;
    cout << "6. Billing Product" << endl;
    cout << "7. Display Sales Report" << endl;
    cout << "8. Exit" << endl;
    cout << "Enter choice: ";
    cin >> option;
    return option;
}
void ClearScreen()
{
    cout << "Press any key to continue...";
    getch();
    system("cls");
}
bool AddProduct(string ProductName[], int ProductPrice[], int ProductQuantity[], int QuantitySold[], int &ProductCount, int Size)
{
    system("cls");
    cout << "============= ADD PRODUCT =============" << endl;
    cin.ignore();
    while (true)
    {
        cout << "Enter Product Name: ";
        getline(cin, ProductName[ProductCount]);
        if (ProductName[ProductCount].empty())
        {
            cout << "Product name cannot be empty!" << endl;
            continue;
        }
        //  DUPLICATE NAME CHECK
        bool duplicate = false;
        for (int i = 0; i < ProductCount; i++)
        {
            if (ProductName[i] == ProductName[ProductCount])
            {
                duplicate = true;
                break;
            }
        }
        if (duplicate)
        {
            cout << "Product already exists!" << endl;
            continue;
        }
        cout << "Enter Price: ";
        cin >> ProductPrice[ProductCount];
        while (ProductPrice[ProductCount] <= 0)
        {
            cout << "Price must be greater than 0. Enter again: ";
            cin >> ProductPrice[ProductCount];
        }
        cout << "Enter Quantity: ";
        cin >> ProductQuantity[ProductCount];
        while (ProductQuantity[ProductCount] < 0)
        {
            cout << "Quantity cannot be negative. Enter again: ";
            cin >> ProductQuantity[ProductCount];
        }
        QuantitySold[ProductCount] = 0;
        ProductCount++;
        if (ProductCount >= Size)
        {
            cout << "Product storage full!" << endl;
            break;
        }
        string more;
        cout << "Do you want to add another product? (y/n): ";
        cin >> more;
        cin.ignore();
        if (more != "y" && more != "Y")
            break;
    }
    // Save products to file
    fstream file("products.txt", ios::app);
    for (int i = 0; i < ProductCount; i++)
    {
        file << "Product name : " << ProductName[i] << endl
             << "Product price : " << ProductPrice[i] << endl
             << "Product quantity : " << ProductQuantity[i] << endl;
    }
    file.close();
    return true;
}
void DisplayProduct(string ProductName[], int ProductPrice[], int ProductQuantity[], int ProductCount, int LowStock)
{
    system("cls");
    cout << "=========== DISPLAY PRODUCTS ==========" << endl;
    if (ProductCount == 0)
    {
        cout << "No products available!" << endl;
        return;
    }
    fstream file("products.txt", ios::in);
    string line;

    while (getline(file, line))
    {
        cout << line << endl;
    }
    cout<<endl;
    file.close();
}
bool SearchProduct(string Name[], int Price[], int Quantity[], int ProductCount)
{
    system("cls");
    cout << "=========== SEARCH PRODUCT ============" << endl;
    if (ProductCount == 0)
    {
        cout << "No products available!" << endl;
        return false;
    }
    cin.ignore();
    bool foundAny = false;
    while (true)
    {
        string pname;
        cout << "Enter product name to search: ";
        getline(cin, pname);
        int index = -1;
        for (int i = 0; i < ProductCount; i++)
        {
            if (Name[i] == pname)
            {
                index = i;
                break;
            }
        }
        if (index != -1)
        {
            cout << "Product Found!" << endl;
            cout << "Name  : " << Name[index] << endl;
            cout << "Price : " << Price[index] << endl;
            cout << "Stock : " << Quantity[index] << endl;
            foundAny = true;
        }
        else
        {
            cout << "Product not found!" << endl;
        }
        string more;
        cout << "Do you want to search another product? (y/n): ";
        cin >> more;
        cin.ignore();
        if (more != "y" && more != "Y")
            break;
    }
    return foundAny;
}
bool DeleteProduct(string Name[], int Price[], int Quantity[], int QuantitySold[], float Revenue[], int &ProductCount)
{
    system("cls");
    cout << "=========== DELETE PRODUCT ============" << endl;

    if (ProductCount == 0)
    {
        cout << "No products available!" << endl;
        return false;
    }
    cin.ignore();
    bool deletedAny = false;
    while (true)
    {
        string delName;
        cout << "Enter product name to delete: ";
        getline(cin, delName);
        int index = -1;
        for (int i = 0; i < ProductCount; i++)
        {
            if (Name[i] == delName)
            {
                index = i;
                break;
            }
        }
        if (index == -1)
        {
            cout << "Product not found!" << endl;
        }
        else
        {
            for (int i = index; i < ProductCount - 1; i++)
            {
                Name[i] = Name[i + 1];
                Price[i] = Price[i + 1];
                Quantity[i] = Quantity[i + 1];
                QuantitySold[i] = QuantitySold[i + 1];
                Revenue[i] = Revenue[i + 1];
            }
            ProductCount--;
            deletedAny = true;
            cout << "Product deleted successfully!" << endl;
        }
        string more;
        cout << "Do you want to delete another product? (y/n): ";
        cin >> more;
        cin.ignore();
        if (more != "y" && more != "Y")
            break;
    }
    fstream file("products.txt", ios::out);
    for (int i = 0; i < ProductCount; i++)
    {
        file << "Name of product is : " << Name[i] << endl
             << "Price of product is :" << Price[i] << endl
             << "Quantity of available product is :" << Quantity[i] << endl;
    }
    file.close();
    return deletedAny;
}
bool UpdateProduct(string Name[], int Price[], int Quantity[], int ProductCount)
{
    system("cls");
    cin.ignore();
    bool updatedAny = false;
    cout << "=========== UPDATE PRODUCT ============" << endl;
    while (true)
    {
        string pname;
        cout << "Enter product name to update: ";
        getline(cin, pname);
        int index = -1;
        for (int i = 0; i < ProductCount; i++)
        {
            if (Name[i] == pname)
            {
                index = i;
                break;
            }
        }
        if (index == -1)
        {
            cout << "Product not found!" << endl;
        }
        else
        {
            cout << "Enter new price: ";
            cin >> Price[index];
            cout << "Enter new quantity: ";
            cin >> Quantity[index];
            cout << "Product updated successfully!" << endl;
            updatedAny = true;
        }
        // Ask if user wants to update another product
        string more;
        cout << "Do you want to update another product? (y/n): ";
        cin >> more;
        cin.ignore();
        if (more != "y" && more != "Y")
            break;
    }
    fstream file("products.txt", ios::out);
    for (int i = 0; i < ProductCount; i++)
    {
        file << "Name of product is : " << Name[i] << endl
             << "Price of product is :" << Price[i] << endl
             << "Quantity of available product is :" << Quantity[i] << endl;
    }
    file.close();
    return updatedAny;
}
float ApplyDiscount(float totalAmount)
{
    float discountRate;
    cout << "Enter discount percentage (0-50): ";
    cin >> discountRate;
    if (discountRate < 0 || discountRate > 50)
    {
        cout << "Invalid discount! No discount applied. " << endl;
        discountRate = 0;
    }
    float discountAmount = (totalAmount * discountRate) / 100;
    return totalAmount - discountAmount;
}
double Billing(string Name[], int Price[], int Quantity[], int QuantitySold[], float Revenue[], int ProductCount, int LowStock)
{
    system("cls");
    double grandTotal = 0;
    cout << "=============== BILLING ===============" << endl;
    cin.ignore();
    while (true)
    {
        string pname;
        cout << "Enter product name to buy: ";
        getline(cin, pname);
        int index = -1;
        for (int i = 0; i < ProductCount; i++)
        {
            if (Name[i] == pname)
            {
                index = i;
                break;
            }
        }
        if (index == -1)
        {
            cout << " Product not found!" << endl;
        }
        else if (Quantity[index] == 0)
        {
            cout << "Product out of stock! Cannot purchase." << endl;
        }
        else
        {
            int buyQuantity;
            cout << "Enter quantity of product you wanna buy: ";
            cin >> buyQuantity;
            if (buyQuantity <= 0)
            {
                cout << " Invalid quantity entered!" << endl;
            }
            else if (buyQuantity > Quantity[index])
            {
                // Block purchase if requested quantity exceeds stock
                cout << " Insufficient stock! Only " << Quantity[index] << " available." << endl;
            }
            else
            {
                double total = Price[index] * buyQuantity;
                cout << "Total before discount: " << total << endl;
                total = ApplyDiscount(total);
                cout << "Total after discount: " << total << endl;
                // Updating information after purchase
                Quantity[index] -= buyQuantity;
                QuantitySold[index] += buyQuantity;
                grandTotal += total;
                // Update revenue for this product
                Revenue[index] += total;
                // Low-stock warning
                if (Quantity[index] < LowStock)
                {
                    cout << " Warning: Stock for " << Name[index] << " is low (" << Quantity[index] << " left)" << endl;
                }
            }
        }
        // Ask if user wants to buy another product
        string more;
        cout << "Do you want to buy another product? (y/n): ";
        cin >> more;
        cin.ignore();
        if (more != "y" && more != "Y")
            break;
    }
    return grandTotal;
}
void DisplaySalesReport(string Name[], int QuantitySold[], float Revenue[], int ProductCount)
{
    system("cls");
    float totalRevenue = 0;
    bool anySales = false;
    cout << "=========== SALES REPORT ==============" << endl;
    for (int i = 0; i < ProductCount; i++)
    {
        if (QuantitySold[i] > 0)
        {
            anySales = true;
            cout << "Product Name  : " << Name[i] << endl;
            cout << "Quantity Sold : " << QuantitySold[i] << endl;
            cout << "Revenue       : " << Revenue[i] << endl;
            cout << "-----------------------------" << endl;
            totalRevenue += Revenue[i];
        }
    }
    if (anySales)
        cout << "Grand Total Revenue: " << totalRevenue << endl;
    else
        cout << "No sales yet!" << endl;
}
