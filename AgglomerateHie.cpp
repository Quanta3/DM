#include <bits/stdc++.h>
using namespace std;

// Function to compute Euclidean distance between two points
double euclideanDistance(pair<double, double> a, pair<double, double> b) {
    return sqrt(pow(a.first - b.first, 2) + pow(a.second - b.second, 2));
}

// Function to find minimum distance pair between active clusters
pair<int, int> findMinPair(vector<vector<double>>& dist, vector<bool>& active) {
    double minDist = DBL_MAX;
    pair<int, int> minPair = {-1, -1};
    int n = dist.size();

    for (int i = 0; i < n; i++) {
        if (!active[i]) continue;
        for (int j = i + 1; j < n; j++) {
            if (!active[j]) continue;
            if (dist[i][j] < minDist) {
                minDist = dist[i][j];
                minPair = {i, j};
            }
        }
    }
    return minPair;
}

// Function to read points from CSV
vector<pair<double, double>> readPoints(const string& filename) {
    vector<pair<double, double>> points;
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Cannot open file " << filename << endl;
        exit(1);
    }

    auto trim = [](string& s) {
        s.erase(s.begin(), find_if(s.begin(), s.end(), [](unsigned char ch) { return !isspace(ch); }));
        s.erase(find_if(s.rbegin(), s.rend(), [](unsigned char ch) { return !isspace(ch); }).base(), s.end());
    };

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string x_str, y_str;
        if (getline(ss, x_str, ',') && getline(ss, y_str, ',')) {
            trim(x_str);
            trim(y_str);
            try {
                double x = stod(x_str);
                double y = stod(y_str);
                points.push_back({x, y});
            } catch (const invalid_argument&) {
                cerr << "Warning: skipping invalid row -> " << line << '\n';
            } catch (const out_of_range&) {
                cerr << "Warning: skipping out-of-range row -> " << line << '\n';
            }
        }
    }

    file.close();
    return points;
}

int main() {
    string filename = "points.csv";
    vector<pair<double, double>> points = readPoints(filename);
    if (points.empty()) {
        cerr << "Error: No valid points loaded from " << filename << '\n';
        return 1;
    }
    int n = points.size();

    // Initialize names P1, P2, ...
    vector<string> names;
    for (int i = 1; i <= n; i++) names.push_back("P" + to_string(i));

    // Compute distance matrix
    vector<vector<double>> dist(n, vector<double>(n, 0.0));
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            dist[i][j] = dist[j][i] = euclideanDistance(points[i], points[j]);
        }
    }


    vector<bool> active(n, true);
    vector<string> clusterNames = names;
    vector<int> clusterSize(n, 1);

    cout << "Select linkage method:\n"
         << "1. Single linkage\n"
         << "2. Complete linkage\n"
         << "3. Average linkage\n"
         << "Choice: ";
    int choice;
    if (!(cin >> choice)) {
        cin.clear();
        choice = 1;
    }
    enum class Linkage { Single, Complete, Average };
    Linkage linkage = Linkage::Single;
    string linkageName = "Single";
    if (choice == 2) {
        linkage = Linkage::Complete;
        linkageName = "Complete";
    } else if (choice == 3) {
        linkage = Linkage::Average;
        linkageName = "Average";
    }

    cout << fixed << setprecision(2);
    cout << "\nAgglomerative Hierarchical Clustering (" << linkageName << " Linkage)\n";
    cout << "--------------------------------------------------------\n";

    int currentClusters = n;
    int step = 1;

    while (currentClusters > 1) {
        auto [a, b] = findMinPair(dist, active);
        if (a == -1 || b == -1) break;

        double minDist = dist[a][b];
        cout << "Step " << step++ << ": Merge " << clusterNames[a]
             << " and " << clusterNames[b] << " at distance = " << minDist << "\n";

        // Merge cluster b into a
        clusterNames[a] = "(" + clusterNames[a] + "," + clusterNames[b] + ")";
        active[b] = false;
        currentClusters--;

        int sizeA = clusterSize[a];
        int sizeB = clusterSize[b];

        // Update distances for selected linkage
        for (int k = 0; k < n; k++) {
            if (!active[k] || k == a) continue;
            double distAK = dist[a][k];
            double distBK = dist[b][k];
            double updated = distAK;
            if (linkage == Linkage::Single) {
                updated = min(distAK, distBK);
            } else if (linkage == Linkage::Complete) {
                updated = max(distAK, distBK);
            } else {
                updated = ((distAK * sizeA) + (distBK * sizeB)) / (sizeA + sizeB);
            }
            dist[a][k] = dist[k][a] = updated;
        }
        clusterSize[a] += clusterSize[b];
        clusterSize[b] = 0;

        // Disable merged cluster
        for (int k = 0; k < n; k++) {
            dist[b][k] = dist[k][b] = DBL_MAX;
        }
    }

    int root = -1;
    for (int i = 0; i < n; i++) {
        if (active[i]) {
            root = i;
            break;
        }
    }

    if (root != -1)
        cout << "\nFinal Cluster: " << clusterNames[root] << endl;
    else
        cout << "\nNo clusters formed.\n";
    return 0;
}
