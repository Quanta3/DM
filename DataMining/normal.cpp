#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>
#include <iomanip>
#include <algorithm>

using namespace std;

struct Dataset {
    vector<string> headers;
    vector<vector<string>> rows;
};

// Function to read CSV
Dataset readCSV(const string &filename) {
    Dataset data;
    ifstream file(filename);
    string line;

    if (!file.is_open()) {
        cerr << "Error opening file!" << endl;
        exit(1);
    }

    // Read header
    if (getline(file, line)) {
        stringstream ss(line);
        string col;
        while (getline(ss, col, ',')) {
            data.headers.push_back(col);
        }
    }

    // Read rows
    while (getline(file, line)) {
        stringstream ss(line);
        string val;
        vector<string> row;
        while (getline(ss, val, ',')) {
            row.push_back(val);
        }
        data.rows.push_back(row);
    }

    file.close();
    return data;
}

// Function to write CSV
void writeCSV(const string &filename, const Dataset &data) {
    ofstream file(filename);

    // Write header
    for (size_t i = 0; i < data.headers.size(); i++) {
        file << data.headers[i];
        if (i != data.headers.size() - 1) file << ",";
    }
    file << "\n";

    // Write rows
    for (auto &row : data.rows) {
        for (size_t i = 0; i < row.size(); i++) {
            file << row[i];
            if (i != row.size() - 1) file << ",";
        }
        file << "\n";
    }

    file.close();
}

// Function to print first n rows neatly
void printPreview(const Dataset &data, int n) {
    cout << "\n";
    for (auto &h : data.headers) cout << setw(12) << h << "\t";
    cout << "\n--------------------------------------------------------------\n";

    for (int i = 0; i < min(n, (int)data.rows.size()); i++) {
        for (auto &val : data.rows[i]) cout << setw(12) << val << "\t";
        cout << "\n";
    }
    cout << "--------------------------------------------------------------\n";
}

// Function to normalize column
void normalizeColumn(Dataset &data, const string &colName, int choice) {
    int colIndex = -1;
    for (size_t i = 0; i < data.headers.size(); i++) {
        if (data.headers[i] == colName) {
            colIndex = i;
            break;
        }
    }

    if (colIndex == -1) {
        cerr << "Column not found!" << endl;
        exit(1);
    }

    // Convert column to numbers
    vector<double> values;
    for (auto &row : data.rows) {
        values.push_back(stod(row[colIndex]));
    }

    double minVal = *min_element(values.begin(), values.end());
    double maxVal = *max_element(values.begin(), values.end());

    // Mean and Std for Z-score
    double sum = 0;
    for (double v : values) sum += v;
    double mean = sum / values.size();

    double sq_sum = 0;
    for (double v : values) sq_sum += (v - mean) * (v - mean);
    double stddev = sqrt(sq_sum / values.size());

    // Decimal normalization divisor
    double maxAbs = max(abs(minVal), abs(maxVal));
    int divisor = 1;
    while (maxAbs >= 1) {
        maxAbs /= 10;
        divisor *= 10;
    }

    // Apply chosen normalization
    for (size_t i = 0; i < data.rows.size(); i++) {
        double normVal = 0;
        if (choice == 1) { // Min-Max
            normVal = (values[i] - minVal) / (maxVal - minVal);
        } else if (choice == 2) { // Z-Score
            normVal = (values[i] - mean) / stddev;
        } else if (choice == 3) { // Decimal Scaling
            normVal = values[i] / (double)divisor;
        }
        ostringstream out;
        out << fixed << setprecision(4) << normVal; // keep 4 decimal places
        data.rows[i][colIndex] = out.str();
    }
}

int main() {
    string filename = "Iris.csv";
    Dataset data = readCSV(filename);

    cout << "Available columns:\n";
    for (auto &h : data.headers) {
        cout << h << " ";
    }
    cout << "\n\nEnter column name to normalize: ";
    string colName;
    cin >> colName;

    cout << "\nChoose normalization technique:\n";
    cout << "1. Min-Max Normalization\n";
    cout << "2. Z-Score Normalization\n";
    cout << "3. Decimal Scaling Normalization\n";
    cout << "Enter choice: ";
    int choice;
    cin >> choice;

    cout << "\n=== First 5 rows BEFORE normalization ===\n";
    printPreview(data, 5);

    normalizeColumn(data, colName, choice);

    cout << "\n=== First 5 rows AFTER normalization ===\n";
    printPreview(data, 5);

    writeCSV("normalized_output.csv", data);

    cout << "\nNormalization done! Output saved to normalized_output.csv\n";
    return 0;
}
