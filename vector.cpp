#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

class MemoryCalculate {
private:
    int id;
    string name;

public:
    MemoryCalculate(int id, string name) {
        this->id = id;
        this->name = name;
    }

    void display() {
        cout << "  | " << left << setw(6) << id << " | " << setw(20) << name << " |" << endl;
    }

    int getId() { return id; }
    string getName() { return name; }
};

void printLine() {
    cout << "  +--------+----------------------+" << endl;
}

void printHeader() {
    printLine();
    cout << "  | " << left << setw(6) << "ID" << " | " << setw(20) << "Name" << " |" << endl;
    printLine();
}

void addStudent(vector<MemoryCalculate>& students, int id, string name) {
    // check duplicate ID
    for (auto& s : students)
        if (s.getId() == id) {
            cout << "\n  Hmm, a student with ID " << id << " already exists!\n";
            cout << "  Try a different ID.\n";
            return;
        }
    students.push_back(MemoryCalculate(id, name));
    cout << "\n  Great! " << name << " has been added to the system.\n";
}

void displayAll(vector<MemoryCalculate>& students) {
    if (students.empty()) {
        cout << "\n  Looks like the system is empty right now.\n";
        cout << "  Add some students first!\n";
        return;
    }
    cout << "\n  Here are all " << students.size() << " student(s) in the system:\n\n";
    printHeader();
    for (auto& s : students)
        s.display();
    printLine();
}

void removeStudent(vector<MemoryCalculate>& students, int id) {
    for (auto it = students.begin(); it != students.end(); ++it) {
        if (it->getId() == id) {
            string name = it->getName();
            students.erase(it);
            cout << "\n  Done! " << name << " has been removed from the system.\n";
            cout << "  " << students.size() << " student(s) remaining.\n";
            return;
        }
    }
    cout << "\n  Could not find anyone with ID " << id << ".\n";
    cout << "  Double-check the ID and try again.\n";
}

void searchStudent(vector<MemoryCalculate>& students, int id) {
    for (auto& s : students) {
        if (s.getId() == id) {
            cout << "\n  Found them! Here are the details:\n\n";
            printHeader();
            s.display();
            printLine();
            return;
        }
    }
    cout << "\n  No student found with ID " << id << ".\n";
    cout << "  Make sure you entered the correct ID.\n";
}

void printWelcome() {
    cout << "\n";
    cout << "  ============================================\n";
    cout << "       Welcome to Student Manager\n";
    cout << "       Memory Calculate  |  DSA with C++\n";
    cout << "  ============================================\n";
    cout << "  Manage your students easily — add, view,\n";
    cout << "  search, or remove them anytime.\n";
    cout << "  ============================================\n";
}

void printMenu(int total) {
    cout << "\n  ---- What would you like to do? ----\n";
    cout << "  Total students in system: " << total << "\n\n";
    cout << "   1.  Add a new student\n";
    cout << "   2.  View all students\n";
    cout << "   3.  Remove a student by ID\n";
    cout << "   4.  Search a student by ID\n";
    cout << "   0.  Exit\n\n";
    cout << "  Your choice: ";
}

int main() {
    vector<MemoryCalculate> students;
    int choice;

    printWelcome();

    do {
        printMenu(students.size());
        cin >> choice;

        if (choice == 1) {
            int id;
            string name;
            cout << "\n  -- Add New Student --\n";
            cout << "  Enter student ID   : ";
            cin >> id;
            cout << "  Enter student name : ";
            cin.ignore();
            getline(cin, name);
            addStudent(students, id, name);

        } else if (choice == 2) {
            displayAll(students);

        } else if (choice == 3) {
            int id;
            cout << "\n  -- Remove Student --\n";
            cout << "  Enter student ID to remove: ";
            cin >> id;
            removeStudent(students, id);

        } else if (choice == 4) {
            int id;
            cout << "\n  -- Search Student --\n";
            cout << "  Enter student ID to search: ";
            cin >> id;
            searchStudent(students, id);

        } else if (choice != 0) {
            cout << "\n  That's not a valid option. Please enter 0-4.\n";
        }

    } while (choice != 0);

    cout << "\n  Thanks for using Student Manager!\n";
    cout << "  BRING ON YOUR CODING ATTITUDE\n\n";
    return 0;
}