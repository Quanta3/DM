#include <bits/stdc++.h>
using namespace std;

// Structure to hold one training instance
struct Instance {
    string outlook, temperature, humidity, wind, play;
};

int main() {
    vector<Instance> data;
    ifstream file("classifier_input.csv");
    if (!file.is_open()) {
        cerr << "Error: Unable to open classifier_input.csv\n";
        return 1;
    }
    string line;
    auto trim = [](string &s) {
        s.erase(s.begin(), find_if(s.begin(), s.end(), [](unsigned char ch) { return !isspace(ch); }));
        s.erase(find_if(s.rbegin(), s.rend(), [](unsigned char ch) { return !isspace(ch); }).base(), s.end());
    };
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Instance inst;
        if (!getline(ss, inst.outlook, ',')) continue;
        if (!getline(ss, inst.temperature, ',')) continue;
        if (!getline(ss, inst.humidity, ',')) continue;
        if (!getline(ss, inst.wind, ',')) continue;
        if (!getline(ss, inst.play, ',')) continue;
        trim(inst.outlook);
        trim(inst.temperature);
        trim(inst.humidity);
        trim(inst.wind);
        trim(inst.play);
        data.push_back(inst);
    }
    file.close();
    if (data.empty()) {
        cerr << "Error: No training data available.\n";
        return 1;
    }

    string outlook, temperature, humidity, wind;
    cout << "Weather - ";
    getline(cin >> ws, outlook);
    cout << "Temperature - ";
    getline(cin, temperature);
    cout << "Humidity - ";
    getline(cin, humidity);
    cout << "Wind - ";
    getline(cin, wind);

    // Count priors
    double yesCount = 0, noCount = 0;
    for (auto &d : data) {
        if (d.play == "Yes") yesCount++;
        else noCount++;
    }
    if (yesCount == 0 || noCount == 0) {
        cerr << "Error: Training data must contain both classes.\n";
        return 1;
    }
    double total = data.size();
    double pYes = yesCount / total;
    double pNo = noCount / total;

    // Likelihood counts
    auto count = [&](string attr, string value, string label) {
        int c = 0;
        for (auto &d : data) {
            if (d.play == label) {
                if ((attr == "outlook" && d.outlook == value) ||
                    (attr == "temperature" && d.temperature == value) ||
                    (attr == "humidity" && d.humidity == value) ||
                    (attr == "wind" && d.wind == value)) {
                    c++;
                }
            }
        }
        return c;
    };

    // Likelihoods for Yes and No
    double outlook_yes = count("outlook", outlook, "Yes") / yesCount;
    double temp_yes = count("temperature", temperature, "Yes") / yesCount;
    double hum_yes = count("humidity", humidity, "Yes") / yesCount;
    double wind_yes = count("wind", wind, "Yes") / yesCount;

    double outlook_no = count("outlook", outlook, "No") / noCount;
    double temp_no = count("temperature", temperature, "No") / noCount;
    double hum_no = count("humidity", humidity, "No") / noCount;
    double wind_no = count("wind", wind, "No") / noCount;

    // Posterior probabilities (unnormalized)
    double pYes_given_X = pYes * outlook_yes * temp_yes * hum_yes * wind_yes;
    double pNo_given_X = pNo * outlook_no * temp_no * hum_no * wind_no;

    cout << fixed << setprecision(6);
    cout << "P(Yes|X) = " << pYes_given_X << endl;
    cout << "P(No|X)  = " << pNo_given_X << endl;

    if (pYes_given_X > pNo_given_X)
        cout << "\n=> The instance is classified as: YES (PlayTennis = Yes)" << endl;
    else
        cout << "\n=> The instance is classified as: NO (PlayTennis = No)" << endl;

    return 0;
}
