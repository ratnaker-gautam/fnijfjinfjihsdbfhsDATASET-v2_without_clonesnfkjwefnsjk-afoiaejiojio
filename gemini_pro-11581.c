//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

// Custom data structure to represent an activity
typedef struct Activity {
    int start;
    int finish;
} Activity;

// Function to compare two activities based on their finish times
int compareActivities(const void *a, const void *b) {
    const Activity *activity1 = (const Activity *)a;
    const Activity *activity2 = (const Activity *)b;
    return activity1->finish - activity2->finish;
}

// Function to find the maximum number of non-overlapping activities
int maxActivities(Activity activities[], int n) {
    // Sort the activities based on their finish times in ascending order
    qsort(activities, n, sizeof(Activity), compareActivities);

    // Initialize a variable to keep track of the current activity
    int currentActivity = 0;

    // Initialize a variable to keep track of the count of non-overlapping activities
    int count = 1;

    // Iterate over the remaining activities
    for (int i = 1; i < n; i++) {
        // If the current activity does not overlap with the ith activity, then increment the count and update the current activity
        if (activities[i].start >= activities[currentActivity].finish) {
            count++;
            currentActivity = i;
        }
    }

    // Return the count of non-overlapping activities
    return count;
}

int main() {
    // Create an array of activities
    Activity activities[] = {
        {1, 4},
        {3, 5},
        {0, 6},
        {5, 7},
        {3, 9},
        {5, 9},
        {6, 10},
        {8, 11},
        {8, 12},
        {2, 14},
        {12, 16}
    };

    // Find the maximum number of non-overlapping activities
    int n = sizeof(activities) / sizeof(activities[0]);
    int result = maxActivities(activities, n);

    // Print the result
    printf("The maximum number of non-overlapping activities is: %d\n", result);

    return 0;
}