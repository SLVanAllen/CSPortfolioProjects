// Enhancement2Vector.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <algorithm>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>


using namespace std;



// Structure to course info
struct Course {
	string courseNumber;
	string courseTitle;
	vector<string> courseList;

	Course(const string& number, const string& title)
		: courseNumber(number), courseTitle(title) {
	}

	// Method for course info
	void printCourse() const {
		cout << "Course number: " << courseNumber << endl;
		cout << "Course title: " << courseTitle << endl;
		if (courseList.empty()) {
			cout << "None" << endl;
		}
		else {
			for (const auto& prereq : courseList) {
				cout << "Prerequites: " << prereq << " ";
			}
			cout << endl;
		}
	}
};


class List {

private:
	// Vector to hold courses
	vector<Course> courses;

public:


	// Load courses
	void loadCourses(const string& filename) {

		if (!courses.empty()) {
			cout << "Cannot load courses more than once.\n";
		}
		else {
			ifstream file(filename);
			if (!file) {
				cerr << "Error: Could not open file" << endl;
				return;
			}


			string line;
			while (getline(file, line)) {
				istringstream ss(line);
				string courseNumber, courseTitle;
				getline(ss, courseNumber, ',');
				getline(ss, courseTitle, ',');

				Course course(courseNumber, courseTitle);

				// Load prereqs
				string prerequisite;
				while (getline(ss, prerequisite, ',')) {
					course.courseList.push_back(prerequisite);
				}

				// New course
				courses.push_back(course);

			}

			cout << "Courses loaded successfully.\n";
		}

	}
		// Print alphanumeric list of courses
		void PrintCourseList() {
			sort(courses.begin(), courses.end(), [](const Course& a, const Course& b) {
				return a.courseNumber < b.courseNumber;
				});

			cout << "Course List:\n";
			for (const auto& course : courses) {
				cout << "Course Number: " << course.courseNumber << " | Course Title: " << course.courseTitle << endl;
			}
			cout << endl;
		}

	// Print course info
	void PrintCourse(const string& courseNumber) {
		for (const auto& course : courses) {
			if (course.courseNumber == courseNumber) {
				course.printCourse();
				return;
			}
		}
		cout << "Course " << courseNumber << "does not exist." << endl;
	}
};

// Validate user input
int getValidInput() {
	int input;
	while (true) {
		cin >> input;

		if (cin.fail() || (input != 1 && input != 2 && input != 3 && input != 9)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid input. Please enter a 1, 2, 3, or 9." << endl;



		}
		else {
			return input;
		}
	}
}




// Menu
void displayMenu() {
	cout << "Menu:" << endl;
	cout << "1. load file data" << endl;
	cout << "2. Print alphanumeric list of all courses" << endl;
	cout << "3. Print course title and prerequisites" << endl;
	cout << "9. Exit" << endl;


}


int main() {
	List courseList;
	int choice;
	string filename = "C:\\Users\\shelb\\OneDrive\\Desktop\\School\\CS300\\Module7\\Project2\\Project2\\CS 300 ABCU_Advising_Program_Input.csv";


	do {
		displayMenu();
		cout << "Enter a choice" << endl;
		choice = getValidInput();
		cin.ignore();






		switch (choice) {
		case 1:
			courseList.loadCourses(filename);
			break;

		case 2:
			courseList.PrintCourseList();
			break;

		case 3: {
			string courseNumber;
			cout << "Enter course number" << endl;
			cin >> courseNumber;
			courseList.PrintCourse(courseNumber);
		}
			  break;


		case 9:
			cout << "Good bye" << endl;
			break;


		}

	} while (choice != 9);

	return 0;

}