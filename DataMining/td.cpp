#include <bits/stdc++.h>
using namespace std;

struct Record {
    string player;
    string opening;
};

vector<Record> loadCSV(string filename) {
    vector<Record> data;
    ifstream file(filename);
    string line;

    getline(file, line); // skip header
    while (getline(file, line)) {
        stringstream ss(line);
        string player, opening;

        getline(ss, player, ',');
        getline(ss, opening, ',');

        data.push_back({player, opening});
    }
    return data;
}

double computeTWeight(const vector<Record>& data, string player, string opening) {
    int total = 0, count = 0;
    for (auto &r : data) {
        if (r.player == player) {
            total++;
            if (r.opening == opening) count++;
        }
    }
    return (total > 0) ? (double)count / total : 0.0;
}

double computeDWeight(const vector<Record>& data, string player, string opening) {
    // Find other player
    string other = "";
    for (auto &r : data) {
        if (r.player != player) {
            other = r.player;
            break;
        }
    }
    double t1 = computeTWeight(data, player, opening);
    double t2 = computeTWeight(data, other, opening);
    return t1 - t2;
}

void solve(const vector<Record>& data) {
    int choice;
    cout << "Choose option:\n1. T-weight\n2. D-weight\nEnter: ";
    cin >> choice;

    string player, opening;
    cout << "Enter Player (Carlsen/Anand): ";
    cin >> player;
    cout << "Enter Opening (Sicilian/French/Caro-Kann): ";
    cin >> opening;

    if (choice == 1) {
        double tw = computeTWeight(data, player, opening);
        cout << "T-weight(" << opening << ", " << player << ") = " << tw << endl;
    } else if (choice == 2) {
        double dw = computeDWeight(data, player, opening);
        cout << "D-weight(" << opening << ", " << player << ") = " << dw << endl;
    } else {
        cout << "Invalid choice!" << endl;
    }
}

int main() {
    vector<Record> data = loadCSV("chess.csv");
    solve(data);
    return 0;
}

