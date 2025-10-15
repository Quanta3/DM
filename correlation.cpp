#include <bits/stdc++.h>
using namespace std;

// Function to calculate Pearson correlation coefficient between two binary variables
double correlationCoefficient(vector<int> X, vector<int> Y) {
    int n = X.size();
    double sumX = 0, sumY = 0, sumXY = 0;
    double squareSumX = 0, squareSumY = 0;

    for (int i = 0; i < n; i++) {
        sumX += X[i];
        sumY += Y[i];
        sumXY += X[i] * Y[i];
        squareSumX += X[i] * X[i];
        squareSumY += Y[i] * Y[i];
    }

    double numerator = n * sumXY - sumX * sumY;
    double denominator = sqrt((n * squareSumX - sumX * sumX) *
                              (n * squareSumY - sumY * sumY));

    if (denominator == 0)
        return 0; // avoid divide by zero

    return numerator / denominator;
}

int main() {
    ifstream file("data.csv");
    if (!file.is_open()) {
        cerr << "Error: Could not open data.csv\n";
        return 1;
    }

    string line;
    vector<vector<string>> transactions;
    set<string> uniqueItems;

    // --- Read CSV data ---
    while (getline(file, line)) {
        stringstream ss(line);
        string cell;
        vector<string> row;
        while (getline(ss, cell, ',')) {
            // remove spaces if any
            cell.erase(remove_if(cell.begin(), cell.end(), ::isspace), cell.end());
            if (!cell.empty()) {
                row.push_back(cell);
                uniqueItems.insert(cell);
            }
        }
        if (!row.empty())
            transactions.push_back(row);
    }
    file.close();

    vector<string> items(uniqueItems.begin(), uniqueItems.end());
    int n = transactions.size();

    // --- Create binary matrix (transactions × items) ---
    vector<vector<int>> matrix(n, vector<int>(items.size(), 0));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < items.size(); j++) {
            if (find(transactions[i].begin(), transactions[i].end(), items[j]) != transactions[i].end())
                matrix[i][j] = 1;
        }
    }

    // --- Compute correlation between each pair of items ---
    map<pair<string, string>, double> correlationMap;

    ofstream out("correlation_output.csv");
    out << "Item1,Item2,Correlation,Relation\n";

    cout << fixed << setprecision(3);
    cout << "Computing correlations...\n\n";

    for (int i = 0; i < items.size(); i++) {
        for (int j = i + 1; j < items.size(); j++) {
            vector<int> X, Y;
            for (int k = 0; k < n; k++) {
                X.push_back(matrix[k][i]);
                Y.push_back(matrix[k][j]);
            }
            double corr = correlationCoefficient(X, Y);
            correlationMap[{items[i], items[j]}] = corr;

            string relation = (corr > 0) ? "Positive" : (corr < 0 ? "Negative" : "No relation");

            out << items[i] << "," << items[j] << "," << corr << "," << relation << "\n";
        }
    }

    out.close();
    cout<<"Items : ";
    for(auto i : uniqueItems)cout<<i<<" ";
    cout<<endl;
    cout << "Correlation data saved to correlation_output.csv\n\n";

    // --- User query interface ---
    string itemA, itemB;
    while (true) {
        cout << "Enter first item (or 'exit' to quit): ";
        cin >> itemA;
        if (itemA == "exit") break;

        cout << "Enter second item: ";
        cin >> itemB;
        if (itemB == "exit") break;

        bool found = false;
        for (auto &p : correlationMap) {
            if ((p.first.first == itemA && p.first.second == itemB) ||
                (p.first.first == itemB && p.first.second == itemA)) {
                double corr = p.second;
                cout << "Correlation between " << itemA << " and " << itemB
                     << " = " << corr << " ("
                     << ((corr > 0) ? "Positive" : (corr < 0 ? "Negative" : "No relation"))
                     << ")\n\n";
                found = true;
                break;
            }
        }

        if (!found)
            cout << "No correlation data found for that pair.\n\n";
    }

    return 0;
}
