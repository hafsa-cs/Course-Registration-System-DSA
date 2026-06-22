#include <iostream>
#include <string>
using namespace std;

class Course {
public:
    int courseID;
    string courseName;
    Course* next;

    Course(int id, string name) {
        courseID = id;
        courseName = name;
        next = NULL;  
    }
};

class CourseList {
private:
    Course* head;

public:
    CourseList() {
        head = NULL;  
    }

    void addCourse(int id, string name) {
        if (searchCourse(id)) {
            cout << "Course with ID " << id << " already exists!" << endl;
            return;
        }
        Course* newCourse = new Course(id, name);
        newCourse->next = head;
        head = newCourse;
        cout << "Course added successfully." << endl;
    }

    void updateCourse(int id, string newName) {
        Course* temp = head;
        while (temp != NULL) {
            if (temp->courseID == id) {
                temp->courseName = newName;
                cout << "Course updated successfully." << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Course not found." << endl;
    }

    bool searchCourse(int id) {
        Course* temp = head;
        while (temp != NULL) {
            if (temp->courseID == id) {
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

    void searchCourseDetails(int id) {
        Course* temp = head;
        while (temp != NULL) {
            if (temp->courseID == id) {
                cout << "Course ID: " << temp->courseID << endl;
                cout << "Course Name: " << temp->courseName << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Course not found." << endl;
    }

    void deleteCourse(int id) {
        Course* temp = head;
        Course* prev = NULL;
        while (temp != NULL) {
            if (temp->courseID == id) {
                if (prev == NULL) {
                    head = temp->next;
                } else {
                    prev->next = temp->next;
                }
                delete temp;
                cout << "Course deleted successfully." << endl;
                return;
            }
            prev = temp;
            temp = temp->next;
        }
        cout << "Course not found." << endl;
    }

    void displayCourses() {
        if (head == NULL) {
            cout << "No courses registered yet." << endl;
            return;
        }
        Course* temp = head;
        cout << "\nRegistered Courses:\n";
        while (temp != NULL) {
            cout << "Course ID: " << temp->courseID << ", Course Name: " << temp->courseName << endl;
            temp = temp->next;
        }
    }
};

int main() {
    CourseList courseList;
    int choice;

    while (true) {
        cout << "\n----- Course Registration System -----"<<endl;
        cout << "1. Add Course"<<endl;
        cout << "2. Update Course"<<endl;
        cout << "3. Search Course"<<endl;
        cout << "4. Delete Course"<<endl;
        cout << "5. Display All Courses"<<endl;
        cout << "6. Exit"<<endl;
        cout << "Enter your choice (1-6): ";
        cin >> choice;

        if (choice == 6) {
            cout << "Exiting system..." << endl;
            break;
        }

        int id;
        string name;

        if (choice == 1) {
            cout << "Enter Course ID: ";
            cin >> id;
            cout << "Enter Course Name: ";
            cin.ignore(); // Ignore leftover '\n'
            getline(cin, name);
            courseList.addCourse(id, name);
        }
        else if (choice == 2) {
            cout << "Enter Course ID to update: ";
            cin >> id;
            cout << "Enter New Course Name: ";
            cin.ignore();
            getline(cin, name);
            courseList.updateCourse(id, name);
        }
        else if (choice == 3) {
            cout << "Enter Course ID to search: ";
            cin >> id;
            courseList.searchCourseDetails(id);
        }
        else if (choice == 4) {
            cout << "Enter Course ID to delete: ";
            cin >> id;
            courseList.deleteCourse(id);
        }
        else if (choice == 5) {
            courseList.displayCourses();
        }
        else {
            cout << "Invalid choice! Please select between 1 to 6." << endl;
        }
    }

    return 0;
}

