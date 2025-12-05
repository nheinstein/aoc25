#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>

using namespace std;

// Compare two number strings (returns -1 if a < b, 0 if equal, 1 if a > b)
int compareNumbers(const string& a, const string& b) {
    if (a.length() != b.length()) {
        return a.length() < b.length() ? -1 : 1;
    }
    return a.compare(b);
}

// Add two number strings
string addStrings(const string& a, const string& b) {
    string result = "";
    int carry = 0;
    int i = a.length() - 1;
    int j = b.length() - 1;
    
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += (a[i--] - '0');
        if (j >= 0) sum += (b[j--] - '0');
        
        result = char('0' + sum % 10) + result;
        carry = sum / 10;
    }
    
    return result;
}

// Check if a number string is made of a pattern repeated at least twice
bool isInvalidId(const string& numStr) {
    int len = numStr.length();
    
    // Check if it has leading zeros
    if (numStr[0] == '0') return false;
    
    // Try all possible pattern lengths from 1 to len/2
    for (int patternLen = 1; patternLen <= len / 2; patternLen++) {
        if (len % patternLen == 0) {
            string pattern = numStr.substr(0, patternLen);
            bool isRepeated = true;
            
            // Check if the entire string is this pattern repeated
            for (int i = patternLen; i < len; i += patternLen) {
                if (numStr.substr(i, patternLen) != pattern) {
                    isRepeated = false;
                    break;
                }
            }
            
            if (isRepeated) return true;
        }
    }
    
    return false;
}

// Generate all invalid IDs in a range
vector<string> findInvalidIdsInRange(const string& start, const string& end) {
    vector<string> invalids;
    
    int numDigits = end.length();
    
    // Try all possible pattern lengths
    for (int patternLen = 1; patternLen <= numDigits; patternLen++) {
        // Generate all patterns of this length
        string minPattern = "1" + string(patternLen - 1, '0');
        string maxPattern = string(patternLen, '9');
        
        for (string pattern = minPattern; compareNumbers(pattern, maxPattern) <= 0; ) {
            // Try repeating it 2, 3, 4... times
            for (int reps = 2; reps * patternLen <= numDigits + 1; reps++) {
                string repeated = "";
                for (int r = 0; r < reps; r++) {
                    repeated += pattern;
                }
                
                // Check if this number is in the range
                if (compareNumbers(repeated, start) >= 0 && compareNumbers(repeated, end) <= 0) {
                    invalids.push_back(repeated);
                }
                
                // If we're past the end, stop
                if (compareNumbers(repeated, end) > 0) break;
            }
            
            // Increment pattern
            int carry = 1;
            for (int i = pattern.length() - 1; i >= 0 && carry; i--) {
                if (pattern[i] == '9') {
                    pattern[i] = '0';
                } else {
                    pattern[i]++;
                    carry = 0;
                }
            }
            
            if (carry) break; // Overflow, we're done with this pattern length
        }
    }
    
    return invalids;
}

int main() {
    // Your puzzle input
    
    string input = "";
    
    // Parse the ranges
    vector<pair<string, string>> ranges;
    stringstream ss(input);
    string range;
    
    while (getline(ss, range, ',')) {
        size_t dashPos = range.find('-');
        string start = range.substr(0, dashPos);
        string end = range.substr(dashPos + 1);
        ranges.push_back({start, end});
    }
    
    string totalSum = "0";
    int totalInvalids = 0;
    
    cout << "Finding invalid IDs in each range...\n\n";
    
    // Process each range
    for (const auto& r : ranges) {
        string start = r.first;
        string end = r.second;
        
        vector<string> invalids = findInvalidIdsInRange(start, end);
        
        if (!invalids.empty()) {
            cout << "Range " << start << "-" << end << ": ";
            cout << invalids.size() << " invalid ID(s)\n";
            
            // Print first few invalids as examples
            cout << "  Examples: ";
            for (size_t i = 0; i < min((size_t)5, invalids.size()); i++) {
                cout << invalids[i];
                if (i < min((size_t)5, invalids.size()) - 1) cout << ", ";
            }
            if (invalids.size() > 5) cout << "...";
            cout << "\n";
            
            // Sum them up using string addition
            string rangeSum = "0";
            for (const string& id : invalids) {
                rangeSum = addStrings(rangeSum, id);
                totalSum = addStrings(totalSum, id);
            }
            cout << "  Sum: " << rangeSum << "\n\n";
            
            totalInvalids += invalids.size();
        }
    }
    
    cout << "========================================\n";
    cout << "Total invalid IDs found: " << totalInvalids << "\n";
    cout << "ANSWER: " << totalSum << "\n";
    cout << "========================================\n";
    
    return 0;
}