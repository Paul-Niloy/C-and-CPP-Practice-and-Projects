#include <bits/stdc++.h>
using namespace std;

int safeIntInput() {
    int x;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter a number: "; }
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
    return x; }
double safeDoubleInput() {
    double x;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter a number: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x; }
string safeStringInput(const string &msg) {
    string s;
    cout << msg;
    getline(cin, s);
    while (s.find_first_not_of(" \t\r\n") == string::npos) {
        cout << "Input cannot be empty. Try again: ";
        getline(cin, s);
    }
    return s; }

vector<pair<string, int>> foodMenu = {
    {"Burger",      150},
    {"Pizza",       300},
    {"Pasta",       200},
    {"Sandwich",    120},
    {"Juice",        80},
    {"Cold Coffee", 100},
    {"Hot Coffee",  100}
};

struct Rider {
    string id, name;
    int    distance;
    double rating;
    int    success, cancel;
    double score;
    bool   available = true;
};
struct Customer {
    string id, name, location;
};
struct Order {
    string id;
    string customerID;
    string food;
    string location;
    int    totalCost;
};
vector<Rider>   riders;
vector<Customer> customers;
queue<Order>    orderQueue;
vector<string>  history;

int riderCount    = 1; 
int customerCount = 1; 
int orderCount    = 1; 

string generateID(char type, int count) {
    string num = to_string(count);
    return string(1, type) + string(3 - num.length(), '0') + num;
}


double calculateScore(Rider r) {
    return (r.rating * 2.0) + (10.0 - r.distance) + r.success - r.cancel;
}

bool sortByScore(Rider a, Rider b) {
    return a.score > b.score;
}


void loadCustomers() {
    ifstream file("customers.txt");
    if (!file.is_open()) return;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Customer c;
        getline(ss, c.id,       ',');
        getline(ss, c.name,     ',');
        getline(ss, c.location, ',');
        customers.push_back(c);
        customerCount++;
    }
}

void loadRiders() {
    ifstream file("riders.txt");
    if (!file.is_open()) return;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Rider r;
        getline(ss, r.id,   ',');
        getline(ss, r.name, ',');
        ss >> r.distance; ss.ignore();
        ss >> r.rating;   ss.ignore();
        ss >> r.success;  ss.ignore();
        ss >> r.cancel;
        r.score     = calculateScore(r);
        r.available = true;
        riders.push_back(r);
        riderCount++;
    }
}

void loadHistory() {
    ifstream file("history.txt");
    if (!file.is_open()) return;
    string line;
    while (getline(file, line))
        if (!line.empty()) history.push_back(line);
}


void saveCustomer(Customer c) {
    ofstream file("customers.txt", ios::app);
    file << c.id << "," << c.name << "," << c.location << "\n";
}

void saveRider(Rider r) {
    ofstream file("riders.txt", ios::app);
    file << r.id   << "," << r.name     << ","
         << r.distance << "," << r.rating << ","
         << r.success  << "," << r.cancel << "\n";
}

void saveOrder(Order o) {
    ofstream file("orders.txt", ios::app);
    file << o.id         << "," << o.customerID << ","
         << o.food       << "," << o.location   << ","
         << o.totalCost  << "\n";
}

void saveHistory(string record) {
    ofstream file("history.txt", ios::app);
    file << record << "\n";
}


void showFoodMenu() {
    cout << "\n--- FOOD MENU ---\n";
    for (int i = 0; i < (int)foodMenu.size(); i++)
        cout << i << ". " << foodMenu[i].first
             << " - " << foodMenu[i].second << " TK\n";
}


void addCustomer() {
    Customer c;
    c.id = generateID('C', customerCount++);
    cout << "\nCustomer ID: " << c.id << "\n";

    c.name     = safeStringInput("Name: ");
    c.location = safeStringInput("Location: ");

    customers.push_back(c);
    saveCustomer(c);
    cout << "Customer added successfully!\n";
}


void addRider() {
    Rider r;
    r.id = generateID('R', riderCount++);
    cout << "\nRider ID: " << r.id << "\n";

    r.name = safeStringInput("Name: ");

    while (true) {
        cout << "Distance (>=0): ";
        r.distance = safeIntInput();
        if (r.distance >= 0) break;
        cout << "Invalid! Distance must be >= 0.\n";
    }

    while (true) {
        cout << "Rating (0-5): ";
        r.rating = safeDoubleInput();
        if (r.rating >= 0 && r.rating <= 5) break;
        cout << "Invalid! Rating must be between 0 and 5.\n";
    }

    while (true) {
        cout << "Successful Deliveries (>=0): ";
        r.success = safeIntInput();
        if (r.success >= 0) break;
        cout << "Invalid!\n";
    }

    while (true) {
        cout << "Cancelled Deliveries (>=0): ";
        r.cancel = safeIntInput();
        if (r.cancel >= 0) break;
        cout << "Invalid!\n";
    }

    r.score = calculateScore(r);
    riders.push_back(r);
    saveRider(r);
    cout << "Rider added successfully!\n";
}


void placeOrder() {
    if (customers.empty()) {
        cout << "No customers registered!\n";
        return;
    }
    Order o;
    o.id = generateID('O', orderCount++);
    cout << "\nOrder ID: " << o.id << "\n";

    cout << "Select Customer:\n";
    for (int i = 0; i < (int)customers.size(); i++)
        cout << i << ". [" << customers[i].id << "] " << customers[i].name << "\n";
    int idx;
    while (true) {
        cout << "Enter customer index: ";
        idx = safeIntInput();
        if (idx >= 0 && idx < (int)customers.size()) break;
        cout << "Invalid index!\n";
    }
    o.customerID = customers[idx].id;
    int    total = 0;
    string food  = "";
    while (true) {
        showFoodMenu();
        cout << "Select item (-1 to finish): ";
        int ch = safeIntInput();
        if (ch == -1) break;
        if (ch < 0 || ch >= (int)foodMenu.size()) {
            cout << "Invalid choice!\n";
            continue;
        }
        food  += foodMenu[ch].first + " + ";
        total += foodMenu[ch].second;
    }
    if (food.empty()) {
        cout << "No items selected. Order cancelled.\n";
        orderCount--;
        return;
    }
    food = food.substr(0, food.length() - 3); 
    o.location  = safeStringInput("Delivery Location: ");
    o.food      = food;
    o.totalCost = total;
    orderQueue.push(o);
    saveOrder(o);
    cout << "Order placed! Total Bill: " << total << " TK\n";
}


void modifyOrder() {
    if (orderQueue.empty()) {
        cout << "No pending orders to modify!\n";
        return;
    }
vector<Order> temp;
    while (!orderQueue.empty()) {
        temp.push_back(orderQueue.front());
        orderQueue.pop();
    }
cout << "\n--- PENDING ORDERS ---\n";
    for (int i = 0; i < (int)temp.size(); i++)
        cout << i << ". [" << temp[i].id << "] "
             << "Food: "     << temp[i].food
             << " | Loc: "   << temp[i].location
             << " | Total: " << temp[i].totalCost << " TK\n";
    int idx;
    while (true) {
        cout << "Select order index to modify (-1 to cancel): ";
        idx = safeIntInput();
        if (idx == -1) {
            for (auto &o : temp) orderQueue.push(o);
            cout << "Modification cancelled.\n";
            return;
        }
        if (idx >= 0 && idx < (int)temp.size()) break;
        cout << "Invalid index!\n";
    }
    Order &o = temp[idx];
    cout << "\nModifying Order [" << o.id << "]\n";
    cout << "Current Food    : " << o.food      << "\n";
    cout << "Current Location: " << o.location  << "\n";
    cout << "Current Total   : " << o.totalCost << " TK\n";
    cout << "\nWhat to modify?\n";
    cout << "1. Food items only\n";
    cout << "2. Delivery location only\n";
    cout << "3. Both food and location\n";
    cout << "4. Cancel\n";
    cout << "Choice: ";
    int choice = safeIntInput();
    if (choice == 4 || choice < 1 || choice > 3) {
        for (auto &ord : temp) orderQueue.push(ord);
        cout << "No changes made.\n";
        return;
    }

    if (choice == 1 || choice == 3) {
        int    total = 0;
        string food  = "";
        cout << "Select new food items:\n";
        while (true) {
            showFoodMenu();
            cout << "Select item (-1 to finish): ";
            int ch = safeIntInput();
            if (ch == -1) break;
            if (ch < 0 || ch >= (int)foodMenu.size()) {
                cout << "Invalid choice!\n";
                continue;
            }
            food  += foodMenu[ch].first + " + ";
            total += foodMenu[ch].second;
        }
        if (!food.empty()) {
            food       = food.substr(0, food.length() - 3);
            o.food     = food;
            o.totalCost = total;
            cout << "Food updated! New Total: " << total << " TK\n";
        } else {
            cout << "No items selected. Food unchanged.\n";
        }
    }
    if (choice == 2 || choice == 3) {
        o.location = safeStringInput("Enter new delivery location: ");
        cout << "Location updated!\n";
    }
   for (auto &ord : temp) orderQueue.push(ord);
    cout << "\nOrder [" << o.id << "] updated successfully!\n";
    cout << "Updated Food    : " << o.food      << "\n";
    cout << "Updated Location: " << o.location  << "\n";
    cout << "Updated Total   : " << o.totalCost << " TK\n";
}


void processOrder() {
    if (orderQueue.empty()) {
        cout << "No pending orders!\n";
        return; }
   vector<Rider> available;
    for (auto &r : riders)
        if (r.available) {
            Rider copy  = r;
            copy.score  = calculateScore(r);
            available.push_back(copy);
        }
    if (available.empty()) {
        cout << "No available riders!\n";
        return;
    }
    sort(available.begin(), available.end(), sortByScore);
    Rider best = available[0];
    for (auto &r : riders)
        if (r.id == best.id) {
            r.available = false;
            r.success++; 
            break;
        }
    Order o = orderQueue.front();
    orderQueue.pop();
    cout << "\n--- ORDER ASSIGNED ---\n";
    cout << "Order ID  : " << o.id        << "\n";
    cout << "Food      : " << o.food      << "\n";
    cout << "Location  : " << o.location  << "\n";
    cout << "Total     : " << o.totalCost << " TK\n";
    cout << "Rider     : [" << best.id << "] " << best.name << "\n";
    cout << "Rider Score: "  << best.score     << "\n";
   string record = o.id + " | " + best.id + " | " + best.name +
                    " | " + o.food + " | " + to_string(o.totalCost) + " TK";
    history.push_back(record);
    saveHistory(record);
}


void showCustomers() {
    if (customers.empty()) { cout << "No customers found.\n"; return; }
    cout << "\n--- CUSTOMERS ---\n";
    for (auto &c : customers)
        cout << c.id << " | " << c.name << " | " << c.location << "\n";
}
void showRiders() {
    if (riders.empty()) { cout << "No riders found.\n"; return; }
    cout << "\n--- RIDERS ---\n";
    for (auto &r : riders)
        cout << r.id << " | " << r.name
             << " | Rating: "    << r.rating
             << " | Score: "     << r.score
             << " | Available: " << (r.available ? "Yes" : "No") << "\n";
}
void showHistory() {
    if (history.empty()) { cout << "No history found.\n"; return; }
    cout << "\n--- ORDER HISTORY ---\n";
    for (auto &h : history)
        cout << h << "\n";
}

void completeDelivery() {
    bool hasBusyRider = false;
    cout << "\n--- BUSY RIDERS (ON DELIVERY) ---\n";
    for (int i = 0; i < (int)riders.size(); i++) {
        if (!riders[i].available) {
            cout << i << ". [" << riders[i].id << "] " << riders[i].name << "\n";
            hasBusyRider = true;
        }
    }
    if (!hasBusyRider) {
        cout << "No riders are currently out for delivery!\n";
        return;
    }
    int idx;
    while (true) {
        cout << "Select rider index who completed the delivery (-1 to cancel): ";
        idx = safeIntInput();

        if (idx == -1) {
            cout << "Cancelled.\n";
            return;
        }
        if (idx >= 0 && idx < (int)riders.size() && !riders[idx].available) {
            riders[idx].available = true;
            cout << "Rider [" << riders[idx].id << "] has completed the delivery and is now available!\n";
            break;
        } else {
            cout << "Invalid index or the rider is already available!\n";
        }
    }
}


int main() {
    loadCustomers();
    loadRiders();
    loadHistory();
    while (true) {
        cout << "\n===== FOOD DELIVERY SYSTEM =====\n";
        cout << "1. Add Customer\n";
        cout << "2. Add Rider\n";
        cout << "3. Place Order\n";
        cout << "4. Modify Order\n";
        cout << "5. Process Order\n";
        cout << "6. Show Customers\n";
        cout << "7. Show Riders\n";
        cout << "8. Show History\n";
        cout << "9. Complete Delivery (Free up Rider)\n";
        cout << "10. Exit\n";
        cout << "Choice: ";
        int ch = safeIntInput();
        switch (ch) {
            case 1: addCustomer();      break;
            case 2: addRider();         break;
            case 3: placeOrder();       break;
            case 4: modifyOrder();      break;
            case 5: processOrder();     break;
            case 6: showCustomers();    break;
            case 7: showRiders();       break;
            case 8: showHistory();      break;
            case 9: completeDelivery(); break;
            case 10: cout << "Goodbye!\n"; return 0;
            default: cout << "Invalid choice!\n";
        }
    }
}
