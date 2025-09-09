/*
  Name: Mohammad Rameen
  Course: CSCI 272
  Date: sep/08/2025
  Program: Challenge 2 - Dynamic Grade Analysis with std::vector
  Purpose: Menu program to store grades and perform basic statistics.
*/

#include <iostream>
#include <vector>
#include <algorithm> // minmax_element
#include <numeric>   // accumulate
#include <limits>    // numeric_limits

// --- Input helpers ---
void clearBadInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

double readDouble(const std::string& prompt) {
    double x;
    while (true) {
        std::cout << prompt;
        if (std::cin >> x) {
            clearBadInput();
            return x;
        }
        std::cout << "Invalid input. Please enter a number.\n";
        clearBadInput();
    }
}

int readInt(const std::string& prompt) {
    int x;
    while (true) {
        std::cout << prompt;
        if (std::cin >> x) {
            clearBadInput();
            return x;
        }
        std::cout << "Invalid input. Please enter a whole number.\n";
        clearBadInput();
    }
}

// --- Feature functions ---
void addGrade(std::vector<double>& grades) {
    double g = readDouble("Enter a grade: ");
    grades.push_back(g);
    std::cout << "Added " << g << "\n";
}

void displayGrades(const std::vector<double>& grades) {
    if (grades.empty()) {
        std::cout << "No grades stored.\n";
        return;
    }
    std::cout << "Grades: ";
    for (double g : grades) std::cout << g << " ";
    std::cout << "\n";
}

void averageGrade(const std::vector<double>& grades) {
    if (grades.empty()) {
        std::cout << "No grades to average.\n";
        return;
    }
    double sum = std::accumulate(grades.begin(), grades.end(), 0.0);
    std::cout << "Average: " << (sum / grades.size()) << "\n";
}

void highestLowest(const std::vector<double>& grades) {
    if (grades.empty()) {
        std::cout << "No grades available.\n";
        return;
    }
    auto result = std::minmax_element(grades.begin(), grades.end());
    auto minIt = result.first;
    auto maxIt = result.second;
    std::cout << "Lowest: " << *minIt << "  Highest: " << *maxIt << "\n";
}

void countAbove(const std::vector<double>& grades) {
    if (grades.empty()) {
        std::cout << "No grades available.\n";
        return;
    }
    double t = readDouble("Enter threshold: ");
    int count = static_cast<int>(std::count_if(grades.begin(), grades.end(),
                    [t](double g){ return g > t; }));
    std::cout << count << " grade(s) above " << t << "\n";
}

int main() {
    std::vector<double> grades;
    int choice;

    do {
        std::cout << "\n=== Grade Analyzer ===\n"
                  << "1. Add a Grade\n"
                  << "2. Display All Grades\n"
                  << "3. Calculate Average Grade\n"
                  << "4. Find Highest and Lowest Grade\n"
                  << "5. Count Grades Above Threshold\n"
                  << "6. Quit\n";

        choice = readInt("Choose an option: ");

        switch (choice) {
            case 1: addGrade(grades); break;
            case 2: displayGrades(grades); break;
            case 3: averageGrade(grades); break;
            case 4: highestLowest(grades); break;
            case 5: countAbove(grades); break;
            case 6: std::cout << "Goodbye!\n"; break;
            default: std::cout << "Invalid menu choice. Try again.\n";
        }
    } while (choice != 6);

    return 0;
}