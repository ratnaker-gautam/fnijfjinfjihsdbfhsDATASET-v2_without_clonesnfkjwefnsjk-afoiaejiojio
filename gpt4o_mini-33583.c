//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: automated
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int start;
    int finish;
} Activity;

// Comparison function to sort activities based on their finish times
int compare(const void *a, const void *b) {
    Activity *activityA = (Activity *)a;
    Activity *activityB = (Activity *)b;
    return activityA->finish - activityB->finish;
}

// Function to select the maximum number of activities
void selectActivities(Activity activities[], int n) {
    // Sort activities based on finish times
    qsort(activities, n, sizeof(Activity), compare);
    
    printf("Selected Activities:\n");
    
    // The first activity always gets selected
    int lastFinishTime = activities[0].finish;
    printf("Activity [%d, %d]\n", activities[0].start, activities[0].finish);
    
    // Iterate over the rest of the activities
    for (int i = 1; i < n; i++) {
        if (activities[i].start >= lastFinishTime) {
            // Select this activity
            printf("Activity [%d, %d]\n", activities[i].start, activities[i].finish);
            lastFinishTime = activities[i].finish; // Update last finish time
        }
    }
}

// Driver function
int main() {
    // Example input: Array of activities with start and finish times
    Activity activities[] = {
        {0, 6},
        {1, 4},
        {3, 5},
        {5, 7},
        {3, 9},
        {5, 9},
        {6, 10},
        {8, 11},
        {8, 12},
        {2, 14},
        {12, 16}
    };

    int n = sizeof(activities) / sizeof(activities[0]);
    
    printf("Total number of activities: %d\n", n);
    selectActivities(activities, n);
    
    return 0;
}