//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a task
typedef struct Task {
    int id;
    int deadline;
    int profit;
} Task;

// Function to compare tasks based on their deadlines
int compareTasks(const void *a, const void *b) {
    const Task *task1 = (const Task *)a;
    const Task *task2 = (const Task *)b;
    return task1->deadline - task2->deadline;
}

// Function to find the maximum profit by selecting tasks using a greedy algorithm
int maxProfit(Task tasks[], int n) {
    // Sort tasks in ascending order of their deadlines
    qsort(tasks, n, sizeof(Task), compareTasks);

    // Initialize the profit to 0
    int profit = 0;

    // Create an array to store the selected tasks
    int selected[n];
    memset(selected, 0, sizeof(selected));

    // Iterate over tasks and select the task with the highest profit that doesn't conflict with any previously selected task
    for (int i = 0; i < n; i++) {
        int j = i;
        while (j >= 0 && tasks[j].deadline >= tasks[i].deadline && selected[j] == 0) {
            j--;
        }
        if (j >= 0 && tasks[j].deadline == tasks[i].deadline) {
            selected[i] = 1;
            profit += tasks[i].profit;
        }
    }

    // Return the maximum profit
    return profit;
}

// Main function
int main() {
    // Initialize the tasks
    Task tasks[] = {
        {1, 4, 5},
        {2, 2, 10},
        {3, 1, 2},
        {4, 1, 15},
        {5, 3, 8}
    };

    int n = sizeof(tasks) / sizeof(tasks[0]);

    // Find the maximum profit
    int max_profit = maxProfit(tasks, n);

    // Print the maximum profit
    printf("The maximum profit is: %d\n", max_profit);

    return 0;
}