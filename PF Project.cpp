#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <vector>

using namespace std;
struct Bake {
    string category;
    string producNames;
    int price;
    int stock;
};

#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define ITALIC  "\033[3m"

#define TITLE   "\033[1;33m"   
#define MENU    "\033[36m"     
#define INPUT   "\033[32m"     
#define ERRORC  "\033[1;31m"   
#define INFO    "\033[37m"     
#define SUCCESS "\033[1;32m"   

int totalProducts = 0;
Bake* products = nullptr;//DMA
string category[10] = { "Cakes", "Biscuits", "Pastries","Donuts","Sandwiches","Breads","Desserts","Beverages","Snacks","Cupcakes_&_Muffins" };

string c_name = "";
int generateInvoiceNo();

void receiptHeader(ofstream& file, int invoiceNo, string customer, string payment);
void receiptItem(ofstream& file, vector<int> no, vector<float> qty, vector<int> subtotal);
void receiptFooter(ofstream& file, float total, float cash);

// Product file handling
void loadProducts();
void saveProducts();

// Product management
void addProduct();
void deleteProduct();
void updateProduct();
void searchProduct();

// Admin functions
bool adminlogin();
void displaystock();
void showSalesHistory();

// Customer functions
void displaymenu();
void saveSale(vector<int> choice,
    vector<float> quantity,
    vector<int> sub_total,
    string customerName,
    int total);
bool loginUser();
int main() {
    ifstream file("products.txt");
    ofstream user("Users.txt", ios::app);
    if (!file) {
        cout << "Products file not found!\n";
        return 0;
    }
    products = new Bake[200];

    loadProducts();


    int role, add, x;
    float total = 0;
    char again = 'y', more = 'y';
    int invoice_number;
    bool run = false;
    cout << TITLE << BOLD
        << setw(50) << "WELCOME TO MZH BAKERS"
        << RESET << endl;

    cout << ITALIC << INFO << TITLE
        << setw(47) << "Sign of Quality"
        << RESET << endl << endl;


    while (again == 'y' || again == 'Y') {
        cout << TITLE << BOLD << "\n| Main Menu |" << RESET;
        cout << MENU << "\n1. Admin\n2. Customer\n3. Exit" << RESET;
        cout << INPUT << "\nSelect Option: " << RESET;

        cin >> role;
        //if()
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << ERRORC << "Invalid input!\nEnter a number.\n\n" RESET;
            continue;
        }

        if (role == 3) {
            cout << "\nThank you for visiting MZH Bakers!\n";
            break;
        }

        else if (role == 1) {
            if (adminlogin()) {
                int choice;
                cout << SUCCESS << BOLD << "Login Successful as Admin!" << RESET << endl;

                int adminChoice;
                do {
                    cout << MENU << "\nAdmin Options:" << RESET;
                    cout << MENU << "\n1. Increase Stock" << RESET;
                    cout << MENU << "\n2. Add New Product" << RESET;
                    cout << MENU << "\n3. Delete Product";
                    cout << MENU << "\n4. Update Product";
                    cout << MENU << "\n5. Search Product";
                    cout << MENU << "\n6. Show Sales History";
                    cout << MENU << "\n7. Display Menu";
                    cout << MENU << "\n8. Back to Main Menu";
                    cout << INPUT << "\nEnter choice: " << RESET;
                    cin >> adminChoice;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << ERRORC << "Invalid input!\nEnter a number.\n\n" << RESET;
                        continue;
                    }
                    switch (adminChoice) {
                    case 1:
                    {
                        displaystock();
                        cout << INPUT << "\nSelect Product Number to Increase Stock: " << RESET;
                        cin >> choice;//24
                        cout << INPUT << "Enter Amount to add: " << RESET;
                        cin >> add;//50
                        Bake* p = &products[choice - 1];//Pointers
                        p->stock += add;//Pointers
                        cout << SUCCESS << "\nStock Updated!\n" << RESET;
                        saveProducts();
                        break;
                    }

                    case 2:
                        addProduct();
                        break;

                    case 3:
                        deleteProduct();
                        break;

                    case 4:
                        updateProduct();
                        break;

                    case 5:
                        searchProduct();
                        break;

                    case 6:
                        showSalesHistory();
                        break;
                    case 7:
                        displaymenu();
                        break;
                    }

                } while (adminChoice != 8);
            }
            else {
                cout << "Invalid Password!";
            }
        }
        else if (role == 2) {
            int customer_choice;
            cout << MENU << "\n1.Login as a customer\n" << RESET;
            cout << MENU << "2.Register Now\n" << RESET;
            cout << MENU << "3.Back to Main Menu\n" << RESET;
            cout << "\nEnter Your Choice: ";
            cin >> customer_choice;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << ERRORC << "Invalid input!\nEnter a number.\n\n" << RESET;
                continue;
            }
            if (customer_choice == 1) {
                bool give = loginUser();

                if (give) {

                    cout << SUCCESS << "Login Successful\n" << RESET;
                    run = true;
                }
                else {

                    cout << ERRORC << "Invalid Username or Password\n" << RESET;
                    continue;
                }




            }
            else if (customer_choice == 2) {
                cout << "\n---|Register Now|---"<<endl;
                cout << INPUT << "\nEnter Your Name: " << RESET;
                cin >> c_name;
                cout << INPUT << "Enter Your User Name: " << RESET;
                string username;
                cin >> username;
                cout << INPUT << "Enter Password: " << RESET;
                string p_word;
                cin >> p_word;
                user << c_name << " " << username << " " << p_word << endl;
                run = true;

            }
            else if (customer_choice == 3) {
                continue;

            }
            else {
                cout << ERRORC << "Invalid Input" << RESET << endl;
                continue;
            }
            if (run) {

                cout << SUCCESS << "\nLogin Successful as CUSTOMER!\n" << RESET;
                cout << "Customer Name: " << c_name << endl;

                const int s = 100;
                vector<float> quantity;
                vector<int> sub_total;
                vector<int> choice;

                int c = 0;
                ofstream fout("Receipt.txt", ios::app);
                do {
                    displaymenu();
                    int choose;
                    int amount;
                    cout << INPUT << "Enter Your Choice (1-" << totalProducts << "): " << RESET;
                    cin >> choose;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "Invalid input!\nEnter a number.\n\n";
                        continue;
                    }

                    if (choose < 1 || choose > totalProducts) {
                        cout << "\nInvalid Choice!";
                        continue;
                    }
                    choice.push_back(choose);

                    cout << "\nYou Choose " << products[choose - 1].producNames << ".";
                    cout << "\nHow much do you need: ";
                    cin >> amount;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "Invalid input!\nEnter a number.\n\n";
                        continue;
                    }

                    if (amount > products[choose - 1].stock) {
                        cout << ERRORC << "\nNot Enough Stock!" << RESET;
                        continue;
                    }
                    quantity.push_back(amount);
                    int single_total;
                    single_total = amount * products[choose - 1].price;
                    sub_total.push_back(single_total);
                    cout << MENU << "Your Total: " << sub_total[c] << " RS" << RESET;
                    total += sub_total[c];
                    products[choose - 1].stock -= amount;

                    saveProducts();
                    c++;

                    cout << TITLE << "\nDo you want to buy more items: (y/n) " << RESET;
                    cin >> more;
                } while (more == 'y' || more == 'Y');
                string payment_method;
                do {
                    cout << INPUT << "Enter payment method: (Cash/Card): " << RESET;

                    cin >> payment_method;

                    if (!(payment_method == "Cash" || payment_method == "cash" || payment_method == "card" || payment_method == "Card")) {
                        cout << ERRORC << "Inavlid payment method." << endl << RESET;
                        continue;
                    }

                } while (!(payment_method == "Cash" || payment_method == "cash" || payment_method == "card" || payment_method == "Card"));

                saveSale(choice, quantity, sub_total, c_name, total);
                invoice_number = generateInvoiceNo();
                receiptHeader(fout, invoice_number, c_name, payment_method);
                receiptItem(fout, choice, quantity, sub_total);
                ofstream customer(c_name.append(".txt"));
                receiptHeader(customer, invoice_number, c_name, payment_method);
                receiptItem(customer, choice, quantity, sub_total);
                do {
                    cout << TITLE << "\nTotal Bill : " << total << " RS" << RESET;
                    cout << TITLE << "\nMoney Taken: " << RESET;
                    cin >> x;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << ERRORC << "Invalid input!\nEnter a number.\n\n" << RESET;
                        continue;
                    }
                    if (x < total)
                    {
                        cout << ERRORC << "\nInvalid Amount!" << RESET;
                        cout << MENU << "\nPlease Try Again!" << RESET;
                        continue;
                    }

                    cout <<TITLE<< "Change     : " << x - total << " RS\n";
                    receiptFooter(fout, total, x);
                    receiptFooter(customer, total, x);
                    break;
                } while (x != total);

            }
            else {
                cout << ERRORC << "Please login first" << endl << RESET;
            }
            cout << TITLE << "\nDo you want to continue (y/n)?: " << RESET;
            cin >> again;
            run = false;
            total = 0;
        }
        else {
            cout << ERRORC << "Invalid input." << endl << RESET;
            continue;
        }
    }
    delete[]products;//DMA
    cout << TITLE << "\nProgram Ended. Goodbye!\n" << RESET;
    return 0;

}



int generateInvoiceNo() {
    static int invoice = 1001;
    return invoice++;
}


void receiptHeader(ofstream& file, int invoiceNo, string customer, string payment) {
    file << "\n\n\n==============================================\n";
    file << "\t\t MZH BAKERS RECEIPT \n";
    file << "==============================================\n";
    file << "Invoice No : " << invoiceNo << endl;
    file << "Customer : " << customer << endl;
    file << "Payment : " << payment << endl;
    file << "----------------------------------------------\n";
    file << left << setw(5) << "No"
        << setw(25) << "Item"
        << setw(10) << "Qty"
        << setw(10) << "Amount\n";
    file << "-------------------------------------------\n";
}

void receiptItem(ofstream& file, vector<int> no, vector <float> qty, vector<int> sub_total) {
    for (int i = 0; i < no.size(); i++) {

        int id = no[i];
        file << left << setw(5) << id
            << setw(25) << products[id - 1].producNames
            << setw(9) << qty[i]
            << setw(9) << sub_total[i] << endl;
    }
}

void receiptFooter(ofstream& file, float total, float cash) {
    file << "--------------------------------------------\n";
    file << setw(39) << "Total Bill:" << total << " RS\n";
    file << setw(39) << "Cash Paid:" << cash << " RS\n";
    file << setw(39) << "Change:" << cash - total << " RS\n";
    file << "==============================================\n";
    file << " \tTHANK YOU FOR SHOPPING AT MZH! \n";
    file << "==============================================\n\n";
}
void loadProducts() {
    ifstream file("products.txt");
    totalProducts = 0;

    while (file >> products[totalProducts].category
        >> products[totalProducts].producNames
        >> products[totalProducts].price
        >> products[totalProducts].stock) {
        totalProducts++;
    }

    file.close();
}
void saveProducts() {
    ofstream file("products.txt");

    for (int i = 0; i < totalProducts; i++) {
        file << products[i].category << " "
            << products[i].producNames << " "
            << products[i].price << " "
            << products[i].stock << endl;
    }
    file.close();
}
void addProduct() {
    cout << "Enter Category Name: ";
    cin >> products[totalProducts].category;

    cout << "Enter Product Name: ";
    cin >> products[totalProducts].producNames;

    cout << "Enter Price: ";
    cin >> products[totalProducts].price;

    cout << "Enter Stock: ";
    cin >> products[totalProducts].stock;

    totalProducts++;
    saveProducts();
    cout << "Product Added Successfully!\n";
}
void deleteProduct() {
    string name;
    cout << "Enter Product Name to Delete: ";
    cin >> name;

    for (int i = 0; i < totalProducts; i++) {
        if (products[i].producNames == name) {

            for (int j = i; j < totalProducts - 1; j++) {
                products[j] = products[j + 1];
            }

            totalProducts--;
            saveProducts();

            cout << "Product Deleted Successfully!\n";
            return;
        }
    }
    cout << "Product Not Found!\n";
}

bool adminlogin() {
    string password;
    int attempts = 3;

    while (attempts--) {
        cout << INPUT << "Enter Password: " << RESET;
        cin >> password;
        if (password == "admin123")
            return true;
        cout << "Wrong Password! Attempts left: " << attempts << endl;
    }
    return false;
}
void displaymenu() {
    cout << "\n\t\t|| Menu ||\n\n";
    cout << MENU << "Select Category:\n" << RESET;

    for (int i = 0; i < 10; i++)
        cout << MENU << i + 1 << ". " << category[i] << endl << RESET;

    int categoryType;
    do {

        cout << INPUT << "\nEnter Category Number: " << RESET;
        cin >> categoryType;

        if (categoryType < 1 || categoryType > 10) {
            cout << "Invalid Category!\n";

        }
    } while (categoryType < 1 || categoryType > 10);

    string selected = category[categoryType - 1];

    cout << "\n--- " << selected << " Items ---\n";

    for (int i = 0; i < totalProducts; i++) {
        if (products[i].category == selected) {
            cout << MENU << i + 1 << ". "
                << products[i].producNames
                << " | Price: " << products[i].price
                << " | Stock: " << products[i].stock << endl << RESET;
        }
    }
}

void displaystock() {
    cout << "\nCurrent Stock Levels:\n";
    for (int i = 0; i < totalProducts; i++) {
        cout << INFO << i + 1 << ". " << products[i].producNames << " = " << products[i].stock << RESET << endl;
    }
}

void saveSale(vector<int>choice, vector<float>quantity, vector<int> sub_total, string customerName, int total) {
    ofstream file("sales.txt", ios::app);
    if (file) {
        file << "\nCustomer Name: " << customerName << endl;
        for (int i = 0; i < choice.size(); i++) {

            file << "Item: " << products[choice[i] - 1].producNames
                << " | Quantity: " << quantity[i]
                << " | Subtotal: " << sub_total[i] << " RS" << endl;
        }
        file << "Total: " << total << endl;
    }
}

void showSalesHistory() {
    ifstream file("sales.txt");
    string line;
    cout << "\nSales History:\n";

    if (!file) {
        cout << "No sales record found.\n";
        return;
    }

    while (getline(file, line)) {
        if (!line.empty())
            cout << line << endl;
    }
}


void searchProduct() {
    string name;
    cout << "\nEnter Product Name to Search: ";
    cin >> name;

    bool found = false;

    for (int i = 0; i < totalProducts; i++) {
        if (products[i].producNames == name) {
            found = true;
            cout << "\nProduct Found!\n";
            cout << "Name: " << products[i].producNames << endl;
            cout << "Price: " << products[i].price << " RS" << endl;
            cout << "Stock: " << products[i].stock << endl;
            break;
        }
    }

    if (!found)
        cout << "\nProduct Not Found!\n";
}

void updateProduct() {
    string name;
    cout << "\nEnter Product Name to Update: ";
    cin >> name;

    int index = -1;

    for (int i = 0; i < totalProducts; i++) {
        if (products[i].producNames == name) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        cout << "\nProduct Not Found!\n";
        return;
    }

    int option;
    cout << "\nWhat do you want to Update?\n";
    cout << "1. Update Product Name\n";
    cout << "2. Update Product Price\n";
    cout << "3. Update Product Stock\n";
    cout << "Enter Option: ";
    cin >> option;

    switch (option) {
    case 1: {
        string newName;
        cout << "Enter New Name: ";
        cin >> newName;
        products[index].producNames = newName;
        cout << "\nName Updated Successfully!\n";
        saveProducts();

        break;
    }
    case 2: {
        int newPrice;
        cout << "Enter New Price: ";
        cin >> newPrice;
        products[index].price = newPrice;
        cout << "\nPrice Updated Successfully!\n";
        saveProducts();

        break;
    }
    case 3: {
        int newStock;
        cout << "Enter New Stock: ";
        cin >> newStock;
        products[index].stock = newStock;
        cout << "\nStock Updated Successfully!\n";
        saveProducts();

        break;
    }
    default:
        cout << "\nInvalid Option!\n";
    }
}
bool loginUser() {
    ifstream login("Users.txt");
    string u_name;
    string userName;
    cout << "\n---|Login Form|---"<<endl;
    cout << INPUT << "\nEnter Username: " << RESET;
    cin >> u_name;
    string password;
    string p_word;

    cout << INPUT << "Enter Password: " << RESET;
    cin >> password;
    bool found = false;
    while (login >> c_name >> userName >> p_word) {
        if (userName == u_name && p_word == password) {
            found = true;
            return found;
        }
    }
    return found;

}