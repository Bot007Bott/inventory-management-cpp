#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <sstream>
#include <iomanip>
using namespace std;

void mainMenu()
{
    cout << "\n====== Main Menu ======" << endl;
    cout << "1. Login as Admin" << endl;
    cout << "2. Login as Customer" << endl;
    cout << "3. Exit" << endl;
}
void adminMenu()
{
    cout << "\n====== Admin Menu ======" << endl;
    cout << "1. Manage Categories" << endl;
    cout << "2. Manage Products" << endl;
    cout << "3. Manage Users" << endl;
    cout << "4. Logout" << endl;
}
void customerMenu()
{
    cout << "\n====== Customer Menu ======" << endl;
    cout << "1. Browse All Products" << endl;
    cout << "2. Browse by Category" << endl;
    cout << "3. Add to Cart" << endl;
    cout << "4. View Cart" << endl;
    cout << "5. Update Cart Quantity" << endl;
    cout << "6. Remove from Cart" << endl;
    cout << "7. Checkout" << endl;
    cout << "8. Logout" << endl;
}

class Category
{
private:
    int categoryID;
    string categoryName;
    string description;

public:
    // Constructor
    Category() {}
    Category(int id, string name, string des)
    {
        this->categoryID = id;
        this->categoryName = name;
        this->description = des;
    }
    // setter
    void setCategoryName(string name) { this->categoryName = name; }
    void setDescription(string des) { this->description = des; }
    // getter
    int getCategoryID() { return categoryID; }
    string getCategoryName() { return categoryName; }
    string getDescription() { return description; }
    // display
    void displayCategory()
    {
        cout << "|" << setw(9) << " " << setfill('0') << setw(3) << categoryID << setfill(' ') << setw(9)
             << "|" << setw(13) << categoryName << setw(10)
             << "|" << setw(21) << description << setw(10) << "|" << endl;
        cout << string(76, '-') << endl;
    }
};

class Product
{
private:
    int productID;
    string productName;
    double productPrice;
    int quantity;
    int categoryID;

public:
    // constructor
    Product() {}
    Product(int id, string name, double price, int q, int cId)
    {
        this->productID = id;
        this->productName = name;
        this->productPrice = price;
        this->quantity = q;
        this->categoryID = cId;
    }
    // getter
    int getProductID() { return productID; }
    string getProductName() { return productName; }
    double getProductPrice() { return productPrice; }
    int getQuantity() { return quantity; }
    int getCategoryID() { return categoryID; }
    // setter
    void setProductName(string name) { this->productName = name; }
    void setProductPrice(double price) { this->productPrice = price; }
    void setQuantity(int q) { this->quantity = q; }
    void setCategoryID(int id) { this->categoryID = id; }
    // display
    void displayProduct()
    {
        cout << "|" << setw(10) << " " << setfill('0') << setw(3) << productID << setfill(' ') << setw(7)
             << "|" << setw(15) << productName << setw(8)
             << "|$" << setw(9) << productPrice << setw(8)
             << "|" << setw(11) << quantity << setw(7)
             << "|" << setw(8) << " " << setfill('0') << setw(3) << categoryID << setfill(' ') << setw(6)
             << "|" << endl;
        cout << string(97, '-') << endl;
    }
    void updateStock(int amount)
    {
        this->quantity += amount;
        if (this->quantity < 0)
        {
            this->quantity = 0;
        } // prevent negative
    }
    bool isAvailable()
    {
        return quantity > 0;
    }
};

class User
{
private:
    string username;
    string password;
    bool isAdmin;

public:
    // constructor
    User() {}
    User(string name, string pw, bool admin)
    {
        this->username = name;
        this->password = pw;
        this->isAdmin = admin;
    }
    // getter
    string getUsername() { return username; }
    bool isAdminUser() { return isAdmin; }
    string getPassword() { return password; }
    // verify password
    bool verifyPassword(string pass)
    {
        return password == pass;
    }
    // display
    void displayUser()
    {
        string role;
        if (isAdmin)
        {
            role = "Admin";
        }
        else
        {
            role = "Customer";
        }
        cout << "|" << setw(16) << username << setw(12)
             << "|" << setw(15) << role << setw(9)
             << "|" << endl;
        cout << string(53, '-') << endl;
    }
};

class CartItem
{
private:
    Product product;
    int quantity;

public:
    // constructor
    CartItem() {}
    CartItem(Product p, int qty)
    {
        this->product = p;
        this->quantity = qty;
    }
    // getter
    Product getProduct() { return product; }
    int getQuantity() { return quantity; }
    // setter
    void setQuantity(int qty) { this->quantity = qty; }
    // calculate total
    double getSubtotal()
    {
        return product.getProductPrice() * quantity;
    }
    // display
    void displayCartItem()
    {
        cout << "|" << setw(11) << " " << setfill('0') << setw(3) << product.getProductID() << setfill(' ') << setw(8)
             << "|" << setw(16) << product.getProductName() << setw(12)
             << "|" << setw(15) << quantity << setw(10)
             << "|$" << setw(10) << getSubtotal() << setw(8) << "|" << endl;
        cout << string(94, '-') << endl;
    }
};

class Cart
{
private:
    vector<CartItem> items;

public:
    vector<CartItem> getItems()
    {
        return items;
    }
    bool checkSameProduct(int id)
    {
        for (int i = 0; i < items.size(); i++)
        {
            if (id == items[i].getProduct().getProductID())
            {
                return true;
            }
        }
        return false;
    }
    void addItem(Product p, int qty)
    {
        items.push_back(CartItem(p, qty));
    }
    void removeItem(int productID)
    {
        if (items.empty())
        {
            cout << "--> Your Cart is Empty...!" << endl;
            return;
        }
        bool found = false;
        string itemName;
        for (int i = 0; i < items.size(); i++)
        {
            if (productID == items[i].getProduct().getProductID())
            {
                itemName = items[i].getProduct().getProductName();
                items.erase(items.begin() + i);
                found = true;
                break;
            }
        }
        if (found)
        {
            cout << "--> " << itemName << " remove from cart successfully!" << endl;
        }
        else
        {
            cout << "--> Item Not Found!" << endl;
        }
    }
    void updateQuantity(int productID, int newQty)
    {
        if (items.empty())
        {
            cout << "-->  Your Cart is Empty...!" << endl;
            return;
        }
        bool found = false;
        string itemName;
        for (int i = 0; i < items.size(); i++)
        {
            if (productID == items[i].getProduct().getProductID())
            {
                items[i].setQuantity(newQty);
                itemName = items[i].getProduct().getProductName();
                found = true;
                break;
            }
        }
        if (found)
        {
            cout << "--> (" << itemName << ") update new Quantity successfully!" << endl;
        }
        else
        {
            cout << "--> Item Not Found!" << endl;
        }
    }
    double getTotal()
    {
        double total = 0;
        for (int i = 0; i < items.size(); i++)
        {
            total += items[i].getSubtotal();
        }
        return total;
    }
    void clearCart() { items.clear(); };
    bool isEmpty()
    {
        return items.size() == 0;
    }
    // display
    void displayCart()
    {
        if (items.empty())
        {
            cout << "--> Your Cart is Empty...!" << endl;
            return;
        }
        cout << string(41, '=') << " Your Cart " << string(42, '=') << "\n";
        cout << "|" << setw(16) << "Product ID" << setw(6)
             << "|" << setw(16) << "Product" << setw(12)
             << "|" << setw(15) << "Quantity" << setw(9)
             << "|" << setw(10) << "Price" << setw(9) << "|" << endl;
        cout << string(94, '-') << endl;
        for (int i = 0; i < items.size(); i++)
        {
            items[i].displayCartItem();
        }
        cout << "\n--> Total: $" << getTotal() << endl;
    }
};

class Inventory
{
private:
    vector<Category> categories;
    vector<Product> products;
    vector<User> users;
    fstream file;
    int categoryID;
    int productID;

public:
    Inventory()
    {
        categoryID = 1;
        productID = 1;
    }
    // Category Management
    void addCategory(string categoryName, string description)
    {
        Category newCategory(categoryID, categoryName, description);
        categories.push_back(newCategory);
        categoryID++;
    }
    void deleteCategory(int id)
    {
        string deletedCatName;
        bool found = false;
        for (int i = 0; i < categories.size(); i++)
        {
            if (id == categories[i].getCategoryID())
            {
                found = true;
                deletedCatName = categories[i].getCategoryName();
                categories.erase(categories.begin() + i);
                break;
            }
        }
        if (found)
        {
            cout << "--> Category (" << deletedCatName << ") deleted successfully!" << endl;
        }
        else
        {
            cout << "--> Category with this id (" << id << ") not Found!" << endl;
        }
    }
    void displayAllCategories()
    {
        if (categories.empty())
        {
            cout << "--> No Categories to display." << endl;
            return;
        }
        cout << string(30, '=') << " All Categories " << string(30, '=') << "\n";
        cout << "|" << setw(16) << "Category ID" << setw(5)
             << "|" << setw(18) << "Category Name" << setw(5)
             << "|" << setw(21) << "Description" << setw(10) << "|" << endl;
        cout << string(76, '-') << endl;
        for (int i = 0; i < categories.size(); i++)
        {
            categories[i].displayCategory();
        }
    }
    int findCategoryByID(int id)
    {
        if (categories.empty())
        {
            cout << "--> No Categories to find." << endl;
            return -1;
        }
        int index = -1;
        for (int i = 0; i < categories.size(); i++)
        {
            if (id == categories[i].getCategoryID())
            {
                index = i;
                break;
            }
        }
        return index;
    }
    bool checkDuplicateIdCategories(int id)
    {
        for (int i = 0; i < categories.size(); i++)
        {
            if (id == categories[i].getCategoryID())
            {
                return true;
                break;
            }
        }
        return false;
    }
    // Product Management
    void addProduct(string name, double price, int qty, int categoryID)
    {
        Product newProduct(productID, name, price, qty, categoryID);
        products.push_back(newProduct);
        productID++;
    }
    bool checkIfProductExist(int id)
    {
        for (int i = 0; i < products.size(); i++)
        {
            if (id == products[i].getProductID())
            {
                return true;
            }
        }
        return false;
    }
    void updateProduct(int id, string newName, double newPrice, int newQty)
    {
        if (products.empty())
        {
            cout << "--> No Products to update." << endl;
            return;
        }
        for (int i = 0; i < products.size(); i++)
        {
            if (id == products[i].getProductID())
            {
                products[i].setProductName(newName);
                products[i].setProductPrice(newPrice);
                products[i].setQuantity(newQty);
                break;
            }
        }
        cout << "--> Product Updated Successfully!" << endl;
    }
    void deleteProduct(int id)
    {
        if (products.empty())
        {
            cout << "--> No Products to delete." << endl;
            return;
        }
        bool found = false;
        string deletedProduct;
        for (int i = 0; i < products.size(); i++)
        {
            if (id == products[i].getProductID())
            {
                deletedProduct = products[i].getProductName();
                found = true;
                products.erase(products.begin() + i);
                break;
            }
        }
        if (found)
        {
            cout << "--> Product (" << deletedProduct << ") Deleted Successfully!" << endl;
        }
        else
        {
            cout << "--> Product with this id (" << id << ") doesn't exist!" << endl;
        }
    }
    void displayAllProducts()
    {
        if (products.empty())
        {
            cout << "--> No Products to display." << endl;
            return;
        }
        cout << string(41, '=') << " All Products " << string(42, '=') << "\n";
        cout << "|" << setw(15) << "Product ID" << setw(5)
             << "|" << setw(17) << "Product Name" << setw(5)
             << "|" << setw(10) << "Price" << setw(8)
             << "|" << setw(13) << "Quantity" << setw(5)
             << "|" << setw(14) << "Category ID" << setw(3)
             << "|" << endl;
        cout << string(97, '-') << endl;
        for (int i = 0; i < products.size(); i++)
        {
            products[i].displayProduct();
        }
    }
    int searchProductByID(int id)
    {
        int index = -1;
        for (int i = 0; i < products.size(); i++)
        {
            if (id == products[i].getProductID())
            {
                index = i;
                break;
            }
        }
        return index;
    }
    int searchProductByName(string name)
    {
        int index = -1;
        for (int i = 0; i < products.size(); i++)
        {
            if (name == products[i].getProductName())
            {
                index = i;
                break;
            }
        }
        return index;
    }
    void displayProdcutById(int id)
    {
        if (products.empty())
        {
            cout << "--> No Products to display." << endl;
            return;
        }
        cout << string(39, '=') << " Product Searched " << string(39, '=') << "\n";
        cout << "|" << setw(15) << "Product ID" << setw(5)
             << "|" << setw(17) << "Product Name" << setw(5)
             << "|" << setw(10) << "Price" << setw(8)
             << "|" << setw(13) << "Quantity" << setw(5)
             << "|" << setw(14) << "Category ID" << setw(3)
             << "|" << endl;
        cout << string(97, '-') << endl;
        for (int i = 0; i < products.size(); i++)
        {
            if (id == products[i].getProductID())
            {
                products[i].displayProduct();
                break;
            }
        }
    }
    void displayProductByName(string name)
    {
        if (products.empty())
        {
            cout << "--> No Products to display." << endl;
            return;
        }
        cout << string(39, '=') << " Product Searched " << string(39, '=') << "\n";
        cout << "|" << setw(15) << "Product ID" << setw(5)
             << "|" << setw(17) << "Product Name" << setw(5)
             << "|" << setw(10) << "Price" << setw(8)
             << "|" << setw(13) << "Quantity" << setw(5)
             << "|" << setw(14) << "Category ID" << setw(3)
             << "|" << endl;
        cout << string(97, '-') << endl;
        for (int i = 0; i < products.size(); i++)
        {
            if (name == products[i].getProductName())
            {
                products[i].displayProduct();
                break;
            }
        }
    }
    void displayProductByCategory(int categoryID)
    {
        if (products.empty())
        {
            cout << "--> No Products to display." << endl;
            return;
        }
        bool found = false;
        cout << endl
             << string(35, '=') << " Products Choosen Category " << string(35, '=') << "\n";
        cout << "|" << setw(15) << "Product ID" << setw(5)
             << "|" << setw(17) << "Product Name" << setw(5)
             << "|" << setw(10) << "Price" << setw(8)
             << "|" << setw(13) << "Quantity" << setw(5)
             << "|" << setw(14) << "Category ID" << setw(3)
             << "|" << endl;
        cout << string(97, '-') << endl;
        for (int i = 0; i < products.size(); i++)
        {
            if (categoryID == products[i].getCategoryID())
            {
                products[i].displayProduct();
                found = true;
            }
        }
        if (!found)
        {
            cout << "--> No products with this category!" << endl;
        }
    }
    void sellProduct(int id, int qty)
    {
        if (products.empty())
        {
            cout << "--> No Product in Stock." << endl;
            return;
        }
        for (int i = 0; i < products.size(); i++)
        {
            if (id == products[i].getProductID())
            {
                products[i].updateStock(-qty);
            }
        }
    }
    bool checkDuplicateIdProducts(int id)
    {
        for (int i = 0; i < products.size(); i++)
        {
            if (id == products[i].getProductID())
            {
                return true;
                break;
            }
        }
        return false;
    }
    bool productExistsInCategories(int categoryID)
    {
        for (int i = 0; i < categories.size(); i++)
        {
            if (categoryID == categories[i].getCategoryID())
            {
                return true;
                break;
            }
        }
        return false;
    }
    Product getProductByID(int productID)
    {
        int index = searchProductByID(productID);
        if (index != -1)
        {
            return products[index];
        }
        return Product(); // Return empty product if not found
    }
    // User Management
    void addUser(User u)
    {
        users.push_back(u);
    }
    void deleteUser(string name, string currentAdmin)
    {
        if (users.empty())
        {
            cout << "--> No Users to delete!" << endl;
            return;
        }
        if (name == currentAdmin)
        {
            cout << "--> You cannot delete your own account!" << endl;
            return;
        }
        int index = findUserByUsername(name);
        if (index == -1)
        {
            cout << "--> Users Not found!" << endl;
        }
        else
        {
            cout << "--> Are you sure want to delete this user (" << name << ")? (1 = Yes, 0 = No)" << endl;
            int answer;
            cout << "Your Choice (1 = Yes, 0 = No): ";
            cin >> answer;
            if (answer == 1)
            {
                users.erase(users.begin() + index);
                cout << "-> Users (" << name << ") deleted Successfully!" << endl;
            }
            else if (answer == 0)
            {
                cout << "-> User deletion has been cancelled." << endl;
            }
            else
            {
                cout << "Invalid Option!\n-> User deleted Unsuccessfully!!!" << endl;
            }
        }
    }
    void displayAllUsers()
    {
        if (users.empty())
        {
            cout << "--> No Users to display!" << endl;
            return;
        }
        cout << string(21, '=') << " All Users " << string(21, '=') << "\n";
        cout << "|" << setw(18) << "UserName" << setw(10)
             << "|" << setw(14) << "Role" << setw(10)
             << "|" << endl;
        cout << string(53, '-') << endl;
        for (int i = 0; i < users.size(); i++)
        {
            users[i].displayUser();
        }
    }
    int findUserByUsername(string username)
    {
        int index = -1;
        for (int i = 0; i < users.size(); i++)
        {
            if (username == users[i].getUsername())
            {
                index = i;
                break;
            }
        }
        return index;
    }
    bool authenticateUser(string username, string password, User &loggedInUser)
    {
        int index = findUserByUsername(username);
        if (index != -1 && users[index].verifyPassword(password))
        {
            loggedInUser = users[index];
            return true;
        }
        return false;
    }
    void createDefaultUsers()
    {
        if (users.empty())
        {
            User admin("admin", "admin123", true);
            User customer("customer", "pass123", false);
            addUser(admin);
            addUser(customer);
            saveUsersToFile();
            cout << "--> Default users created!" << endl;
        }
    }
    // file handlings methods
    void saveCategoriesToFile()
    {
        file.open("categories.txt", ios ::out);
        if (!file)
        {
            cout << "--> Error opening file" << endl;
            return;
        }
        else
        {
            for (int i = 0; i < categories.size(); i++)
            {
                file << categories[i].getCategoryID() << "|" << categories[i].getCategoryName() << "|" << categories[i].getDescription() << "\n";
            }
        }
        file.close();
    }
    void saveProductsToFile()
    {
        file.open("products.txt", ios ::out);
        if (!file)
        {
            cout << "--> Error opening file" << endl;
            return;
        }
        else
        {
            for (int i = 0; i < products.size(); i++)
            {
                file << products[i].getProductID() << "|" << products[i].getProductName() << "|" << products[i].getProductPrice() << "|" << products[i].getQuantity() << "|" << products[i].getCategoryID() << "\n";
            }
        }
        file.close();
    }
    void saveUsersToFile()
    {
        file.open("users.txt", ios::out);
        if (!file)
        {
            cout << "--> Error opening users file" << endl;
            return;
        }
        else
        {
            for (int i = 0; i < users.size(); i++)
            {
                file << users[i].getUsername() << "|" << users[i].getPassword() << "|" << users[i].isAdminUser() << "\n";
            }
        }
        file.close();
    }
    void loadCategoriesFromFile()
    {
        file.open("categories.txt", ios ::in);
        if (!file)
        {
            cout << "--> Error opening categories file" << endl;
            return;
        }
        else
        {
            string line;
            int maxID = 0;
            while (getline(file, line))
            {
                if (line.empty())
                    continue;
                stringstream ss(line); // Turns a string into a "stream" that can read from piece by piece.
                string tempID, tempCategoryName, tempCategoryDescription;
                getline(ss, tempID, '|');
                getline(ss, tempCategoryName, '|');
                getline(ss, tempCategoryDescription, '|');
                if (!tempID.empty())
                {
                    // convert id from string to int
                    int categoryID = stoi(tempID); // string to int
                    if (categoryID > maxID)
                    {
                        maxID = categoryID;
                    }
                    Category newCategory(categoryID, tempCategoryName, tempCategoryDescription);
                    // add to vector
                    categories.push_back(newCategory);
                }
            }
            categoryID = maxID + 1;
        }
        file.close();
    }
    void loadProductsFromFile()
    {
        file.open("products.txt", ios ::in);
        if (!file)
        {
            cout << "--> Error opening products file" << endl;
            return;
        }
        else
        {
            string line;
            int maxID = 0;
            while (getline(file, line))
            {
                if (line.empty())
                    continue;
                stringstream ss(line);
                string tempID, tempName, tempPrice, tempQty, tempCategoryID;
                getline(ss, tempID, '|');
                getline(ss, tempName, '|');
                getline(ss, tempPrice, '|');
                getline(ss, tempQty, '|');
                getline(ss, tempCategoryID, '|');
                if (!tempID.empty() && !tempPrice.empty() && !tempQty.empty() && !tempCategoryID.empty())
                {
                    int productID = stoi(tempID);
                    if (productID > maxID)
                    {
                        maxID = productID;
                    }
                    double productPrice = stod(tempPrice);
                    int productQty = stoi(tempQty);
                    int categoryID = stoi(tempCategoryID);
                    Product newProduct(productID, tempName, productPrice, productQty, categoryID);
                    // add to vector
                    products.push_back(newProduct);
                }
            }
            productID = maxID + 1;
        }
        file.close();
    }
    void loadUsersFromFile()
    {
        file.open("users.txt", ios::in);
        if (!file)
        {
            cout << "--> Error opening users file" << endl;
            return;
        }
        else
        {
            string line;
            while (getline(file, line))
            {
                if (line.empty())
                    continue;
                stringstream ss(line);
                string tempUsername, tempPassword, tempIsAdmin;
                getline(ss, tempUsername, '|');
                getline(ss, tempPassword, '|');
                getline(ss, tempIsAdmin, '|');
                // convert string to boolean
                bool isAdmin = (tempIsAdmin == "1");
                User newUser(tempUsername, tempPassword, isAdmin);
                users.push_back(newUser);
            }
        }
        file.close();
    }
    void saveAllData()
    {
        saveCategoriesToFile();
        saveProductsToFile();
        saveUsersToFile();
    }
    void loadAllData()
    {
        products.clear();
        categories.clear();
        users.clear();
        loadCategoriesFromFile();
        loadProductsFromFile();
        loadUsersFromFile();
    }
};

int main()
{
    Inventory inventory;
    inventory.loadAllData();        // Load from files
    inventory.createDefaultUsers(); // if No users yet

    int choice;
    do
    {
        cout << "\n=======================================================\n";
        cout << "    --> Welcome to Inventory Management System! <--\n";
        cout << "=======================================================\n";
        mainMenu();
        cout << "Enter Your Option: ";
        cin >> choice;
        cin.ignore();
        switch (choice)
        {
        case 1:
        {
            string username, password;
            cout << "\n=============================\n";
            cout << "    USER AUTHENTICATION\n";
            cout << "=============================\n";
            cout << "Please log in to continue...\n";
            cout << "\nEnter your UserName: ";
            getline(cin, username);
            cout << "Enter your Password: ";
            getline(cin, password);
            User loginUser;
            if (inventory.authenticateUser(username, password, loginUser))
            {
                if (loginUser.isAdminUser())
                {
                    cout << "--> Login Successfully!" << endl;
                    cout << "\nWelcome Admin (" << loginUser.getUsername() << ")!";
                    do
                    {
                        adminMenu();
                        cout << "Enter Your Option: ";
                        cin >> choice;
                        cin.ignore();
                        switch (choice)
                        {
                        case 1:
                        {
                            int categoryChoice;
                            do
                            {
                                // category Menu
                                cout << "\n---- Category Management ----" << endl;
                                cout << "1. Add Category" << endl;
                                cout << "2. Delete Category" << endl;
                                cout << "3. View All Categories" << endl;
                                cout << "4. Back to Admin Menu" << endl;
                                cout << "Enter Your Option: ";
                                cin >> categoryChoice;
                                cin.ignore();
                                switch (categoryChoice)
                                {
                                case 1:
                                {
                                    cout << endl;
                                    string categoryName, description;
                                    cout << "Enter Category Name: ";
                                    getline(cin, categoryName);
                                    cout << "Enter Category Description: ";
                                    getline(cin, description);
                                    inventory.addCategory(categoryName, description);
                                    inventory.saveAllData();
                                    cout << "--> Category Added Successfully!" << endl;
                                    break;
                                }
                                case 2:
                                {
                                    cout << endl;
                                    int categoryID;
                                    inventory.displayAllCategories();
                                    cout << "Enter Category ID to delete: ";
                                    cin >> categoryID;
                                    inventory.deleteCategory(categoryID);
                                    inventory.saveAllData();
                                    break;
                                }
                                case 3:
                                {
                                    cout << endl;
                                    inventory.displayAllCategories();
                                    break;
                                }
                                case 4:
                                    cout << "\n--> Back to Menu...!" << endl;
                                    break;
                                default:
                                    cout << "\n-->Invalid Option...!" << endl;
                                    break;
                                }
                            } while (categoryChoice != 4);
                            break;
                        }
                        case 2:
                        {
                            int prodChoice;
                            do
                            {
                                // Product menu
                                cout << "\n-------- Product Management --------" << endl;
                                cout << "1. Add Product" << endl;
                                cout << "2. Update Product" << endl;
                                cout << "3. Delete Product" << endl;
                                cout << "4. View All Products and Categories" << endl;
                                cout << "5. Search Product" << endl;
                                cout << "6. Back to Admin Menu" << endl;
                                cout << "Enter Your Option: ";
                                cin >> prodChoice;
                                cin.ignore();
                                cout << endl;
                                switch (prodChoice)
                                {
                                case 1:
                                {
                                    int quantity, categoryID;
                                    string productName;
                                    double productPrice;
                                    cout << "Enter Product Name: ";
                                    getline(cin, productName);
                                    do
                                    {
                                        cout << "Enter Product Price: ";
                                        cin >> productPrice;
                                        if (productPrice <= 0)
                                        {
                                            cout << "--> Can't be negative value." << endl;
                                        }
                                    } while (productPrice <= 0);
                                    do
                                    {
                                        cout << "Enter Quantity: ";
                                        cin >> quantity;
                                        if (quantity <= 0)
                                        {
                                            cout << "--> Can't be negative amount." << endl;
                                        }
                                    } while (quantity <= 0);
                                    inventory.displayAllCategories();
                                    do
                                    {
                                        cout << "Enter Category ID: ";
                                        cin >> categoryID;
                                        if (!(inventory.productExistsInCategories(categoryID)))
                                        {
                                            cout << "\n--> No such category exists." << endl;
                                        }
                                    } while (!(inventory.productExistsInCategories(categoryID)));
                                    inventory.addProduct(productName, productPrice, quantity, categoryID);
                                    inventory.saveAllData();
                                    cout << "--> Product Added Successfully!" << endl;
                                    break;
                                }
                                case 2:
                                {
                                    int productIDtoUpdate, newQty;
                                    double newPrice;
                                    string newName;
                                    inventory.displayAllProducts();
                                    cout << "Enter Product ID to update: ";
                                    cin >> productIDtoUpdate;
                                    cin.ignore();
                                    if (!(inventory.checkIfProductExist(productIDtoUpdate)))
                                    {
                                        cout << "--> Product not found." << endl;
                                        break;
                                    }
                                    cout << "Enter Product New Name: ";
                                    getline(cin, newName);
                                    cout << "Enter Product New Price: ";
                                    cin >> newPrice;
                                    cout << "Enter Product New Quantity: ";
                                    cin >> newQty;
                                    inventory.updateProduct(productIDtoUpdate, newName, newPrice, newQty);
                                    inventory.saveAllData();
                                    break;
                                }
                                case 3:
                                {
                                    int productID;
                                    inventory.displayAllProducts();
                                    cout << "Enter Product ID to Delete: ";
                                    cin >> productID;
                                    inventory.deleteProduct(productID);
                                    inventory.saveAllData();
                                    break;
                                }
                                case 4:
                                {
                                    inventory.displayAllProducts();
                                    cout << endl;
                                    inventory.displayAllCategories();
                                    break;
                                }
                                case 5:
                                {
                                    int searchChoice;
                                    do
                                    {
                                        cout << "\n--> Search By\n1. ID\n2. Name\n3. Back to Product Menu\n";
                                        cout << "Enter your Option: ";
                                        cin >> searchChoice;
                                        cin.ignore();
                                        cout << endl;
                                        switch (searchChoice)
                                        {
                                        case 1:
                                        {
                                            int id;
                                            cout << "Enter ID to search Product: ";
                                            cin >> id;
                                            int index = inventory.searchProductByID(id);
                                            if (index == -1)
                                            {
                                                cout << "--> Product Not found!" << endl;
                                            }
                                            else
                                            {
                                                cout << endl;
                                                inventory.displayProdcutById(id);
                                            }
                                            break;
                                        }
                                        case 2:
                                        {
                                            string name;
                                            cout << "Enter Name to search Product: ";
                                            getline(cin, name);
                                            cin.clear();
                                            int index = inventory.searchProductByName(name);
                                            if (index == -1)
                                            {
                                                cout << "--> Product Not found." << endl;
                                            }
                                            else
                                            {
                                                cout << endl;
                                                inventory.displayProductByName(name);
                                            }
                                            break;
                                        }
                                        case 3:
                                            cout << "--> Back to Menu...!" << endl;
                                            break;
                                        default:
                                            cout << "--> Invalid Option...!" << endl;
                                            break;
                                        }
                                    } while (searchChoice != 3);
                                    break;
                                }
                                case 6:
                                    cout << "--> Back to Menu...!" << endl;
                                    break;
                                default:
                                    cout << "--> Invalid Option...!" << endl;
                                    break;
                                }
                            } while (prodChoice != 6);

                            break;
                        }
                        case 3:
                        {
                            int userChoice;
                            do
                            {
                                cout << "\n--- User Management ---" << endl;
                                cout << "1. Add User" << endl;
                                cout << "2. Delete User" << endl;
                                cout << "3. View All Users" << endl;
                                cout << "4. Back to Menu" << endl;
                                cout << "Enter Your Option: ";
                                cin >> userChoice;
                                cin.ignore();
                                cout << endl;
                                switch (userChoice)
                                {
                                case 1:
                                {
                                    string name, password;
                                    int role;
                                    cout << "Enter UserName: ";
                                    getline(cin, name);
                                    cout << "Enter Password: ";
                                    getline(cin, password);
                                    cout << "Enter Role (1 = Admin, 0 = Customer): ";
                                    cin >> role;
                                    User newUser(name, password, role);
                                    inventory.addUser(newUser);
                                    cout << "-> User added Successfully!" << endl;
                                    inventory.saveAllData();
                                    break;
                                }
                                case 2:
                                {
                                    string name;
                                    string currentnameLogin;

                                    inventory.displayAllUsers();
                                    cout << "Enter UserName to delete User: ";
                                    getline(cin, name);
                                    inventory.deleteUser(name, loginUser.getUsername());
                                    inventory.saveAllData();
                                    break;
                                }
                                case 3:
                                {
                                    inventory.displayAllUsers();
                                    break;
                                }
                                case 4:
                                    cout << "--> Back to Menu...!" << endl;
                                    break;
                                default:
                                    cout << "--> Invalid Option...!" << endl;
                                    break;
                                }
                            } while (userChoice != 4);
                            break;
                        }
                        case 4:
                        {
                            cout << "\n--> Logging out...!" << endl;
                            break;
                        }
                        default:
                        {
                            cout << "\n--> Invalid Option...!" << endl;
                            break;
                        }
                        }
                    } while (choice != 4);
                }
                else
                {
                    cout << "\n--> Access denied! Not an admin account." << endl;
                }
            }
            else
            {
                cout << "\n--> Invalid User...!" << endl;
            }
            break;
        }
        case 2:
        {
            string username;
            string password;
            cout << "\n=============================\n";
            cout << "    USER AUTHENTICATION\n";
            cout << "=============================\n";
            cout << "Please log in to continue...\n";
            cout << "\nEnter your UserName: ";
            getline(cin, username);
            cout << "Enter your Password: ";
            getline(cin, password);
            User loginUser;
            if (inventory.authenticateUser(username, password, loginUser))
            {
                if (loginUser.isAdminUser())
                {
                    cout << "--> Login Successfully!" << endl;
                    cout << "\nWelcome Admin (" << loginUser.getUsername() << ")!";
                }
                else
                {
                    cout << "--> Login Successfully!" << endl;
                    cout << "\nWelcome Customer (" << loginUser.getUsername() << ")!";
                }
                Cart cart;
                do
                {
                    customerMenu();
                    cout << "Enter Your Option: ";
                    cin >> choice;
                    cin.ignore();
                    cout << endl;
                    switch (choice)
                    {
                    case 1:
                    {
                        inventory.displayAllProducts();
                        break;
                    }
                    case 2:
                    {
                        inventory.displayAllCategories();
                        cout << endl;
                        int categoryID;
                        cout << "Enter category ID: ";
                        cin >> categoryID;
                        cin.ignore();
                        inventory.displayProductByCategory(categoryID);
                        break;
                    }
                    case 3:
                    {
                        int productID, qty;
                        inventory.displayAllProducts();
                        cout << "Enter Product ID to add to Cart: ";
                        cin >> productID;
                        if (!inventory.checkIfProductExist(productID))
                        {
                            cout << "--> Product not found!" << endl;
                            break;
                        }
                        cout << "Enter Quantity: ";
                        cin >> qty;
                        cin.ignore();
                        if (cart.checkSameProduct(productID))
                        {
                            cout << "--> Already added to Cart!" << endl;
                        }
                        else
                        {
                            Product product = inventory.getProductByID(productID);
                            if (product.getProductID() == 0)
                            {
                                cout << "--> Product not found!" << endl;
                            }
                            else if (product.getQuantity() < qty)
                            {
                                cout << "--> Insufficient stock! Available: " << product.getQuantity() << endl;
                            }
                            else
                            {
                                cart.addItem(product, qty);
                                cout << "--> Product added to cart!" << endl;
                            }
                        }
                        break;
                    }
                    case 4:
                    {
                        cart.displayCart();
                        break;
                    }
                    case 5:
                    {
                        int productID, newQty;
                        cart.displayCart();
                        cout << endl;
                        if (!cart.isEmpty())
                        {
                            cout << "Enter Product ID to update: ";
                            cin >> productID;
                            cout << "Enter New Quantity: ";
                            cin >> newQty;
                            cin.ignore();
                            Product product = inventory.getProductByID(productID);
                            if (product.getQuantity() < newQty)
                            {
                                cout << "--> Insufficient stock! Available: " << product.getQuantity() << endl;
                            }
                            else
                            {
                                cart.updateQuantity(productID, newQty);
                            }
                        }
                        break;
                    }
                    case 6:
                    {
                        int productID;
                        cart.displayCart();
                        cout << endl;
                        if (!cart.isEmpty())
                        {
                            cout << "Enter Product ID to remove from Cart: ";
                            cin >> productID;
                            cin.ignore();
                            cart.removeItem(productID);
                        }
                        break;
                    }
                    case 7:
                    {
                        if (cart.isEmpty())
                        {
                            cout << "--> Your Cart is empty!" << endl;
                        }
                        else
                        {
                            cart.displayCart();
                            cout << "--> Confirm checkout? (1 = Yes, 0 = No): ";
                            int confirm;
                            cin >> confirm;
                            cin.ignore();
                            if (confirm == 1)
                            {
                                vector<CartItem> cartItems = cart.getItems();
                                for (int i = 0; i < cartItems.size(); i++)
                                {
                                    int productID = cartItems[i].getProduct().getProductID();
                                    int productQty = cartItems[i].getQuantity();
                                    inventory.sellProduct(productID, productQty);
                                }
                                inventory.saveAllData();
                                cart.clearCart();
                                cout << "-> Checkout successful!\n";
                                cout << "================================\n";
                                cout << "  THANK YOU FOR SHOPPING HERE! \n";
                                cout << "================================\n";
                            }
                            else if (confirm == 0)
                            {
                                cout << "-> Checkout cancellation\n";
                            }
                            else
                            {
                                cout << "Invalid Option!\n->Checkout fail!" << endl;
                            }
                        }
                        break;
                    }
                    case 8:
                        cout << "\n--> Logging out...!" << endl;
                        break;
                    default:
                        cout << "\n--> Invalid Option...!" << endl;
                        break;
                    }
                } while (choice != 8);
            }
            else
            {
                cout << "\n--> Invalid User...!" << endl;
            }
            break;
        }
        case 3:
        {
            inventory.saveAllData(); // Save to files
            cout << "\n--> Exiting the Program...!" << endl;
            break;
        }
        default:
        {
            cout << "\n--> Invalid Option...!" << endl;
            break;
        }
        }
    } while (choice != 3);
    return 0;
}