#include <bits/stdc++.h>
using namespace std;

void generateCombinations(vector<string> &items, int k, int start,
                          vector<string> &current, vector<vector<string>> &result) {
    if ((int)current.size() == k) {
        result.push_back(current);
        return;
    }
    for (int i = start; i < items.size(); i++) {
        current.push_back(items[i]);
        generateCombinations(items, k, i + 1, current, result);
        current.pop_back();
    }
}

int countSupport(vector<vector<string>> &transactions, vector<string> &itemset) {
    int count = 0;
    for (auto &t : transactions) {
        bool present = true;
        for (auto &item : itemset)
            if (find(t.begin(), t.end(), item) == t.end())
                present = false;
        if (present)
            count++;
    }
    return count;
}

double calculateConfidence(vector<vector<string>> &transactions,
                           vector<string> &X, vector<string> &Y) {
    vector<string> XY = X;
    XY.insert(XY.end(), Y.begin(), Y.end());
    int supXY = countSupport(transactions, XY);
    int supX = countSupport(transactions, X);
    if (supX == 0)
        return 0.0;
    return (double)supXY / supX;
}

int main() {
    ifstream file("data.csv");
    string line;
    vector<vector<string>> transactions;
    set<string> st;

    while (getline(file, line)) {
        stringstream ss(line);
        string cell;
        vector<string> row;
        while (getline(ss, cell, ',')) {
            st.insert(cell);
            row.push_back(cell);
        }
        transactions.push_back(row);
    }

    vector<string> items(st.begin(), st.end());

    double minSupportPercent;
    double minConfidencePercent;
    cout << "Enter minimum support (%): ";
    cin >> minSupportPercent;
    cout << "Enter minimum confidence : ";
    cin >> minConfidencePercent;

    int minSupport = ceil((minSupportPercent / 100.0) * transactions.size());

    cout << "\nMinimum Support Count = " << minSupport << endl;

    map<vector<string>, int> freq;
    vector<vector<string>> allFrequent;

    for (int k = 1; k <= items.size(); k++) {
        vector<vector<string>> itemSets;
        vector<string> current;
        generateCombinations(items, k, 0, current, itemSets);

        bool found = false;
        for (auto &set : itemSets) {
            int supportCount = countSupport(transactions, set);
            if (supportCount >= minSupport) {
                freq[set] = supportCount;
                allFrequent.push_back(set);
                found = true;
            }
        }
        if (!found)
            break;
    }

    cout << "\nFrequent Itemsets:\n";
    map<int, vector<pair<vector<string>, int>>> grouped;
    for (auto &entry : freq)
        grouped[entry.first.size()].push_back(entry);
    for (auto &entry : grouped) {
        cout << "Size " << entry.first << ":\n";
        for (auto &itemInfo : entry.second) {
            cout << "{ ";
            for (auto &it : itemInfo.first)
                cout << it << " ";
            cout << "} -> Support: " << itemInfo.second << '\n';
        }
        cout<<endl;
    }

    cout << "\nAssociation Rules (Confidence >= 50%):\n";
    for (auto &pair : freq) {
        vector<string> itemset = pair.first;
        if (itemset.size() < 2)
            continue;

        for (int i = 1; i < itemset.size(); i++) {
            vector<vector<string>> subsets;
            vector<string> cur;
            generateCombinations(itemset, i, 0, cur, subsets);

            for (auto &X : subsets) {
                vector<string> Y;
                for (auto &item : itemset)
                    if (find(X.begin(), X.end(), item) == X.end())
                        Y.push_back(item);

                double conf = calculateConfidence(transactions, X, Y) * 100;
                if (conf >= minConfidencePercent) {
                    cout << "{ ";
                    for (auto &x : X)
                        cout << x << " ";
                    cout << "} => { ";
                    for (auto &y : Y)
                        cout << y << " ";
                    cout << "} (Confidence: " << fixed << setprecision(2) << conf << "%)\n";
                }
            }
        }
    }

    return 0;
}
