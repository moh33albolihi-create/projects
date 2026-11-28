#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <utility>
#include <cstdlib>
#include <iomanip>
#include <algorithm>
using namespace std;

struct Product {
    int id, branch, quantity;
    string name, category;
    double price;
    Product* next = nullptr;
};

struct Sale {
    int invoice, productId, branch, quantity;
    double unitPrice, discount, total;
};

struct Service {
    int ticket;
    string customer, serviceName;
    double price;
};

// Binary min-heap implemented manually using a vector.
class MinHeap {
    vector<pair<int, int>> a;
public:
    bool empty() const { return a.empty(); }
    pair<int, int> top() const { return a.front(); }
    void push(pair<int, int> value) {
        a.push_back(value);
        size_t i = a.size() - 1;
        while (i > 0) {
            size_t parent = (i - 1) / 2;
            if (a[parent] <= a[i]) break;
            swap(a[parent], a[i]);
            i = parent;
        }
    }
    void pop() {
        if (a.empty()) return;
        a[0] = a.back();
        a.pop_back();
        size_t i = 0;
        while (2 * i + 1 < a.size()) {
            size_t child = 2 * i + 1;
            if (child + 1 < a.size() && a[child + 1] < a[child]) ++child;
            if (a[i] <= a[child]) break;
            swap(a[i], a[child]);
            i = child;
        }
    }
};

class MisbahShop {
    Product* head = nullptr;
    unordered_map<int, Product*> index;
    vector<Sale> sales;
    vector<Service> services;
    int nextInvoice = 1, nextTicket = 1;

    void clearCin() {
        cin.clear();
        cin.ignore(10000, '\n');
    }

    string getLine(const string& msg) {
        string s;
        cout << msg;
        getline(cin, s);
        replace(s.begin(), s.end(), '|', ' ');
        return s;
    }

    int getInt(const string& msg) {
        int x;
        while (true) {
            cout << msg;
            if (cin >> x) {
                clearCin();
                return x;
            }
            if (cin.eof()) exit(0);
            cout << "Invalid input, try again.\n";
            clearCin();
        }
    }

    double getDouble(const string& msg) {
        double x;
        while (true) {
            cout << msg;
            if (cin >> x && x >= 0) {
                clearCin();
                return x;
            }
            if (cin.eof()) exit(0);
            cout << "Invalid amount.\n";
            clearCin();
        }
    }

    void printTableHeader() {
        cout << left << setw(7) << "ID"
             << setw(20) << "Name"
             << setw(15) << "Category"
             << setw(8) << "Branch"
             << setw(8) << "Qty"
             << "Price\n";
    }

    void printRow(Product* p) {
        cout << left << setw(7) << p->id
             << setw(20) << p->name.substr(0, 19)
             << setw(15) << p->category.substr(0, 14)
             << setw(8) << p->branch
             << setw(8) << p->quantity
             << fixed << setprecision(2) << p->price << " SAR\n";
    }

    void insertNode(Product* p) {
        p->next = head;
        head = p;
        index[p->id] = p;
    }

public:
    MisbahShop() {
        loadAll();
    }

    ~MisbahShop() {
        while (head) {
            Product* tmp = head->next;
            delete head;
            head = tmp;
        }
    }

    void loadAll() {
        ifstream f1("products.txt");
        string line;
        while (getline(f1, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string id, name, cat, branch, qty, price;
            if (getline(ss, id, '|') && getline(ss, name, '|') && getline(ss, cat, '|') &&
                getline(ss, branch, '|') && getline(ss, qty, '|') && getline(ss, price, '|')) {
                try {
                    int pid = stoi(id), br = stoi(branch), q = stoi(qty);
                    double pr = stod(price);
                    if (pid > 0 && br > 0 && q >= 0 && pr >= 0 && !index.count(pid)) {
                        insertNode(new Product{pid, br, q, name, cat, pr, nullptr});
                    }
                } catch (...) {}
            }
        }

        ifstream f2("sales.txt");
        while (getline(f2, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string a, b, c, d, e, f, g;
            if (getline(ss, a, '|') && getline(ss, b, '|') && getline(ss, c, '|') &&
                getline(ss, d, '|') && getline(ss, e, '|') && getline(ss, f, '|') && getline(ss, g, '|')) {
                try {
                    Sale s{stoi(a), stoi(b), stoi(c), stoi(d), stod(e), stod(f), stod(g)};
                    sales.push_back(s);
                    if (s.invoice >= nextInvoice) nextInvoice = s.invoice + 1;
                } catch (...) {}
            }
        }

        ifstream f3("maintenance.txt");
        while (getline(f3, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string a, b, c, d;
            if (getline(ss, a, '|') && getline(ss, b, '|') && getline(ss, c, '|') && getline(ss, d, '|')) {
                try {
                    Service srv{stoi(a), b, c, stod(d)};
                    services.push_back(srv);
                    if (srv.ticket >= nextTicket) nextTicket = srv.ticket + 1;
                } catch (...) {}
            }
        }
    }

    void saveAll() {
        ofstream f1("products.txt");
        for (Product* p = head; p != nullptr; p = p->next) {
            f1 << p->id << '|' << p->name << '|' << p->category << '|'
               << p->branch << '|' << p->quantity << '|' << p->price << '\n';
        }

        ofstream f2("sales.txt");
        for (auto& s : sales) {
            f2 << s.invoice << '|' << s.productId << '|' << s.branch << '|'
               << s.quantity << '|' << s.unitPrice << '|' << s.discount << '|' << s.total << '\n';
        }

        ofstream f3("maintenance.txt");
        for (auto& srv : services) {
            f3 << srv.ticket << '|' << srv.customer << '|' << srv.serviceName << '|' << srv.price << '\n';
        }

        cout << "Data saved.\n";
    }

    void addMisbah() {
        int id = getInt("Product ID: ");
        if (id <= 0 || index.count(id)) {
            cout << "Invalid or duplicate ID.\n";
            return;
        }
        string name = getLine("Misbah name: ");
        string cat = getLine("Category: ");
        int branch = getInt("Branch: ");
        int qty = getInt("Quantity: ");
        double price = getDouble("Price (SAR): ");
        if (branch <= 0 || qty < 0) {
            cout << "Check branch or quantity.\n";
            return;
        }
        insertNode(new Product{id, branch, qty, name, cat, price, nullptr});
        cout << "Added.\n";
    }

    void editMisbah() {
        int id = getInt("Product ID: ");
        if (!index.count(id)) {
            cout << "Product not found.\n";
            return;
        }
        Product* p = index[id];
        string name = getLine("New name: ");
        string category = getLine("New category: ");
        int branch = getInt("New branch: ");
        int quantity = getInt("New quantity: ");
        double price = getDouble("New price: ");
        if (branch <= 0 || quantity < 0) {
            cout << "Check branch or quantity.\n";
            return;
        }
        p->name = name; p->category = category;
        p->branch = branch; p->quantity = quantity; p->price = price;
        cout << "Updated.\n";
    }

    void deleteMisbah() {
        int id = getInt("Product ID: ");
        Product* cur = head;
        Product* prev = nullptr;
        while (cur && cur->id != id) {
            prev = cur;
            cur = cur->next;
        }
        if (!cur) {
            cout << "Not found.\n";
            return;
        }
        if (!prev) head = cur->next;
        else prev->next = cur->next;
        index.erase(id);
        delete cur;
        cout << "Deleted.\n";
    }

    void listInventory() {
        if (!head) {
            cout << "Inventory is empty.\n";
            return;
        }
        printTableHeader();
        for (Product* p = head; p; p = p->next) {
            printRow(p);
        }
    }

    void findById() {
        int id = getInt("Product ID: ");
        if (!index.count(id)) {
            cout << "Not found.\n";
            return;
        }
        printTableHeader();
        printRow(index[id]);
    }

    void sellItem() {
        int id = getInt("Product ID: ");
        if (!index.count(id)) {
            cout << "Not found.\n";
            return;
        }
        Product* p = index[id];
        int qty = getInt("Quantity: ");
        if (qty <= 0 || qty > p->quantity) {
            cout << "Bad quantity or not enough stock.\n";
            return;
        }
        double disc = getDouble("Discount (SAR): ");
        double sub = qty * p->price;
        if (disc > sub) {
            cout << "Discount more than price.\n";
            return;
        }

        Sale s{nextInvoice++, id, p->branch, qty, p->price, disc, sub - disc};
        p->quantity -= qty;
        sales.push_back(s);

        cout << "\n--- Invoice #" << s.invoice << " ---\n"
             << "Item: " << p->name << "\n"
             << "Branch: " << s.branch << "\n"
             << "Qty: " << qty << "\n"
             << "Subtotal: " << sub << " SAR\n"
             << "Discount: " << disc << " SAR\n"
             << "Total: " << s.total << " SAR\n";
    }

    void maintenanceTicket() {
        cout << "\n1. Karkousha (10 SAR)\n"
             << "2. Tamleekah (15 SAR)\n"
             << "3. Necklace (custom)\n"
             << "4. String replacement (custom)\n";
        int op = getInt("Choice: ");
        string srvName;
        double pr = 0;

        if (op == 1) { srvName = "Karkousha"; pr = 10; }
        else if (op == 2) { srvName = "Tamleekah"; pr = 15; }
        else if (op == 3) { srvName = "Necklace"; pr = getDouble("Price: "); }
        else if (op == 4) { srvName = "String replacement"; pr = getDouble("Price: "); }
        else { cout << "Wrong option.\n"; return; }

        string cust = getLine("Customer name/phone: ");
        Service srv{nextTicket++, cust, srvName, pr};
        services.push_back(srv);
        cout << "Ticket #" << srv.ticket << " created (" << pr << " SAR).\n";
    }

    void lowStockList() {
        // min heap to see lowest stock first
        MinHeap pq;
        for (Product* p = head; p; p = p->next) {
            pq.push({p->quantity, p->id});
        }
        cout << "\n--- Low Stock ---\n";
        printTableHeader();
        int c = 0;
        while (!pq.empty() && c < 10) {
            auto item = pq.top();
            pq.pop();
            printRow(index[item.second]);
            c++;
        }
    }

    void salesReport() {
        double sRev = 0, mRev = 0;
        int units = 0;
        for (auto& s : sales) {
            sRev += s.total;
            units += s.quantity;
        }
        for (auto& srv : services) {
            mRev += srv.price;
        }
        cout << fixed << setprecision(2)
             << "\nInvoices: " << sales.size()
             << "\nUnits sold: " << units
             << "\nSales total: " << sRev << " SAR"
             << "\nMaintenance tickets: " << services.size()
             << "\nMaintenance total: " << mRev << " SAR"
             << "\nOverall total: " << (sRev + mRev) << " SAR\n";
    }

    void menu() {
        while (true) {
            cout << "\n=== Saleh Misbah System ===\n"
                 << "1. Add misbah\n"
                 << "2. Edit misbah\n"
                 << "3. Delete misbah\n"
                 << "4. Show inventory\n"
                 << "5. Search by ID\n"
                 << "6. Sell item\n"
                 << "7. Maintenance ticket\n"
                 << "8. Low stock\n"
                 << "9. Report\n"
                 << "10. Save\n"
                 << "0. Save & Exit\n";
            int ch = getInt("Select: ");
            if (ch == 1) addMisbah();
            else if (ch == 2) editMisbah();
            else if (ch == 3) deleteMisbah();
            else if (ch == 4) listInventory();
            else if (ch == 5) findById();
            else if (ch == 6) sellItem();
            else if (ch == 7) maintenanceTicket();
            else if (ch == 8) lowStockList();
            else if (ch == 9) salesReport();
            else if (ch == 10) saveAll();
            else if (ch == 0) { saveAll(); break; }
            else cout << "Invalid choice.\n";
        }
    }
};

int main() {
    MisbahShop app;
    app.menu();
    return 0;
}
