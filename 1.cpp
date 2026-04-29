#include <iostream>
#include <queue>
#include <vector>
using namespace std;

struct Person {
    int id;
    string name;
};
queue<Person> emergencyQ, vvipQ, vipQ, normalQ;
vector<Person> history;
int ticketCounter = 100;
int maxSize = 20;

int totalSize() {
    return emergencyQ.size() + vvipQ.size() + vipQ.size() + normalQ.size();
}
int getServiceTime(int type) {
    if (type == 4) return 2;
    if (type == 3) return 3;
    if (type == 2) return 4;
    return 5;
}
int calculateWaitTime(int type) {
    int time = 0;
    queue<Person> temp;

    temp = emergencyQ;
    while (!temp.empty()) { time += 2; temp.pop(); }

    if (type <= 3) {
        temp = vvipQ;
        while (!temp.empty()) { time += 3; temp.pop(); }
    }

    if (type <= 2) {
        temp = vipQ;
        while (!temp.empty()) { time += 4; temp.pop(); }
    }

    if (type == 1) {
        temp = normalQ;
        while (!temp.empty()) { time += 5; temp.pop(); }
    }

    return time;
}
void addPerson() {
    if (totalSize() >= maxSize) {
        cout << "Queue Full!\n";
        return;
    }
    string name;
    int type;

    cout << "Enter name: ";
    cin >> name;

    cout << "Priority:\n1=Normal 2=VIP 3=VVIP 4=Emergency\n";
    cin >> type;

    Person p;
    p.id = ++ticketCounter;
    p.name = name;

    int waitTime = calculateWaitTime(type);

    if (type == 4) emergencyQ.push(p);
    else if (type == 3) vvipQ.push(p);
    else if (type == 2) vipQ.push(p);
    else normalQ.push(p);

    cout << "Added: " << name << " | Ticket ID: " << p.id << endl;
    cout << "Estimated wait time: " << waitTime << " mins\n";
}

void servePerson() {
    Person p;

    if (!emergencyQ.empty()) {
        p = emergencyQ.front(); emergencyQ.pop();
        cout << "Serving (Emergency): ";
    }
    else if (!vvipQ.empty()) {
        p = vvipQ.front(); vvipQ.pop();
        cout << "Serving (VVIP): ";
    }
    else if (!vipQ.empty()) {
        p = vipQ.front(); vipQ.pop();
        cout << "Serving (VIP): ";
    }
    else if (!normalQ.empty()) {
        p = normalQ.front(); normalQ.pop();
        cout << "Serving (Normal): ";
    }
    else {
        cout << "Queue Empty!\n";
        return;
    }

    cout << p.name << " (ID: " << p.id << ")\n";
    history.push_back(p);
}

void viewQueue() {
    queue<Person> t;

    cout << "\n--- Queue ---\n";

    t = emergencyQ;
    while (!t.empty()) {
        cout << "[Emergency] " << t.front().name << " (" << t.front().id << ")\n";
        t.pop();
    }

    t = vvipQ;
    while (!t.empty()) {
        cout << "[VVIP] " << t.front().name << " (" << t.front().id << ")\n";
        t.pop();
    }

    t = vipQ;
    while (!t.empty()) {
        cout << "[VIP] " << t.front().name << " (" << t.front().id << ")\n";
        t.pop();
    }

    t = normalQ;
    while (!t.empty()) {
        cout << "[Normal] " << t.front().name << " (" << t.front().id << ")\n";
        t.pop();
    }
}

void removePerson() {
    int id;
    cout << "Enter ID to remove: ";
    cin >> id;

    queue<Person> temp;
    bool found = false;

    while (!emergencyQ.empty()) {
        if (emergencyQ.front().id != id) temp.push(emergencyQ.front());
        else found = true;
        emergencyQ.pop();
    }
    emergencyQ = temp;
    while (!temp.empty()) temp.pop();

    while (!vvipQ.empty()) {
        if (vvipQ.front().id != id) temp.push(vvipQ.front());
        else found = true;
        vvipQ.pop();
    }
    vvipQ = temp;
    while (!temp.empty()) temp.pop();

    while (!vipQ.empty()) {
        if (vipQ.front().id != id) temp.push(vipQ.front());
        else found = true;
        vipQ.pop();
    }
    vipQ = temp;
    while (!temp.empty()) temp.pop();

    while (!normalQ.empty()) {
        if (normalQ.front().id != id) temp.push(normalQ.front());
        else found = true;
        normalQ.pop();
    }
    normalQ = temp;

    if (found) cout << "Removed successfully!\n";
    else cout << "ID not found!\n";
}

void searchPerson() {
    string name;
    cout << "Enter name to search: ";
    cin >> name;

    queue<Person> t;

    t = emergencyQ;
    while (!t.empty()) {
        if (t.front().name == name) {
            cout << "Found in Emergency queue\n"; return;
        }
        t.pop();
    }

    t = vvipQ;
    while (!t.empty()) {
        if (t.front().name == name) {
            cout << "Found in VVIP queue\n"; return;
        }
        t.pop();
    }

    t = vipQ;
    while (!t.empty()) {
        if (t.front().name == name) {
            cout << "Found in VIP queue\n"; return;
        }
        t.pop();
    }

    t = normalQ;
    while (!t.empty()) {
        if (t.front().name == name) {
            cout << "Found in Normal queue\n"; return;
        }
        t.pop();
    }

    cout << "Not found!\n";
}

void showStats() {
    cout << "\n--- Stats ---\n";
    cout << "Emergency: " << emergencyQ.size() << endl;
    cout << "VVIP: " << vvipQ.size() << endl;
    cout << "VIP: " << vipQ.size() << endl;
    cout << "Normal: " << normalQ.size() << endl;
    cout << "Total: " << totalSize() << endl;
}

void viewHistory() {
    cout << "\n--- History ---\n";
    for (int i = 0; i < history.size(); i++) {
        cout << history[i].name << " (" << history[i].id << ")\n";
    }
}

void resetQueue() {
    while (!emergencyQ.empty()) emergencyQ.pop();
    while (!vvipQ.empty()) vvipQ.pop();
    while (!vipQ.empty()) vipQ.pop();
    while (!normalQ.empty()) normalQ.pop();

    cout << "Queue Reset!\n";
}

int main() {
    int choice;

    while (true) {
        cout << "\n===== Queue Management System =====\n";
        cout << "1. Add Person\n";
        cout << "2. Serve Next\n";
        cout << "3. View Queue\n";
        cout << "4. Remove Person\n";
        cout << "5. Search Person\n";
        cout << "6. View History\n";
        cout << "7. Show Stats\n";
        cout << "8. Reset Queue\n";
        cout << "9. Exit\n";
        cout << "Enter choice: ";   
        cin >> choice;

        if (choice == 1) addPerson();
        else if (choice == 2) servePerson();
        else if (choice == 3) viewQueue();
        else if (choice == 4) removePerson();
        else if (choice == 5) searchPerson();
        else if (choice == 6) viewHistory();
        else if (choice == 7) showStats();
        else if (choice == 8) resetQueue();
        else if (choice == 9) break;
        else cout << "Invalid choice!\n";
    }

    return 0;
}