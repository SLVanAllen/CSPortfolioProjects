// Enhancement3Database.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

// Headers
#include <iostream>
#include <algorithm>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>

// Database Headers
#include <bsoncxx/json.hpp>
#include <bsoncxx/builder/stream/document.hpp>
#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>
#include <mongocxx/uri.hpp>

using namespace std;

// Structure for course info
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

	// Loads courses from the database into the vector
	void loadCoursesDatabase(mongocxx::collection& collection) {
		if (!courses.empty()) {
			cout << "Cannot load courses more than once.\n";
			return;
		}

		auto cursor = collection.find(bsoncxx::document::view{});

		for (auto&& doc : cursor) {

			if (!doc["courseNumber"] || !doc["courseTitle"]) {
				continue;
			}

			std::string courseNumber{ doc["courseNumber"].get_string().value };
			std::string courseTitle{ doc["courseTitle"].get_string().value };

			Course course(courseNumber, courseTitle);

			if (doc["prerequisites"] &&
				doc["prerequisites"].type() == bsoncxx::type::k_array) {

				for (auto&& prereq : doc["prerequisites"].get_array().value) {
					course.courseList.push_back(
						std::string{ prereq.get_string().value }
					);
				}
			}

			courses.push_back(course);
		}
	
	cout << "Courses loaded from database succesfully.\n";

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
		void PrintCourse(const string & courseNumber) {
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
		cout << "1. load courses from database" << endl;
		cout << "2. Print alphanumeric list of all courses" << endl;
		cout << "3. Print course title and prerequisites" << endl;
		cout << "9. Exit" << endl;


	}


	int main() {
		mongocxx::instance instance{};


		List courseList;
		int choice;
	
		do {
			displayMenu();
			cout << "Enter a choice" << endl;
			choice = getValidInput();
			cin.ignore();


			switch (choice) {
			case 1: {
				mongocxx::client client{ mongocxx::uri{"mongodb://localhost:27017"} };
				auto db = client["Enhancement3Database"];
				auto collection = db["courses"];

				courseList.loadCoursesDatabase(collection);
			}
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
