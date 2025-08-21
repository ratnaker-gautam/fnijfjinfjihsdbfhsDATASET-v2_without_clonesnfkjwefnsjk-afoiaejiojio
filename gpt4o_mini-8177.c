//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int start;
    int finish;
} Activity;

// Comparator function for qsort
int compare(const void* a, const void* b) {
    Activity* activityA = (Activity*)a;
    Activity* activityB = (Activity*)b;
    return activityA->finish - activityB->finish;
}

// Function to select the maximum number of activities
void selectActivities(Activity activities[], int n) {
    // Sort activities based on their finish times
    qsort(activities, n, sizeof(Activity), compare);
    
    // The first activity always gets selected
    printf("Selected activities:\n");
    int lastFinishTime = activities[0].finish;
    printf("Activity[%d]: Start = %d, Finish = %d\n", 0, activities[0].start, activities[0].finish);

    // Iterate through the activities
    for (int i = 1; i < n; i++) {
        // If this activity starts after or when the last selected activity finishes
        if (activities[i].start >= lastFinishTime) {
            printf("Activity[%d]: Start = %d, Finish = %d\n", i, activities[i].start, activities[i].finish);
            lastFinishTime = activities[i].finish; // Update the end time
        }
    }
}

int main() {
    // Number of activities
    int n = 9;
    
    // Example set of activities
    Activity activities[] = {
        {0, 6}, {1, 4}, {3, 5}, {5, 7},
        {3, 9}, {5, 9}, {6, 8}, {7, 9}, {8, 9}
    };

    // Function call to select activities
    selectActivities(activities, n);
    
    return 0;
}