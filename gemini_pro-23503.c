//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Activity Structure
typedef struct Activity {
    int start;
    int end;
} Activity;

// Function to compare activities based on their finish times
int compareActivities(const void* a, const void* b) {
    Activity* activity1 = (Activity*)a;
    Activity* activity2 = (Activity*)b;
    return activity1->end - activity2->end;
}

// Greedy Algorithm to find the maximum number of non-overlapping activities
int maxActivities(Activity activities[], int n) {
    // Sort activities based on their finish times
    qsort(activities, n, sizeof(Activity), compareActivities);

    int i, count = 1;
    int lastActivity = activities[0].end;

    // Iterate over the remaining activities
    for (i = 1; i < n; i++) {
        // If the current activity doesn't overlap with the last activity
        if (activities[i].start >= lastActivity) {
            count++;
            lastActivity = activities[i].end;
        }
    }

    return count;
}

int main() {
    // Initialize the activities
    Activity activities[] = {
        {1, 4},
        {3, 5},
        {0, 6},
        {5, 7},
        {3, 9},
        {5, 9}
    };

    int n = sizeof(activities) / sizeof(activities[0]);

    // Find the maximum number of non-overlapping activities
    int maxCount = maxActivities(activities, n);

    printf("Maximum number of non-overlapping activities: %d\n", maxCount);

    return 0;
}