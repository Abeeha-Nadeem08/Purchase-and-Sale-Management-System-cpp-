#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <conio.h>
using namespace std;

struct Product {
    int PId;
    char Pname[30];
    int Balance;
};

struct Purchase {
    int prid;
    int pid;
    int qty;
    float ppu;
};

struct Sales {
    int salid;
    int pid;
    int qty;
    float ppu;
};

void addProduct();
void displayProducts();
void modifyProduct();
void deleteProduct();
void purchaseProduct();
void displayAllPurchases();
void sellProduct();
void displaySaleTransaction();
void displayAllSales();
void displayRevenue();
void productMenu();
void purchaseMenu();
void salesMenu();

int checkProduct(int pid, Product &p) {
    ifstream ifs("product.bin", ios::binary);
    if (!ifs) return 0;

    Product temp;
    while (ifs.read(reinterpret_cast<char*>(&temp), sizeof(temp))) {
        if (temp.PId == pid) {
            p = temp;
            ifs.close();
            return 1;
        }
    }
    ifs.close();
    return 0;
}

void changeBalance(int pid, int diff) {
    ifstream ifs("product.bin", ios::binary);
    ofstream ofs("temp.bin", ios::binary);
    Product p;

    while (ifs.read(reinterpret_cast<char*>(&p), sizeof(p))) {
        if (p.PId == pid) {
            p.Balance = p.Balance + diff;
        }
        ofs.write(reinterpret_cast<char*>(&p), sizeof(p));
    }
    ifs.close();
    ofs.close();

    ifstream ifs2("temp.bin", ios::binary);
    ofstream ofs2("product.bin", ios::binary);
    while (ifs2.read(reinterpret_cast<char*>(&p), sizeof(p))) {
        ofs2.write(reinterpret_cast<char*>(&p), sizeof(p));
    }
    ifs2.close();
    ofs2.close();
}

void addProduct() {
    Product p, chk;
    cout << "Enter PId: ";
    cin >> p.PId;

    if (checkProduct(p.PId, chk) == 1) {
        cout << "PId already exists!" << endl;
        getch();
        return;
    }

    cout << "Enter Pname: ";
    cin >> p.Pname;
    cout << "Enter Balance: ";
    cin >> p.Balance;

    ofstream ofs("product.bin", ios::binary | ios_base::app);
    ofs.write(reinterpret_cast<char*>(&p), sizeof(p));
    ofs.close();

    cout << "Product added." << endl;
    getch();
}

void displayProducts() {
    ifstream ifs("product.bin", ios::binary);
    Product p;
    cout << "\nPId\tPname\t\tBalance" << endl;
    while (ifs.read(reinterpret_cast<char*>(&p), sizeof(p))) {
        cout << p.PId << "\t" << p.Pname << "\t\t" << p.Balance << endl;
    }
    ifs.close();
    getch();
}

void modifyProduct() {
    int id, found = 0;
    cout << "Enter PId to modify: ";
    cin >> id;

    ifstream ifs("product.bin", ios::binary);
    ofstream ofs("temp.bin", ios::binary);
    Product p;

    while (ifs.read(reinterpret_cast<char*>(&p), sizeof(p))) {
        if (p.PId == id) {
            found = 1;
            cout << "Enter new Pname: ";
            cin >> p.Pname;
            cout << "Enter new Balance: ";
            cin >> p.Balance;
        }
        ofs.write(reinterpret_cast<char*>(&p), sizeof(p));
    }
    ifs.close();
    ofs.close();

    if (found == 0) {
        cout << "Record not found." << endl;
        getch();
        return;
    }

    ifstream ifs2("temp.bin", ios::binary);
    ofstream ofs2("product.bin", ios::binary);
    while (ifs2.read(reinterpret_cast<char*>(&p), sizeof(p))) {
        ofs2.write(reinterpret_cast<char*>(&p), sizeof(p));
    }
    ifs2.close();
    ofs2.close();

    cout << "Product modified." << endl;
    getch();
}

void deleteProduct() {
    int id, found = 0;
    cout << "Enter PId to delete: ";
    cin >> id;

    ifstream ifs("product.bin", ios::binary);
    ofstream ofs("temp.bin", ios::binary);
    Product p;

    while (ifs.read(reinterpret_cast<char*>(&p), sizeof(p))) {
        if (p.PId != id) {
            ofs.write(reinterpret_cast<char*>(&p), sizeof(p));
        } else {
            found = 1;
        }
    }
    ifs.close();
    ofs.close();

    if (found == 0) {
        cout << "Record not found." << endl;
        getch();
        return;
    }

    ifstream ifs2("temp.bin", ios::binary);
    ofstream ofs2("product.bin", ios::binary);
    while (ifs2.read(reinterpret_cast<char*>(&p), sizeof(p))) {
        ofs2.write(reinterpret_cast<char*>(&p), sizeof(p));
    }
    ifs2.close();
    ofs2.close();

    cout << "Product deleted." << endl;
    getch();
}

void purchaseProduct() {
    Purchase pr;
    Product p;

    cout << "Enter prid: ";
    cin >> pr.prid;
    cout << "Enter pid: ";
    cin >> pr.pid;

    if (checkProduct(pr.pid, p) == 0) {
        cout << "Product does not exist!" << endl;
        getch();
        return;
    }

    cout << "Enter qty: ";
    cin >> pr.qty;
    cout << "Enter ppu: ";
    cin >> pr.ppu;

    ofstream ofs("purchase.bin", ios::binary | ios_base::app);
    ofs.write(reinterpret_cast<char*>(&pr), sizeof(pr));
    ofs.close();

    changeBalance(pr.pid, pr.qty);
    cout << "Purchase saved." << endl;
    getch();
}

void displayAllPurchases() {
    ifstream ifs("purchase.bin", ios::binary);
    Purchase pr;
    cout << "\nprid\tpid\tqty\tppu" << endl;
    while (ifs.read(reinterpret_cast<char*>(&pr), sizeof(pr))) {
        cout << pr.prid << "\t" << pr.pid << "\t" << pr.qty << "\t" << pr.ppu << endl;
    }
    ifs.close();
    getch();
}

void sellProduct() {
    Sales s;
    Product p;

    cout << "Enter salid: ";
    cin >> s.salid;
    cout << "Enter pid: ";
    cin >> s.pid;

    if (checkProduct(s.pid, p) == 0) {
        cout << "Product does not exist!" << endl;
        getch();
        return;
    }

    cout << "Enter qty (Balance: " << p.Balance << "): ";
    cin >> s.qty;

    if (s.qty > p.Balance) {
        cout << "Not enough balance!" << endl;
        getch();
        return;
    }

    cout << "Enter ppu: ";
    cin >> s.ppu;

    ofstream ofs("sales.bin", ios::binary | ios_base::app);
    ofs.write(reinterpret_cast<char*>(&s), sizeof(s));
    ofs.close();

    changeBalance(s.pid, -s.qty);
    cout << "Sale saved." << endl;
    getch();
}

void displaySaleTransaction() {
    int id, found = 0;
    cout << "Enter salid: ";
    cin >> id;

    ifstream ifs("sales.bin", ios::binary);
    Sales s;
    while (ifs.read(reinterpret_cast<char*>(&s), sizeof(s))) {
        if (s.salid == id) {
            cout << "\nsalid: " << s.salid << endl;
            cout << "pid: " << s.pid << endl;
            cout << "qty: " << s.qty << endl;
            cout << "ppu: " << s.ppu << endl;
            cout << "total: " << s.qty * s.ppu << endl;
            found = 1;
            break;
        }
    }
    ifs.close();

    if (found == 0) {
        cout << "Sale not found." << endl;
    }
    getch();
}

void displayAllSales() {
    ifstream ifs("sales.bin", ios::binary);
    Sales s;
    cout << "\nsalid\tpid\tqty\tppu\ttotal" << endl;
    while (ifs.read(reinterpret_cast<char*>(&s), sizeof(s))) {
        cout << s.salid << "\t" << s.pid << "\t" << s.qty << "\t" << s.ppu << "\t" << s.qty * s.ppu << endl;
    }
    ifs.close();
    getch();
}

void displayRevenue() {
    ifstream ifs("sales.bin", ios::binary);
    Sales s;
    float total = 0;

    while (ifs.read(reinterpret_cast<char*>(&s), sizeof(s))) {
        total = total + (s.qty * s.ppu);
    }
    ifs.close();

    cout << "\nTotal Revenue = " << total << endl;
    getch();
}

void productMenu() {
    char ch;
    while (1) {
        system("cls");
        cout << "1. Add new product" << endl;
        cout << "2. Display product" << endl;
        cout << "3. Modify product" << endl;
        cout << "4. Delete a product" << endl;
        cout << "5. Back" << endl;
        ch = getche();
        cout << endl;

        if (ch == '1') addProduct();
        else if (ch == '2') displayProducts();
        else if (ch == '3') modifyProduct();
        else if (ch == '4') deleteProduct();
        else if (ch == '5') break;
        else { cout << "Invalid option" << endl; getch(); }
    }
}

void purchaseMenu() {
    char ch;
    while (1) {
        system("cls");
        cout << "1. Purchase a product" << endl;
        cout << "2. Display all purchases" << endl;
        cout << "3. Back" << endl;
        ch = getche();
        cout << endl;

        if (ch == '1') purchaseProduct();
        else if (ch == '2') displayAllPurchases();
        else if (ch == '3') break;
        else { cout << "Invalid option" << endl; getch(); }
    }
}

void salesMenu() {
    char ch;
    while (1) {
        system("cls");
        cout << "1. Sell a product" << endl;
        cout << "2. Display sale transaction" << endl;
        cout << "3. Display all sales" << endl;
        cout << "4. Back" << endl;
        ch = getche();
        cout << endl;

        if (ch == '1') sellProduct();
        else if (ch == '2') displaySaleTransaction();
        else if (ch == '3') displayAllSales();
        else if (ch == '4') break;
        else { cout << "Invalid option" << endl; getch(); }
    }
}

int main() {
    char ch;
    while (1) {
        system("cls");
        cout << "1. Product" << endl;
        cout << "2. Purchase" << endl;
        cout << "3. Sales" << endl;
        cout << "4. Display Revenue" << endl;
        cout << "5. Exit" << endl;
        ch = getche();
        cout << endl;

        if (ch == '1') productMenu();
        else if (ch == '2') purchaseMenu();
        else if (ch == '3') salesMenu();
        else if (ch == '4') displayRevenue();
        else if (ch == '5') break;
        else { cout << "Invalid option" << endl; getch(); }
    }
    return 0;
}
