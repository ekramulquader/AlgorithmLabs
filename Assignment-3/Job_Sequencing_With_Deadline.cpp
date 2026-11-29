#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Job {
    char id;
    int deadline;
    int profit;
};

// Sort jobs by descending profit
bool compare(Job a, Job b) {
    return a.profit > b.profit;
}

int main() {

    vector<Job> jobs = {
        {'A', 2, 100},
        {'B', 1, 19},
        {'C', 2, 27},
        {'D', 1, 25},
        {'E', 3, 15}
    };

    // Step 1: Sort jobs by profit
    sort(jobs.begin(), jobs.end(), compare);

    // Step 2: Find maximum deadline
    int maxDeadline = 0;

    for (int i = 0; i < jobs.size(); i++) {
        maxDeadline = max(maxDeadline, jobs[i].deadline);
    }

    // Step 3: Initialize time slots
    vector<char> slots(maxDeadline, '-');

    int totalProfit = 0;
    int jobCount = 0;

    // Step 4: Schedule jobs
    for (int i = 0; i < jobs.size(); i++) {

        // Find latest available slot
        for (int j = jobs[i].deadline - 1; j >= 0; j--) {

            if (slots[j] == '-') {

                slots[j] = jobs[i].id;
                totalProfit += jobs[i].profit;
                jobCount++;

                break;
            }
        }
    }

    // Step 5: Display results
    cout << "Scheduled Jobs: ";

    for (int i = 0; i < slots.size(); i++) {
        if (slots[i] != '-') {
            cout << slots[i] << " ";
        }
    }

    cout << "\nTotal Jobs: " << jobCount;
    cout << "\nMaximum Profit: " << totalProfit;

    return 0;
}
