#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <memory>
using namespace std;

class Entity {
public:
    virtual ~Entity() = default;


    virtual void displayInfo() const = 0;
};

class Date {
    int day, month, year;
public:
    Date() : day(1), month(1), year(2025) {}
    Date(int d, int m, int y) : day(d), month(m), year(y) {}

    int getDay()   const { return day; }
    int getMonth() const { return month; }
    int getYear()  const { return year; }

    bool inRange(const Date& from, const Date& to) const {
        auto toInt = [](const Date& d) {
            return d.year * 10000 + d.month * 100 + d.day;
            };
        return toInt(*this) >= toInt(from) && toInt(*this) <= toInt(to);
    }

    string str() const {
        return to_string(day) + "." + to_string(month) + "." + to_string(year);
    }
};

class Product : public Entity {
    int    id;
    string name, category, supplier;
    double price;
    int    qtyWarehouse, qtyFloor;
    bool   active;

public:
    Product() : id(0), price(0), qtyWarehouse(0), qtyFloor(0), active(true) {}
    Product(int id, string name, string category, string supplier,
        double price, int qtyW, int qtyF, bool active)
        : id(id), name(move(name)), category(move(category)),
        supplier(move(supplier)), price(price),
        qtyWarehouse(qtyW), qtyFloor(qtyF), active(active) {
    }

    int    getId()           const { return id; }
    string getName()         const { return name; }
    string getCategory()     const { return category; }
    string getSupplier()     const { return supplier; }
    double getPrice()        const { return price; }
    int    getQtyWarehouse() const { return qtyWarehouse; }
    int    getQtyFloor()     const { return qtyFloor; }
    bool   isActive()        const { return active; }

    void setName(const string& v) { name = v; }
    void setCategory(const string& v) { category = v; }
    void setSupplier(const string& v) { supplier = v; }
    void setPrice(double v) { price = v; }
    void setQtyWarehouse(int v) { qtyWarehouse = v; }
    void setQtyFloor(int v) { qtyFloor = v; }
    void setActive(bool v) { active = v; }

    int totalQty() const { return qtyWarehouse + qtyFloor; }

    void displayInfo() const override {
        printf("%-3d| %-22s| %-7d| %-5d| %d\n",
            id, name.c_str(), qtyWarehouse, qtyFloor, totalQty());
    }

        return to_string(id) + "," + name + "," + category + "," + supplier
            + "," + to_string(price) + "," + to_string(qtyWarehouse)
            + "," + to_string(qtyFloor) + "," + to_string(active);
    }
};

class Employee : public Entity {
    int    id, managerId;
    string name, role;

public:
    Employee() : id(0), managerId(0) {}
    Employee(int id, string name, string role, int managerId)
        : id(id), name(move(name)), role(move(role)), managerId(managerId) {
    }

    int    getId()        const { return id; }
    string getName()      const { return name; }
    string getRole()      const { return role; }
    int    getManagerId() const { return managerId; }

    void displayInfo() const override {
        printf("%-3d %-18s роль: %-8s\n", id, name.c_str(), role.c_str());
    }
};


class Area : public Entity {
    string name, type;
    double sqMeters;

public:
    Area() : sqMeters(0) {}
    Area(string name, string type, double sq)
        : name(move(name)), type(move(type)), sqMeters(sq) {
    }

    string getName()     const { return name; }
    string getType()     const { return type; }
    double getSqMeters() const { return sqMeters; }

    void displayInfo() const override {
        printf("%-20s тип: %-10s площа: %.1f м²\n",
            name.c_str(), type.c_str(), sqMeters);
    }
};


class Operation : public Entity {
    Date   date;
    string type;
    int    productId, qty, employeeId;
    double totalCost;
    string reason;

public:
    Operation() : productId(0), qty(0), employeeId(0), totalCost(0) {}
    Operation(Date date, string type, int productId,
        int qty, int employeeId, double totalCost, string reason)
        : date(date), type(move(type)), productId(productId),
        qty(qty), employeeId(employeeId),
        totalCost(totalCost), reason(move(reason)) {
    }

    Date   getDate()       const { return date; }
    string getType()       const { return type; }
    int    getProductId()  const { return productId; }
    int    getQty()        const { return qty; }
    int    getEmployeeId() const { return employeeId; }
    double getTotalCost()  const { return totalCost; }
    string getReason()     const { return reason; }

    void displayInfo() const override {
        printf("%s | тип: %-10s | productId: %d | qty: %d\n",
            date.str().c_str(), type.c_str(), productId, qty);
    }
};

class Store {
    vector<Product>   products;
    vector<Operation> operations;
    vector<Employee>  employees;
    vector<Area>      areas;

    const string DB_FILE = "products.csv";

    Product* findProduct(int id) {
        for (auto& p : products)  if (p.getId() == id)  return &p;
        return nullptr;
    }
    Employee* findEmployee(int id) {
        for (auto& e : employees) if (e.getId() == id)  return &e;
        return nullptr;
    }

    int nextProductId() const {
        int mx = 0;
        for (auto& p : products) if (p.getId() > mx) mx = p.getId();
        return mx + 1;
    }

    void saveProducts() {
        ofstream f(DB_FILE);
        for (auto& p : products) f << p.toCsv() << "\n";
    }

    void loadProducts() {
        ifstream f(DB_FILE);
        if (!f.is_open()) return;
        products.clear();
        string line;
        while (getline(f, line)) {
            if (line.empty()) continue;
            int commas = 0;
            for (char c : line) if (c == ',') commas++;
            if (commas != 7) continue;
            istringstream ss(line);
            string tok;
            int id, qW, qF; bool act; double pr;
            string nm, cat, sup;
            getline(ss, tok, ',');  if (tok.empty()) continue; id = stoi(tok);
            getline(ss, nm, ','); if (nm.empty())  continue;
            getline(ss, cat, ',');
            getline(ss, sup, ',');
            getline(ss, tok, ','); if (tok.empty()) continue; pr = stod(tok);
            getline(ss, tok, ','); if (tok.empty()) continue; qW = stoi(tok);
            getline(ss, tok, ','); if (tok.empty()) continue; qF = stoi(tok);
            getline(ss, tok, ','); if (tok.empty()) continue; act = stoi(tok);
            products.emplace_back(id, nm, cat, sup, pr, qW, qF, act);
        }
    }

public:
    void init() {
        loadProducts();
        if (products.empty()) {
            products = {
                {1,"Молоко 1л",        "Молочні",      "АгроФерм",  28.5, 50,20,true},
                {2,"Хліб білий",       "Хлібобулочні", "Колос",     18.0, 30,15,true},
                {3,"Сир твердий",      "Молочні",      "АгроФерм", 180.0, 20, 8,true},
                {4,"Ковбаса варена",   "М'ясні",       "МʼясКом",   95.0, 15, 5,true},
                {5,"Сік апельсиновий", "Напої",        "FreshDrink",45.0, 25,10,true},
                {6,"Йогурт",           "Молочні",      "АгроФерм",  22.0,  0, 0,false},
            };
            saveProducts();
        }

        employees = {
            {1,"Іваненко О.","admin",  0},
            {2,"Петренко С.","manager",1},
            {3,"Коваль В.",  "seller", 2},
            {4,"Мельник Т.", "cashier",2},
            {5,"Бондар Р.",  "seller", 2},
            {6,"Шевченко Н.","cashier",1},
        };

        areas = {
            {"Склад №1",       "warehouse",120.0},
            {"Склад №2",       "warehouse", 80.0},
            {"Торговий зал А", "floor",    200.0},
            {"Торговий зал Б", "floor",    150.0},
        };

        operations = {
            {Date{1,1,2025}, "supply",  1,100,1,2850.0,""},
            {Date{5,1,2025}, "supply",  2, 60,1,1080.0,""},
            {Date{10,1,2025},"sale",    1, 10,3,   0,  ""},
            {Date{10,1,2025},"sale",    2,  8,4,   0,  ""},
            {Date{15,1,2025},"writeoff",3,  2,2,   0,  "прострочено"},
            {Date{20,1,2025},"sale",    1, 15,5,   0,  ""},
            {Date{25,1,2025},"supply",  4, 30,2,2850.0,""},
            {Date{1,2,2025}, "sale",    4,  5,3,   0,  ""},
            {Date{5,2,2025}, "writeoff",2,  3,2,   0,  "псування"},
            {Date{10,2,2025},"sale",    5, 12,4,   0,  ""},
            {Date{15,2,2025},"new",     5,  0,1,   0,  ""},
            {Date{20,2,2025},"removed", 6,  0,1,   0,  ""},
            {Date{1,3,2025}, "supply",  1, 80,1,2280.0,""},
            {Date{5,3,2025}, "sale",    3,  4,5,   0,  ""},
        };
    }

    void reportStock() {
        cout << "\n--- Залишки товарів ---\n";
        printf("%-3s| %-22s| %-7s| %-5s| %s\n", "ID", "Назва", "Склад", "Зал", "Всього");
        cout << string(55, '-') << "\n";
        for (auto& p : products) {
            if (!p.isActive()) continue;
            p.displayInfo();
        }
    }

    void reportSupplies(const Date& from, const Date& to) {
        cout << "\n--- Надходження з " << from.str() << " по " << to.str() << " ---\n";
        double total = 0;
        for (auto& op : operations) {
            if (op.getType() != "supply" || !op.getDate().inRange(from, to)) continue;
            auto* p = findProduct(op.getProductId());
            auto* e = findEmployee(op.getEmployeeId());
            if (!p || !e) continue;
            printf("%s | %-22s | %-12s | %3d шт | %.2f грн\n",
                op.getDate().str().c_str(), p->getName().c_str(),
                p->getSupplier().c_str(), op.getQty(), op.getTotalCost());
            total += op.getTotalCost();
        }
        printf("Загальна вартість: %.2f грн\n", total);
    }

    void reportStaff() {
        cout << "\n--- Структура персоналу ---\n";
        for (auto& e : employees) {
            string boss = "—";
            if (e.getManagerId()) {
                auto* m = findEmployee(e.getManagerId());
                if (m) boss = m->getName();
            }
            e.displayInfo();
            printf("    підпорядкований: %s\n", boss.c_str());
        }
    }

    void reportInfrastructure() {
        cout << "\n--- Інфраструктура магазину ---\n";
        double wTotal = 0, fTotal = 0;
        for (auto& a : areas) {
            a.displayInfo();
            if (a.getType() == "warehouse") wTotal += a.getSqMeters();
            else                             fTotal += a.getSqMeters();
        }
        printf("Загальна площа складів: %.1f м²,  торгових залів: %.1f м²\n",
            wTotal, fTotal);
    }

    void reportDistribution() {
        cout << "\n--- Розподіл товарів ---\n";
        printf("%-22s | Склад | Зал\n", "Товар");
        cout << string(40, '-') << "\n";
        for (auto& p : products) {
            if (!p.isActive()) continue;
            printf("%-22s | %-5d | %d\n",
                p.getName().c_str(), p.getQtyWarehouse(), p.getQtyFloor());
        }
    }

    void reportSales(const Date& from, const Date& to) {
        cout << "\n--- Продажі з " << from.str() << " по " << to.str() << " ---\n";
        double revenue = 0;
        for (auto& op : operations) {
            if (op.getType() != "sale" || !op.getDate().inRange(from, to)) continue;
            auto* p = findProduct(op.getProductId());
            auto* e = findEmployee(op.getEmployeeId());
            if (!p || !e) continue;
            double sum = p->getPrice() * op.getQty();
            printf("%s | %-22s | %3d шт | %.2f грн | %s\n",
                op.getDate().str().c_str(), p->getName().c_str(),
                op.getQty(), sum, e->getName().c_str());
            revenue += sum;
        }
        printf("Загальний виторг: %.2f грн\n", revenue);
    }

    void reportWriteoffs(const Date& from, const Date& to) {
        cout << "\n--- Списання з " << from.str() << " по " << to.str() << " ---\n";
        int totalQty = 0;
        for (auto& op : operations) {
            if (op.getType() != "writeoff" || !op.getDate().inRange(from, to)) continue;
            auto* p = findProduct(op.getProductId());
            auto* e = findEmployee(op.getEmployeeId());
            if (!p || !e) continue;
            printf("%s | %-22s | %d шт | причина: %s | відп.: %s\n",
                op.getDate().str().c_str(), p->getName().c_str(),
                op.getQty(), op.getReason().c_str(), e->getName().c_str());
            totalQty += op.getQty();
        }
        printf("Всього списано: %d шт\n", totalQty);
    }

    void reportAssortment(const Date& from, const Date& to) {
        cout << "\n--- Оновлення асортименту з " << from.str()
            << " по " << to.str() << " ---\n";
        cout << "Нові товари:\n";
        for (auto& op : operations) {
            if (op.getType() != "new" || !op.getDate().inRange(from, to)) continue;
            auto* p = findProduct(op.getProductId());
            if (p) printf("  %s | %s | %.2f грн\n",
                op.getDate().str().c_str(),
                p->getName().c_str(), p->getPrice());
        }
        cout << "Вилучені товари:\n";
        for (auto& op : operations) {
            if (op.getType() != "removed" || !op.getDate().inRange(from, to)) continue;
            auto* p = findProduct(op.getProductId());
            if (p) printf("  %s | %s\n",
                op.getDate().str().c_str(), p->getName().c_str());
        }
    }

    void reportSubordinates(int managerId) {
        auto* boss = findEmployee(managerId);
        if (!boss) { cout << "Керівника не знайдено.\n"; return; }
        cout << "\n--- Підлеглі: " << boss->getName() << " ---\n";
        bool found = false;
        for (auto& e : employees) {
            if (e.getManagerId() == managerId) {
                printf("  %-3d %-18s роль: %s\n",
                    e.getId(), e.getName().c_str(), e.getRole().c_str());
                found = true;
            }
        }
        if (!found) cout << "  Підлеглих немає.\n";
    }

    void reportEmployeeHistory(int empId, const Date& from, const Date& to) {
        auto* emp = findEmployee(empId);
        if (!emp) { cout << "Працівника не знайдено.\n"; return; }
        cout << "\n--- Операції: " << emp->getName()
            << " з " << from.str() << " по " << to.str() << " ---\n";
        bool found = false;
        for (auto& op : operations) {
            if (op.getEmployeeId() != empId || !op.getDate().inRange(from, to)) continue;
            auto* p = findProduct(op.getProductId());
            printf("%s | %-10s | %-22s | %d шт\n",
                op.getDate().str().c_str(), op.getType().c_str(),
                (p ? p->getName().c_str() : "?"), op.getQty());
            found = true;
        }
        if (!found) cout << "  Операцій не знайдено.\n";
    }

    void addProduct() {
        Product p;
        int newId = nextProductId();
        cin.ignore();
        string nm, cat, sup; double pr; int qW, qF;
        cout << "Назва: ";        getline(cin, nm);
        cout << "Категорія: ";    getline(cin, cat);
        cout << "Постачальник: "; getline(cin, sup);
        cout << "Ціна: ";         cin >> pr;
        cout << "К-сть на складі: "; cin >> qW;
        cout << "К-сть у залі: ";    cin >> qF;
        products.emplace_back(newId, nm, cat, sup, pr, qW, qF, true);
        saveProducts();
        cout << "Товар додано з id=" << newId << "\n";
    }

    void removeProduct() {
        int id;
        cout << "ID товару для видалення: "; cin >> id;
        for (auto it = products.begin(); it != products.end(); ++it) {
            if (it->getId() == id) {
                products.erase(it);
                saveProducts();
                cout << "Товар видалено.\n";
                return;
            }
        }
        cout << "Товар не знайдено.\n";
    }
};

class Menu {
protected:
    Store& store;
    Date   all1{ 1,1,2025 }, allE{ 31,12,2025 };
    Date   feb1{ 1,2,2025 }, feb28{ 28,2,2025 };

public:
    explicit Menu(Store& s) : store(s) {}
    virtual ~Menu() = default;

    virtual void showMenu()            const = 0;
    virtual bool handleChoice(int ch) = 0;

    void run() {
        int choice = -1;
        while (choice != 0) {
            showMenu();       
            cin >> choice;
            if (!handleChoice(choice))  
                cout << "Невірний вибір.\n";
        }
    }
};

class UserMenu : public Menu {
public:
    explicit UserMenu(Store& s) : Menu(s) {}

    void showMenu() const override {
        cout << "\n===== МЕНЮ (Користувач) =====\n"
            << " 1. Залишки товарів\n"
            << " 4. Інфраструктура\n"
            << " 5. Розподіл (склад/зал)\n"
            << " 8. Поточний асортимент\n"
            << " 0. Вийти з облікового запису\n"
            << "==============================\n"
            << "Вибір: ";
    }

    bool handleChoice(int ch) override {
        switch (ch) {
        case 1: store.reportStock();                          return true;
        case 4: store.reportInfrastructure();                 return true;
        case 5: store.reportDistribution();                   return true;
        case 8: store.reportAssortment(all1, allE);           return true;
        case 0: cout << "Вихід з облікового запису.\n";       return true;
        default:
            cout << "Помилка: Доступ заблоковано. "
                "Ця функція доступна лише Адміністратору!\n";
            return true;
        }
    }
};

class AdminMenu : public Menu {
public:
    explicit AdminMenu(Store& s) : Menu(s) {}

    void showMenu() const override {
        cout << "\n========= МЕНЮ (Адмін) =========\n"
            << " 1.  Залишки товарів\n"
            << " 2.  Постачання (весь рік)\n"
            << " 3.  Структура персоналу\n"
            << " 4.  Інфраструктура\n"
            << " 5.  Розподіл (склад/зал)\n"
            << " 6.  Продажі (весь рік)\n"
            << " 7.  Списання (лютий)\n"
            << " 8.  Оновлення асортименту\n"
            << " 9.  Підлеглі (id=2)\n"
            << " 10. Операції працівника (id=3)\n"
            << " 11. Додати товар\n"
            << " 12. Видалити товар\n"
            << " 0.  Вийти з облікового запису\n"
            << "=================================\n"
            << "Вибір: ";
    }

    bool handleChoice(int ch) override {
        switch (ch) {
        case 1:  store.reportStock();                              return true;
        case 2:  store.reportSupplies(all1, allE);                 return true;
        case 3:  store.reportStaff();                              return true;
        case 4:  store.reportInfrastructure();                     return true;
        case 5:  store.reportDistribution();                       return true;
        case 6:  store.reportSales(all1, allE);                    return true;
        case 7:  store.reportWriteoffs(feb1, feb28);               return true;
        case 8:  store.reportAssortment(all1, allE);               return true;
        case 9:  store.reportSubordinates(2);                      return true;
        case 10: store.reportEmployeeHistory(3, all1, allE);       return true;
        case 11: store.addProduct();                               return true;
        case 12: store.removeProduct();                            return true;
        case 0:  cout << "Вихід з облікового запису.\n";           return true;
        default: return false;
        }
    }
};

int main() {
    Store store;
    store.init();

    const string ADMIN_PASSWORD = "illia2008";
    int roleChoice = -1;

    while (roleChoice != 0) {
        cout << "\n====== ВИБІР РОЛІ ======\n"
            << " 1. Увійти як Користувач\n"
            << " 2. Увійти як Адміністратор\n"
            << " 0. Вихід з програми\n"
            << "========================\n"
            << "Вибір: ";
        cin >> roleChoice;

        if (roleChoice == 0) { cout << "До побачення!\n"; break; }

        if (roleChoice == 2) {
            string pwd;
            cout << "Введіть пароль: "; cin >> pwd;
            if (pwd != ADMIN_PASSWORD) { cout << "Невірний пароль!\n"; continue; }
        }
        else if (roleChoice != 1) {
            cout << "Невірний вибір.\n"; continue;
        }
        unique_ptr<Menu> menu;
        if (roleChoice == 2) {
            cout << "Вхід успішний! Режим: Адміністратор\n";
            menu = make_unique<AdminMenu>(store);
        }
        else {
            cout << "Вхід успішний! Режим: Користувач\n";
            menu = make_unique<UserMenu>(store);
        }

        menu->run();
    }
    return 0;
}