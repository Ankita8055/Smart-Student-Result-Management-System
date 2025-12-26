#include "ResultManager.h"
#include <iostream>

using namespace std;

int main() {
    ResultManager manager;
    int choice;

    manager.loadFromFile();

    do {
        cout << "\n--- Student Result Management ---\n";
        cout << "1. Add Student\n2. Update Student\n3. Delete Student\n";
        cout << "4. Display All\n5. Sort by Marks\n6. Sort by DOB\n";
        cout << "7. Save & Exit\nChoice: ";
        cin >> choice;

        try {
            switch (choice) {
            case 1: manager.addStudent(); break;
            case 2: manager.updateStudent(); break;
            case 3: manager.deleteStudent(); break;
            case 4: manager.displayAll(); break;
            case 5: manager.sortByMarks(); break;
            case 6: manager.sortByDOB(); break;
            case 7:
                manager.saveToFile();
                cout << "Data saved successfully!\n";
                break;
            default:
                cout << "Invalid choice!\n";
            }
        }
        catch (exception &e) {
            cout << "Error: " << e.what() << endl;
        }

    } while (choice != 7);

    return 0;
}
