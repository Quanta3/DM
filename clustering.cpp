#include <bits/stdc++.h>
using namespace std;

// Function to compute Euclidean distance between two points
double distance(pair<double, double> a, pair<double, double> b) {
    return sqrt(pow(a.first - b.first, 2) + pow(a.second - b.second, 2));
}

int main() {
    ifstream file("points.csv");
    if (!file.is_open()) {
        cerr << "Error: Could not open points.csv\n";
        return 1;
    }

    string line;
    vector<pair<double, double>> points;

    // Skip header line if present
    getline(file, line);

    // Read x,y pairs from CSV
    while (getline(file, line)) {
        stringstream ss(line);
        string xStr, yStr;
        getline(ss, xStr, ',');
        getline(ss, yStr, ',');
        if (xStr.empty() || yStr.empty()) continue;
        points.push_back({stod(xStr), stod(yStr)});
    }
    file.close();

    int n = points.size();
    int K;
    cout << "Enter number of clusters (K): ";
    cin >> K;

    if (K <= 0 || K > n) {
        cerr << "Invalid number of clusters.\n";
        return 1;
    }

    // Randomly select initial centroids
    srand(time(0));
    vector<pair<double, double>> centroids;
    unordered_set<int> chosen;
    while (centroids.size() < K) {
        int idx = rand() % n;
        if (chosen.insert(idx).second)
            centroids.push_back(points[idx]);
    }

    vector<int> labels(n, -1);
    bool changed = true;
    int iterations = 0;

    cout << "\nRunning K-Means clustering...\n";

    // Repeat until convergence or max iterations
    while (changed && iterations < 100) {
        changed = false;
        iterations++;

        // Assign each point to the nearest centroid
        for (int i = 0; i < n; i++) {
            double minDist = DBL_MAX;
            int cluster = -1;
            for (int j = 0; j < K; j++) {
                double d = distance(points[i], centroids[j]);
                if (d < minDist) {
                    minDist = d;
                    cluster = j;
                }
            }
            if (labels[i] != cluster) {
                labels[i] = cluster;
                changed = true;
            }
        }

        // Recalculate centroids
        vector<double> sumX(K, 0), sumY(K, 0);
        vector<int> count(K, 0);

        for (int i = 0; i < n; i++) {
            int c = labels[i];
            sumX[c] += points[i].first;
            sumY[c] += points[i].second;
            count[c]++;
        }

        for (int j = 0; j < K; j++) {
            if (count[j] > 0)
                centroids[j] = {sumX[j] / count[j], sumY[j] / count[j]};
        }
    }

    cout << "\nConverged after " << iterations << " iterations.\n";

    // --- Save results to CSV file ---
    ofstream out("cluster_output.csv");
    out << "x,y,cluster\n";
    for (int i = 0; i < n; i++) {
        out << points[i].first << "," << points[i].second << "," << labels[i] << "\n";
    }
    out.close();

    cout << "Cluster results saved to cluster_output.csv\n\n";

    // --- Display cluster centroids ---
    cout << "Final Centroids:\n";
    for (int j = 0; j < K; j++) {
        cout << "Cluster " << j << " -> (" << centroids[j].first << ", " << centroids[j].second << ")\n";
    }

    return 0;
}
