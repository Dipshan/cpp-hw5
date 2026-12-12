// File: main.cpp
// Description:
// - Entry point of the application.
// - This program reads baseball data files from user input and determines which teams are mathematically eliminated.
// - It uses max flow algorithms to analyze elimination scenarios and displays detailed results for each team.

#include "baseballElimination/baseballElimination.h"

// Main Function - Program entry point
int main() {
    std::cout << "Baseball Elimination" << std::endl;
    std::cout << std::string(50, '-') << std::endl;

    std::string filename;
    std::cout << "Please enter name of input file (e.g., ../input/BE1.txt): " << std::endl;
    std::cin >> filename;

    // Basic validation: check if filename is not empty
    if (filename.empty()) {
        std::cerr << "ERROR: File name cannot be empty" << std::endl;
        return 1;
    }

    try {
        // Check if file exists
        if (!std::filesystem::exists(filename)) {
            throw std::runtime_error("File " + filename + " not found");
        }

        // Basic validation: check if file is not empty
        std::ifstream testFile(filename);
        if (testFile.peek() == std::ifstream::traits_type::eof()) {
            throw std::runtime_error("File " + filename + " is empty");
        }
        testFile.close();

        std::cout << "\nFile " << filename << " found." << std::endl;
        std::cout << "Processing " << filename << " ....." << std::endl << std::endl;

        // Create elimination analyzer with given file
        BaseballElimination elimination(filename);

        // Perform the elimination analysis using max flow algorithm
        elimination.analyzeElimination();
    } catch (const std::exception &e) {
        // Handle file errors and other exceptions
        std::cerr << "ERROR: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
