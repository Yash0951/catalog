#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <stdexcept>
#include "json.hpp"

using namespace std;
using json = nlohmann::json;

struct Point {
    double x, y;
};

// New function to handle very large numbers by converting directly to double
double stringToDouble(const string& str, int base) {
    double result = 0.0;
    for (char c : str) {
        int digit;
        if (c >= '0' && c <= '9') {
            digit = c - '0';
        } else if (c >= 'a' && c <= 'z') {
            digit = c - 'a' + 10;
        } else if (c >= 'A' && c <= 'Z') {
            digit = c - 'A' + 10;
        } else {
            // Invalid character
            throw invalid_argument("Invalid character in number string");
        }

        if (digit >= base) {
            throw invalid_argument("Digit out of range for the given base");
        }

        result = result * base + digit;
    }
    return result;
}

double findConstantTerm(const vector<Point>& points, int n) {
    double constant_k = 0.0;
    for (int j = 0; j < n; ++j) {
        double basis_polynomial_at_0 = 1.0;
        for (int i = 0; i < n; ++i) {
            if (i != j) {
                basis_polynomial_at_0 *= (-points[i].x) / (points[j].x - points[i].x);
            }
        }
        constant_k += points[j].y * basis_polynomial_at_0;
    }
    return constant_k;
}

int main() {
    string filename;
    cout << "Enter the JSON filename: ";
    cin >> filename;

    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Could not open file '" << filename << "'" << endl;
        return 1;
    }

    json data;
    try {
        data = json::parse(file);
    } catch (json::parse_error& e) {
        cerr << "Error parsing JSON: " << e.what() << endl;
        return 1;
    }

    vector<Point> points;
    cout << "\nDecoding points from JSON..." << endl;

    for (auto& element : data.items()) {
        if (element.key() != "keys") {
            Point p;
            p.x = stod(element.key());

            int base = stoi(element.value()["base"].get<string>());
            string value_str = element.value()["value"].get<string>();

            // ** THE FIX IS HERE: Using our new, more powerful function **
            p.y = stringToDouble(value_str, base);
            
            points.push_back(p);
            cout << "  - Decoded (" << p.x << ", " << value_str << "_base" << base << ") to point (" << p.x << ", " << p.y << ")" << endl;
        }
    }
    
    if (points.empty()) {
        cout << "No points were found in the JSON file." << endl;
        return 1;
    }

    double k = findConstantTerm(points, points.size());

    cout << "\nCalculation complete." << endl;
    cout << "The calculated secret 'k' is: " << k << endl;

    return 0;
}