#include <bits/stdc++.h>
using namespace std;

// Function to calculate median of a sorted vector
double median(vector<int> v) {
    int n = v.size();
    if (n % 2 == 0)
        return (v[n/2 - 1] + v[n/2]) / 2.0;
    else
        return v[n/2];
}

int main() {
    // Example dataset
    vector<int> data = {7, 15, 36, 39, 40, 41, 42, 43, 47, 49};

    // Sort the dataset
    sort(data.begin(), data.end());
    int n = data.size();

    // Minimum and Maximum
    int minimum = data.front();
    int maximum = data.back();

    // Median (Q2)
    double q2 = median(data);

    // Lower half for Q1
    vector<int> lower(data.begin(), data.begin() + n/2);
    double q1 = median(lower);

    // Upper half for Q3
    vector<int> upper;
    if (n % 2 == 0)
        upper = vector<int>(data.begin() + n/2, data.end());
    else
        upper = vector<int>(data.begin() + n/2 + 1, data.end());
    double q3 = median(upper);

    // Display results
    cout << "Five Number Summary:" << endl;
    cout << "Minimum = " << minimum << endl;
    cout << "Q1      = " << q1 << endl;
    cout << "Median  = " << q2 << endl;
    cout << "Q3      = " << q3 << endl;
    cout << "Maximum = " << maximum << endl;

    return 0;
}
