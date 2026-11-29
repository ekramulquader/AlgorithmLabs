
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Structure to store item details
struct Item {
    int value;
    int weight;
};

// Compare items based on value/weight ratio
bool compare(Item a, Item b) {
    double r1 = (double)a.value / a.weight;
    double r2 = (double)b.value / b.weight;

    return r1 > r2;
}

double fractionalKnapsack(int W, vector<Item>& items) {

    // Step 1: Sort items in descending order of ratio
    sort(items.begin(), items.end(), compare);

    double totalValue = 0.0;

    // Step 2: Traverse the sorted items
    for (int i = 0; i < items.size(); i++) {

        // Step 3: If complete item fits
        if (items[i].weight <= W) {

            W -= items[i].weight;
            totalValue += items[i].value;
        }

        // Step 4: Otherwise, take the fraction that fits
        else {

            totalValue +=
                ((double)items[i].value / items[i].weight) * W;

            W = 0;
            break;
        }
    }

    return totalValue;
}

int main() {

    int W = 50;

    vector<Item> items = {
        {60, 10},
        {100, 20},
        {120, 30}
    };

    double result = fractionalKnapsack(W, items);

    cout << "Maximum Profit: " << result << endl;

    return 0;
}
