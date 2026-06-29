#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

/* 
Project: Mini-Database-Engine 
Goal: Implement Insert, Search, Delete, Update in O(1) avg using HashMap
Google STEP Skills: Hashing, OOP, STL, File I/O, Time complexity, Edge cases
*/

class Student {
public:
    int id;
    string name;
    float marks;
    
    Student() : id(0), name(""), marks(0.0) {}
    
    Student(int i, string n, float m) {
        id = i;
        name = n;
        marks = m;
    }
    
    void display() const {
        cout << "ID: " << id << " | Name: " << name << " | Marks: " << marks << endl;
    }
    
    // For file I/O
    string toString() const {
        return to_string(id) + "," + name + "," + to_string(marks);
    }
};

class Database {
private:
    unordered_map<int, Student> data;
    string filename = "database.txt";

public:
    // Time: O(1) avg, Space: O(1) 
    // Worst case O(n) if hash collisions, but rare with good hash fn
    bool insert(int id, string name, float marks) {
        if (id <= 0) {
            cout << "Error: ID must be positive" << endl;
            return false;
        }
        if (data.find(id)!= data.end()) {
            cout << "Error: Student with ID " << id << " already exists" << endl;
            return false;
        }
        data[id] = Student(id, name, marks);
        cout << "Inserted ID " << id << " successfully" << endl;
        return true;
    }
    
    // Time: O(1) avg, Space: O(1)
    bool search(int id) const {
        auto it = data.find(id);
        if (it!= data.end()) {
            cout << "Found: ";
            it->second.display();
            return true;
        } else {
            cout << "Error: Student with ID " << id << " not found" << endl;
            return false;
        }
    }
    
    // Time: O(1) avg, Space: O(1)
    bool remove(int id) {
        if (data.erase(id)) {
            cout << "Deleted ID " << id << " successfully" << endl;
            return true;
        } else {
            cout << "Error: Student with ID " << id << " not found" << endl;
            return false;
        }
    }
    
    // Time: O(1) avg, Space: O(1) - NEW FOR STEP
    bool update(int id, string newName, float newMarks) {
        auto it = data.find(id);
        if (it!= data.end()) {
            it->second.name = newName;
            it->second.marks = newMarks;
            cout << "Updated ID " << id << " successfully" << endl;
            return true;
        } else {
            cout << "Error: Student with ID " << id << " not found" << endl;
            return false;
        }
    }
    
    // Time: O(n), Space: O(1) where n = number of records
    void displayAll() const {
        if (data.empty()) {
            cout << "Database is empty" << endl;
            return;
        }
        cout << "\n--- All Students [" << data.size() << "] ---" << endl;
        for (const auto& pair : data) {
            pair.second.display();
        }
    }
    
    // Time: O(n), Space: O(1) - NEW FOR STEP
    void saveToFile() {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "Error: Could not open file for writing" << endl;
            return;
        }
        for (const auto& pair : data) {
            file << pair.second.toString() << endl;
        }
        file.close();
        cout << "Database saved to " << filename << endl;
    }
    
    // Time: O(n), Space: O(n) - NEW FOR STEP
    void loadFromFile() {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "No existing database file found. Starting fresh." << endl;
            return;
        }
        
        data.clear();
        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string idStr, name, marksStr;
            
            getline(ss, idStr, ',');
            getline(ss, name, ',');
            getline(ss, marksStr, ',');
            
            int id = stoi(idStr);
            float marks = stof(marksStr);
            data[id] = Student(id, name, marks);
        }
        file.close();
        cout << "Loaded " << data.size() << " records from " << filename << endl;
    }
    
    int getSize() const { return data.size(); }
};

int main() {
    Database db;
    db.loadFromFile(); // Load existing data if any
    
    // Test all operations + edge cases
    cout << "=== TESTING CRUD OPERATIONS ===" << endl;
    db.insert(101, "Rahul", 92.5);
    db.insert(102, "Priya", 88.0);
    db.insert(101, "Duplicate", 50.0); // Edge case: duplicate ID
    db.insert(-5, "Invalid", 70.0); // Edge case: invalid ID
    
    db.search(102);
    db.search(999); // Edge case: not found
    
    db.update(101, "Rahul Sharma", 94.0);
    db.update(999, "Ghost", 0.0); // Edge case: update non-existent
    
    db.displayAll();
    
    db.remove(102);
    db.remove(999); // Edge case: delete non-existent
    
    db.saveToFile();
    cout << "\nFinal database size: " << db.getSize() << endl;
    
    return 0;
}