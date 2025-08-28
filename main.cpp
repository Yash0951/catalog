#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include "json.hpp"

using namespace std;
using json = nlohmann::json;

struct Point {
    double x, y;
};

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

            p.y = stoll(value_str, nullptr, base);
            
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