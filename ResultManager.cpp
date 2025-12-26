#include "ResultManager.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <sstream>

using namespace std;

void ResultManager::rebuildIndex() {
    indexMap.clear();
    for (int i = 0; i < students.size(); i++) {
        indexMap[students[i].getId()] = i;
    }
}

void ResultManager::addStudent() {
    int id;
    string name, dob;
    float marks;

    cout << "Enter ID: ";
    cin >> id;

    if (indexMap.count(id))
        throw runtime_error("Student ID already exists!");

    cout << "Enter Name: ";
    cin.ignore();
    getline(cin, name);

    cout << "Enter DOB (DD-MM-YYYY): ";
    getline(cin, dob);

    cout << "Enter Marks: ";
    cin >> marks;

    students.emplace_back(id, name, dob, marks);
    rebuildIndex();
}

void ResultManager::updateStudent() {
    int id;
    cout << "Enter Student ID to update: ";
    cin >> id;

    if (!indexMap.count(id))
        throw runtime_error("Student not found!");

    float newMarks;
    cout << "Enter new marks: ";
    cin >> newMarks;

    int idx = indexMap[id];
    students[idx] = Student(
        students[idx].getId(),
        students[idx].toFileString().substr(
            students[idx].toFileString().find(',') + 1),
        students[idx].getDOB(),
        newMarks
    );
}

void ResultManager::deleteStudent() {
    int id;
    cout << "Enter Student ID to delete: ";
    cin >> id;

    if (!indexMap.count(id))
        throw runtime_error("Student not found!");

    students.erase(students.begin() + indexMap[id]);
    rebuildIndex();
}

void ResultManager::displayAll() {
    if (students.empty()) {
        cout << "No students available.\n";
        return;
    }

    cout << "\nID\tName\tDOB\t\tMarks\tGrade\n";
    for (const auto &s : students) {
        s.display();
    }
}

void ResultManager::sortByMarks() {
    sort(students.begin(), students.end(),
         [](const Student &a, const Student &b) {
             return a.getMarks() > b.getMarks();
         });
    rebuildIndex();
}

void ResultManager::sortByDOB() {
    sort(students.begin(), students.end(),
         [](const Student &a, const Student &b) {
             return a.getDOB() < b.getDOB();
         });
    rebuildIndex();
}

void ResultManager::saveToFile() {
    ofstream file("data/students.txt");
    for (const auto &s : students) {
        file << s.toFileString() << endl;
    }
    file.close();
}

void ResultManager::loadFromFile() {
    ifstream file("data/students.txt");
    if (!file) return;

    students.clear();

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string idStr, name, dob, marksStr;

        getline(ss, idStr, ',');
        getline(ss, name, ',');
        getline(ss, dob, ',');
        getline(ss, marksStr, ',');

        students.emplace_back(
            stoi(idStr),
            name,
            dob,
            stof(marksStr)
        );
    }

    file.close();
    rebuildIndex();
}
