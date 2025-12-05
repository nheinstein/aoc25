#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>

using namespace std;

// Part 1: Count only when dial ends on 0
int solvePart1(const vector<string>& rotations) {
    int position = 50;
    int zeroCount = 0;
    
    cout << "Part 1 - Counting only when dial ENDS on 0:\n";
    cout << "Starting position: " << position << "\n\n";
    
    for (const string& rotation : rotations) {
        char direction = rotation[0];
        int distance = stoi(rotation.substr(1));
        
        if (direction == 'L') {
            position = (position - distance % 100 + 100) % 100;
        } else if (direction == 'R') {
            position = (position + distance) % 100;
        }
        
        if (position == 0) {
            zeroCount++;
            cout << "After " << rotation << " -> position " << position << " [ZERO!]\n";
        }
    }
    
    return zeroCount;
}

// Part 2: Count every time dial crosses through 0
int solvePart2(const vector<string>& rotations) {
    int position = 50;
    int zeroCount = 0;
    
    cout << "\nPart 2 - Counting EVERY crossing through 0:\n";
    cout << "Starting position: " << position << "\n\n";
    
    for (const string& rotation : rotations) {
        char direction = rotation[0];
        int distance = stoi(rotation.substr(1));
        
        int crossings = 0;
        
        if (direction == 'L') {
            // Moving left (decreasing)
            int start = position;
            
            // Calculate how many complete cycles (each cycle crosses 0 once)
            int fullCycles = distance / 100;
            int remainder = distance % 100;
            
            crossings = fullCycles;
            
            // Check if we cross 0 in the partial rotation
            // We cross 0 if we go from start down past 0
            if (remainder > 0 && start < remainder) {
                crossings++;
            }
            
            position = (position - distance % 100 + 100) % 100;
        } else if (direction == 'R') {
            // Moving right (increasing)
            int start = position;
            
            // Calculate how many complete cycles
            int fullCycles = distance / 100;
            int remainder = distance % 100;
            
            crossings = fullCycles;
            
            // Check if we cross 0 in the partial rotation
            // We cross 0 if we wrap around (start + remainder >= 100)
            if (remainder > 0 && start + remainder >= 100) {
                crossings++;
            }
            
            position = (position + distance) % 100;
        }
        
        zeroCount += crossings;
        
        if (crossings > 0) {
            cout << "After " << rotation << " -> position " << position 
                 << " [" << crossings << " crossing(s)]\n";
        }
    }
    
    return zeroCount;
}

int main() {
    // Example input
    string exampleInput = 
        "L68\n"
        "L30\n"
        "R48\n"
        "L5\n"
        "R60\n"
        "L55\n"
        "L1\n"
        "L99\n"
        "R14\n"
        "L82";
    
    cout << "==============================================\n";
    cout << "Advent of Code - Day 1: Secret Entrance\n";
    cout << "==============================================\n\n";
    
    // Parse rotations
    vector<string> rotations;
    stringstream ss(exampleInput);
    string line;
    
    while (getline(ss, line)) {
        if (!line.empty()) {
            rotations.push_back(line);
        }
    }
    
    // Solve Part 1
    int part1Answer = solvePart1(rotations);
    cout << "\n----------------------------------------\n";
    cout << "PART 1 ANSWER: " << part1Answer << "\n";
    cout << "----------------------------------------\n";
    
    // Solve Part 2
    int part2Answer = solvePart2(rotations);
    cout << "\n----------------------------------------\n";
    cout << "PART 2 ANSWER: " << part2Answer << "\n";
    cout << "----------------------------------------\n";
    
    
    
    // Uncomment this section to read from file:
    
    ifstream inputFile("input.txt");
    if (inputFile.is_open()) {
        vector<string> fileRotations;
        string fileLine;
        
        while (getline(inputFile, fileLine)) {
            if (!fileLine.empty()) {
                fileRotations.push_back(fileLine);
            }
        }
        inputFile.close();
        
        cout << "==============================================\n";
        cout << "SOLVING WITH YOUR PUZZLE INPUT:\n";
        cout << "==============================================\n\n";
        
        int yourPart1 = solvePart1(fileRotations);
        cout << "\n----------------------------------------\n";
        cout << "YOUR PART 1 ANSWER: " << yourPart1 << "\n";
        cout << "----------------------------------------\n";
        
        int yourPart2 = solvePart2(fileRotations);
        cout << "\n----------------------------------------\n";
        cout << "YOUR PART 2 ANSWER: " << yourPart2 << "\n";
        cout << "----------------------------------------\n";
    } else {
        cout << "Could not open input.txt\n";
    }
    
    
    return 0;
}