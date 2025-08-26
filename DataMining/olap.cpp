#include <bits/stdc++.h>
using namespace std;

struct Sales {
    string date;
    string product;
    string city;
    string state;
    int sales_amount;
    int quantity;
};

// Helper to split Year and Month from Date (yyyy-mm-dd)
pair<int,int> getYearMonth(string date) {
    int year = stoi(date.substr(0,4));
    int month = stoi(date.substr(5,2));
    return {year, month};
}

// ---------------------------
// Base Cube (Product × State)
// ---------------------------
void baseCube(vector<Sales> &data) {
    map<pair<string,string>, int> cube;
    for(auto &s : data){
        cube[{s.product, s.state}] += s.sales_amount;
    }
    cout << "Base Cube (Product × State):\n";
    for(auto &p : cube){
        cout << "Product: " << p.first.first << "\t| State: " << p.first.second
             << "\t| Sales: " << p.second << "\n";
    }
    cout << "\n";
}

// ---------------------------
// Slice (Year=2024)
// ---------------------------
void sliceYear(vector<Sales> &data, int yearFilter) {
    cout << "Slice (Year=" << yearFilter << "):\n";
    for(auto &s : data){
        auto [year, month] = getYearMonth(s.date);
        if(year==yearFilter){
            cout << s.product << "\t| " << s.city << "\t| " << s.state
                 << "\t| " << s.sales_amount << "\n";
        }
    }
    cout << "\n";
}

// ---------------------------
// Dice (Laptop/Phone in Mumbai/Pune)
// ---------------------------
void dice(vector<Sales> &data) {
    cout << "Dice (Laptop/Phone in Mumbai/Pune):\n";
    for(auto &s : data){
        if((s.product=="Laptop" || s.product=="Phone") &&
           (s.city=="Mumbai" || s.city=="Pune")){
            cout << s.product << "\t| " << s.city << "\t| " << s.sales_amount << "\n";
        }
    }
    cout << "\n";
}

// ---------------------------
// Roll-Up (City → State)
// ---------------------------
void rollUp(vector<Sales> &data) {
    cout << "Roll-Up (City → State):\n";
    map<string,int> rollup;
    for(auto &s : data){
        rollup[s.state] += s.sales_amount;
    }
    for(auto &p : rollup){
        cout << "State: " << p.first << "\t| Total Sales: " << p.second << "\n";
    }
    cout << "\n";
}

// ---------------------------
// Drill-Down (Year → Month)
// ---------------------------
void drillDown(vector<Sales> &data) {
    cout << "Drill-Down (Year → Month):\n";
    map<pair<int,int>, int> drill;
    for(auto &s : data){
        auto [year, month] = getYearMonth(s.date);
        drill[{year,month}] += s.sales_amount;
    }
    for(auto &p : drill){
        cout << "Year: " << p.first.first << "\t| Month: " << p.first.second
             << "\t| Sales: " << p.second << "\n";
    }
    cout << "\n";
}

// ---------------------------
// Pivot (Product × City)
// ---------------------------
void pivot(vector<Sales> &data) {
    cout << "Pivot (Product × City):\n";
    map<pair<string,string>, int> pv;
    for(auto &s : data){
        pv[{s.product, s.city}] += s.sales_amount;
    }
    for(auto &p : pv){
        cout << "Product: " << p.first.first << "\t| City: " << p.first.second
             << "\t| Sales: " << p.second << "\n";
    }
    cout << "\n";
}


// ---------------------------
// Print Sales Data
// ---------------------------
void print(vector<Sales> &data) {
    cout << "Date\t\tProduct\t\tCity\t\tState\t\tSales\tQuantity\n";
    cout << "--------------------------------------------------------------------------\n";
    for(auto &s : data){
        cout << s.date << "\t"
             << s.product << "\t\t"
             << s.city << "\t\t"
             << s.state << "\t\t"
             << s.sales_amount << "\t"
             << s.quantity << "\n";
    }
    cout << "\n";
}


int main() {
    // ---------------------------
    // Dataset
    // ---------------------------
    vector<Sales> data = {
        {"2024-01-05","Laptop","Mumbai","Maharashtra",80000,10},
        {"2024-01-10","Phone","Mumbai","Maharashtra",20000,30},
        {"2024-02-15","Laptop","Pune","Maharashtra",75000,8},
        {"2024-02-18","Tablet","Pune","Maharashtra",30000,15},
        {"2024-03-01","Phone","Nagpur","Maharashtra",25000,25},
        {"2024-03-10","Laptop","Mumbai","Maharashtra",85000,12},
        {"2024-03-15","Tablet","Pune","Maharashtra",40000,20}
    };

    // Function calls
    print(data);
    baseCube(data);
    sliceYear(data, 2024);
    dice(data);
    rollUp(data);
    drillDown(data);
    pivot(data);

    return 0;
}
