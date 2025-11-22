#include <bits/stdc++.h>
using namespace std;

struct Patient {
    int id;
    string name;
    int age;
    string gender;
    string diagnosis;
    int severity; 
    double billingAmount;
    Patient() = default;
    Patient(int _id, string _name, int _age, string _gender,
            string _diagnosis, int _severity, double _billing)
        : id(_id), name(move(_name)), age(_age), gender(move(_gender)),
          diagnosis(move(_diagnosis)), severity(_severity),
          billingAmount(_billing) {}
};

struct Node {
    Patient p;
    Node* next;
    Node(const Patient& pat) : p(pat), next(nullptr) {}
};

class PatientList {
private:
    Node* head;
public:
    PatientList(): head(nullptr) {}
    ~PatientList() { clear(); }

    void addPatient(const Patient& p) {
        Node* node = new Node(p);
        node->next = head;
        head = node;
    }

    void addPatientTail(const Patient& p) {
        Node* node = new Node(p);
        if (!head) { head = node; return; }
        Node* cur = head;
        while (cur->next) cur = cur->next;
        cur->next = node;
    }

    bool removePatientById(int id, Patient &outRemoved) {
        Node* cur = head;
        Node* prev = nullptr;
        while (cur) {
            if (cur->p.id == id) {
                if (prev) prev->next = cur->next;
                else head = cur->next;
                outRemoved = cur->p;
                delete cur;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    bool updatePatient(int id, const Patient& newData, Patient &oldData) {
        Node* cur = head;
        while (cur) {
            if (cur->p.id == id) {
                oldData = cur->p;
                cur->p = newData;
                return true;
            }
            cur = cur->next;
        }
        return false;
    }

    Patient* findPatientById(int id) {
        Node* cur = head;
        while (cur) {
            if (cur->p.id == id) return &cur->p;
            cur = cur->next;
        }
        return nullptr;
    }

    void displayAll() const {
        Node* cur = head;
        if (!cur) { cout << "No admitted patients.\n"; return; }
        cout << "Admitted Patients:\n";
        while (cur) {
            const Patient& p = cur->p;
            cout << "ID: " << p.id << " | Name: " << p.name
                 << " | Age: " << p.age << " | Gender: " << p.gender
                 << " | Severity: " << p.severity
                 << " | Billing: " << p.billingAmount
                 << " | Diagnosis: " << p.diagnosis << "\n";
            cur = cur->next;
        }
    }

    void clear() {
        Node* cur = head;
        while (cur) {
            Node* next = cur->next;
            delete cur;
            cur = next;
        }
        head = nullptr;
    }
};

enum class ActionType { ADD, DELETE, UPDATE };

struct Action {
    ActionType type;
    Patient before;
    Patient after;  
    Action() = default;
    Action(ActionType t, Patient b, Patient a) : type(t), before(b), after(a) {}
};

class UndoStack {
private:
    vector<Action> st;
public:
    void push(const Action& a) { st.push_back(a); }
    bool empty() const { return st.empty(); }
    Action pop() {
        if (st.empty()) throw runtime_error("Undo stack empty");
        Action a = st.back();
        st.pop_back();
        return a;
    }
    void clear() { st.clear(); }
};

class CircularEmergencyQueue {
private:
    vector<Patient> buf;
    int capacity;
    int head, tail;
    int count;
public:
    CircularEmergencyQueue(int cap = 10) : capacity(cap), buf(cap), head(0), tail(0), count(0) {}
    bool enqueue(const Patient& p) {
        if (count == capacity) return false;
        buf[tail] = p;
        tail = (tail + 1) % capacity;
        ++count;
        return true;
    }
    bool dequeue(Patient &out) {
        if (count == 0) return false;
        out = buf[head];
        head = (head + 1) % capacity;
        --count;
        return true;
    }
    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == capacity; }
    void display() const {
        if (count == 0) { cout << "Circular emergency queue empty.\n"; return; }
        cout << "Circular Emergency Queue (FIFO):\n";
        int idx = head, c = count;
        while (c--) {
            const Patient& p = buf[idx];
            cout << "ID:" << p.id << " Name:" << p.name << " Sev:" << p.severity << "\n";
            idx = (idx + 1) % capacity;
        }
    }
    void clear() { head = tail = count = 0; }
};

struct PQCompare {
    bool operator()(const Patient& a, const Patient& b) const {
        if (a.severity != b.severity) return a.severity < b.severity;
        return a.id > b.id;
    }
};

class PriorityEmergencyQueue {
private:
    priority_queue<Patient, vector<Patient>, PQCompare> pq;
public:
    void push(const Patient& p) { pq.push(p); }
    bool pop(Patient &out) {
        if (pq.empty()) return false;
        out = pq.top(); pq.pop(); return true;
    }
    bool empty() const { return pq.empty(); }
    void display() const {
        if (pq.empty()) { cout << "Priority emergency queue empty.\n"; return; }
        auto copy = pq;
        cout << "Priority Emergency Queue (higher severity first):\n";
        while (!copy.empty()) {
            const Patient& p = copy.top();
            cout << "ID:" << p.id << " Name:" << p.name << " Sev:" << p.severity << "\n";
            copy.pop();
        }
    }
    void clear() { while(!pq.empty()) pq.pop(); }
};

class Inventory {
private:
    unordered_map<string, int> stock;
public:
    void addItem(const string& name, int qty) { stock[name] += qty; }
    bool useItem(const string& name, int qty) {
        auto it = stock.find(name);
        if (it == stock.end() || it->second < qty) return false;
        it->second -= qty;
        return true;
    }
    void display() const {
        if (stock.empty()) { cout << "Inventory empty.\n"; return; }
        cout << "Inventory:\n";
        for (auto &kv : stock) cout << kv.first << " : " << kv.second << "\n";
    }
};

double calculateBilling(const Patient& p) {
    double base = 1000.0;
    double severityFactor = p.severity * 200.0;
    double extras = 100.0 * (p.age / 30.0) + 50.0 * (p.diagnosis.size() / 10.0);
    return base + severityFactor + extras;
}

int readInt(const string &prompt) {
    int x;
    cout << prompt;
    while (!(cin >> x)) {
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a valid integer: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x;
}

string readLine(const string &prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}
int main() {
    PatientList admitted;
    UndoStack undoStack;
    CircularEmergencyQueue circQ(8);
    PriorityEmergencyQueue prioQ;
    Inventory inventory;
    int nextPatientId = 1001;

    cout << "Hospital Patient Record Management System\n";

    while (true) {
        cout << "\n===== MENU =====\n";
        cout << "1. Admit patient\n";
        cout << "2. Discharge patient (remove)\n";
        cout << "3. Update patient record\n";
        cout << "4. Display admitted patients\n";
        cout << "5. Undo last admission change\n";
        cout << "6. Add to circular emergency queue\n";
        cout << "7. Dequeue from circular emergency queue\n";
        cout << "8. Display circular emergency queue\n";
        cout << "9. Add to priority emergency queue\n";
        cout << "10. Dequeue from priority emergency queue\n";
        cout << "11. Display priority emergency queue\n";
        cout << "12. Inventory operations\n";
        cout << "13. Find patient by ID\n";
        cout << "14. Exit\n";
        int choice = readInt("Choose option: ");

        if (choice == 1) {
            string name = readLine("Name: ");
            int age = readInt("Age: ");
            string gender = readLine("Gender: ");
            string diagnosis = readLine("Diagnosis: ");
            int severity = readInt("Severity (1-10): ");
            Patient p(nextPatientId++, name, age, gender, diagnosis, severity, 0.0);
            p.billingAmount = calculateBilling(p);
            admitted.addPatient(p);
            undoStack.push(Action(ActionType::ADD, Patient(), p));
            cout << "Patient admitted with ID " << p.id << ". Billing calculated: " << p.billingAmount << "\n";
        }
        else if (choice == 2) {
            int id = readInt("Enter ID to discharge: ");
            Patient removed;
            if (admitted.removePatientById(id, removed)) {
                undoStack.push(Action(ActionType::DELETE, removed, Patient()));
                cout << "Patient ID " << id << " discharged.\n";
            } else {
                cout << "Patient ID not found.\n";
            }
        }
        else if (choice == 3) {
            int id = readInt("Enter ID to update: ");
            Patient* existing = admitted.findPatientById(id);
            if (!existing) { cout << "Patient not found.\n"; continue; }
            Patient old = *existing;
            cout << "Leave field empty to keep current value.\n";
            string name = readLine("Name (" + old.name + "): ");
            string ageStr = readLine("Age (" + to_string(old.age) + "): ");
            string gender = readLine("Gender (" + old.gender + "): ");
            string diagnosis = readLine("Diagnosis (" + old.diagnosis + "): ");
            string sevStr = readLine("Severity (" + to_string(old.severity) + "): ");

            Patient updated = old;
            if (!name.empty()) updated.name = name;
            if (!ageStr.empty()) updated.age = stoi(ageStr);
            if (!gender.empty()) updated.gender = gender;
            if (!diagnosis.empty()) updated.diagnosis = diagnosis;
            if (!sevStr.empty()) updated.severity = stoi(sevStr);
            updated.billingAmount = calculateBilling(updated);

            Patient prev;
            if (admitted.updatePatient(id, updated, prev)) {
                undoStack.push(Action(ActionType::UPDATE, prev, updated));
                cout << "Patient updated. New billing: " << updated.billingAmount << "\n";
            } else {
                cout << "Update failed unexpectedly.\n";
            }
        }
        else if (choice == 4) {
            admitted.displayAll();
        }
        else if (choice == 5) {
            if (undoStack.empty()) { cout << "Nothing to undo.\n"; continue; }
            Action a = undoStack.pop();
            if (a.type == ActionType::ADD) {
                Patient removed;
                bool ok = admitted.removePatientById(a.after.id, removed);
                if (ok) cout << "Undo: removed patient (was added): ID " << a.after.id << "\n";
                else cout << "Undo failed: patient to remove not found.\n";
            } else if (a.type == ActionType::DELETE) {
                admitted.addPatient(a.before); 
                cout << "Undo: restored discharged patient ID " << a.before.id << "\n";
            } else if (a.type == ActionType::UPDATE) {
                Patient tmp;
                bool ok = admitted.updatePatient(a.before.id, a.before, tmp);
                if (ok) cout << "Undo: restored previous data for ID " << a.before.id << "\n";
                else cout << "Undo failed: patient to restore not found.\n";
            }
        }
        else if (choice == 6) {
            string name = readLine("Name: ");
            int age = readInt("Age: ");
            string gender = readLine("Gender: ");
            string diagnosis = readLine("Diagnosis: ");
            int severity = readInt("Severity (1-10): ");
            Patient p(nextPatientId++, name, age, gender, diagnosis, severity, calculateBilling(Patient(0,"",age,"",diagnosis,severity,0)));
            if (!circQ.enqueue(p)) cout << "Circular queue full! Cannot enqueue.\n";
            else cout << "Added to circular emergency queue (temp ID " << p.id << ")\n";
        }
        else if (choice == 7) {
            Patient p;
            if (circQ.dequeue(p)) {
                cout << "Dequeued from circular emergency queue: ID " << p.id << " Name: " << p.name << "\n";
                admitted.addPatient(p);
                undoStack.push(Action(ActionType::ADD, Patient(), p));
                cout << "Patient auto-admitted from emergency queue with ID " << p.id << "\n";
            } else cout << "Circular emergency queue empty.\n";
        }
        else if (choice == 8) {
            circQ.display();
        }
        else if (choice == 9) {
            string name = readLine("Name: ");
            int age = readInt("Age: ");
            string gender = readLine("Gender: ");
            string diagnosis = readLine("Diagnosis: ");
            int severity = readInt("Severity (1-10): ");
            Patient p(nextPatientId++, name, age, gender, diagnosis, severity, calculateBilling(Patient(0,"",age,"",diagnosis,severity,0)));
            prioQ.push(p);
            cout << "Added to priority emergency queue.\n";
        }
        else if (choice == 10) {
            Patient p;
            if (prioQ.pop(p)) {
                cout << "Dequeued from priority emergency queue: ID " << p.id << " Name: " << p.name << " Severity: " << p.severity << "\n";
                admitted.addPatient(p);
                undoStack.push(Action(ActionType::ADD, Patient(), p));
                cout << "Patient auto-admitted from priority queue with ID " << p.id << "\n";
            } else cout << "Priority emergency queue empty.\n";
        }
        else if (choice == 11) {
            prioQ.display();
        }
        else if (choice == 12) {
            cout << "Inventory menu:\n1. Add item\n2. Use item\n3. Display inventory\n";
            int sub = readInt("Choose: ");
            if (sub == 1) {
                string item = readLine("Item name: ");
                int qty = readInt("Qty: ");
                inventory.addItem(item, qty);
                cout << "Added.\n";
            } else if (sub == 2) {
                string item = readLine("Item name: ");
                int qty = readInt("Qty: ");
                if (inventory.useItem(item, qty)) cout << "Used " << qty << " of " << item << "\n";
                else cout << "Not enough stock or item missing.\n";
            } else inventory.display();
        }
        else if (choice == 13) {
            int id = readInt("Enter ID: ");
            Patient* p = admitted.findPatientById(id);
            if (p) {
                cout << "Found: ID " << p->id << " Name: " << p->name << " Billing: " << p->billingAmount << "\n";
            } else cout << "Not found.\n";
        }
        else if (choice == 14) {
            cout << "Exiting. Goodbye.\n";
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}
