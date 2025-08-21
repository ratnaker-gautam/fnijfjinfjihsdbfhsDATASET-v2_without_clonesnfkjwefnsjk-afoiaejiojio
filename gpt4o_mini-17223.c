//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

// Structure to represent an activity
struct Activity {
    int start;
    int end;
};

// Comparator function to sort activities based on their end time
int compare(const void *a, const void *b) {
    struct Activity *activity1 = (struct Activity *)a;
    struct Activity *activity2 = (struct Activity *)b;
    return activity1->end - activity2->end;
}

// Function to select the maximum number of activities
void activitySelection(struct Activity activities[], int n) {
    // Sort activities by their finishing times
    qsort(activities, n, sizeof(struct Activity), compare);

    printf("Selected Activities:\n");
    
    // The first activity always gets selected
    int lastSelectedIndex = 0;
    printf("Activity [%d]: Start = %d, End = %d\n", 
            lastSelectedIndex, activities[lastSelectedIndex].start, activities[lastSelectedIndex].end);
    
    // Traverse through the remaining activities
    for (int i = 1; i < n; i++) {
        // If the start time of this activity is greater than or equal to
        // the end time of the last selected activity, select it
        if (activities[i].start >= activities[lastSelectedIndex].end) {
            lastSelectedIndex = i; // Update last selected index
            printf("Activity [%d]: Start = %d, End = %d\n", 
                    lastSelectedIndex, activities[lastSelectedIndex].start, activities[lastSelectedIndex].end);
        }
    }
}

// Main function: to run the activity selection program
int main() {
    // An example list of activities with their start and end times
    struct Activity activities[] = {
        {1, 3},
        {2, 5},
        {4, 6},
        {5, 7},
        {8, 9},
        {5, 9}
    };

    int n = sizeof(activities) / sizeof(activities[0]);
    
    // Invoke the activity selection function
    activitySelection(activities, n);

    return 0;
}