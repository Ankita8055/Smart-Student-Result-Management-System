#include "Student.h"

Student::Student() {}

Student::Student(int id, string name, string dob, float marks) {
    this->id = id;
    this->name = name;
    this->dob = dob;
    this->marks = marks;
}

char Student::calculateGrade() const {
    if (marks >= 90) return 'A';
    if (marks >= 75) return 'B';
    if (marks >= 60) return 'C';
    if (marks >= 40) return 'D';
    return 'F';
}

int Student::getId() const {
    return id;
}

float Student::getMarks() const {
    return marks;
}

string Student::getDOB() const {
    return dob;
}

void Student::display() const {
    cout << id << "\t" << name << "\t" << dob
         << "\t" << marks << "\t" << calculateGrade() << endl;
}

string Student::toFileString() const {
    return std::to_string(id) + "," +
           name + "," +
           dob + "," +
           std::to_string(marks);
}

Student::~Student() {}
