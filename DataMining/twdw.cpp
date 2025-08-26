#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Structure for dataset
struct Record {
    string product;
    string region;
    int sales;
};

// Function to calculate T-weight and D-weight
pair<double, double> calculate_weights(vector<Record> &data, string product, string region) {
    double total_region_sales = 0;
    double product_region_sales = 0;
    double total_product_sales = 0;

    // Calculate totals
    for (auto &r : data) {
        if (r.region == region) {
            total_region_sales += r.sales;
        }
        if (r.product == product) {
            total_product_sales += r.sales;
            if (r.region == region) {
                product_region_sales += r.sales;
            }
        }
    }

    // T-weight
    double t_weight = (total_region_sales > 0) ? (product_region_sales / total_region_sales) : 0;

    // D-weight
    double d_weight = (total_product_sales > 0) ? (product_region_sales / total_product_sales) : 0;

    return {t_weight, d_weight};
}

int main() {
    // Example sales dataset
    vector<Record> data = {
        {"Laptop", "North", 20},
        {"Laptop", "South", 15},
        {"Mobile", "North", 30},
        {"Mobile", "South", 25},
        {"Tablet", "North", 10},
        {"Tablet", "South", 5}
    };

    // Example 1: Mobile in North
    auto [t1, d1] = calculate_weights(data, "Mobile", "North");
    cout << "T-weight (Mobile, North): " << t1 << endl;
    cout << "D-weight (Mobile, North): " << d1 << endl;

    // Example 2: Laptop in South
    auto [t2, d2] = calculate_weights(data, "Laptop", "South");
    cout << "T-weight (Laptop, South): " << t2 << endl;
    cout << "D-weight (Laptop, South): " << d2 << endl;

    return 0;
}
