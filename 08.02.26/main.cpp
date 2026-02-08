#include<iostream>
#include<thread>
#include<mutex>
#include<Windows.h>
#include<fstream>
#include<string>

using namespace std;

mutex mtx;

class Student {
private:
    string firstName;
    string lastName;
    int age;
    string university;
    double grade;

public:
    Student() : age(0), grade(0.0) {}

    Student(string fn, string ln, int a, string u, double g)
        : firstName(fn), lastName(ln), age(a), university(u), grade(g) {
    }

    string toString() const {
        return firstName + ";" + lastName + ";" +
            to_string(age) + ";" + university + ";" +
            to_string(grade);
    }

    void fromString(const string& line) {
        size_t pos = 0;
        string temp = line;
        string fields[5];
        int i = 0;

        while ((pos = temp.find(';')) != string::npos && i < 4) {
            fields[i++] = temp.substr(0, pos);
            temp.erase(0, pos + 1);
        }
        fields[i] = temp;

        if (i == 4) {
            firstName = fields[0];
            lastName = fields[1];
            age = stoi(fields[2]);
            university = fields[3];
            grade = stod(fields[4]);
        }
    }

    void print() const {
        cout << firstName << " " << lastName
            << ", " << age << " y.o., "
            << university << ", grade: " << grade << "\n";
    }
};

void saveToFile(const Student& s, const string& filename = "students.txt") {
    mtx.lock();
    ofstream f(filename, ios::app);
    if (f.is_open()) {
        f << s.toString() << "\n";
        f.close();
    }
    mtx.unlock();
}

void readFromFile() {
    mtx.lock();
    ifstream f("students.txt");
    if (f.is_open()) {
        string line;
        while (getline(f, line)) {
            if (line.empty()) continue;
            Student s;
            s.fromString(line);
            s.print();
        }
        f.close();
    }
    mtx.unlock();
}

void task1() {
    Student s1("Anna", "Smith", 19, "ONU", 8.7);
    Sleep(100);
    saveToFile(s1);
}

void task2() {
    Student s2("Max", "Ivanov", 20, "ONPU", 9.1);
    Sleep(150);
    saveToFile(s2);
}

void task3() {
    Sleep(300);
    cout << "\nReading file:\n";
    readFromFile();
}

int main() {
    thread t1(task1);
    thread t2(task2);
    thread t3(task3);

    t1.join();
    t2.join();
    t3.join();

    cout << "\nMain finished\n";
    return 0;
}