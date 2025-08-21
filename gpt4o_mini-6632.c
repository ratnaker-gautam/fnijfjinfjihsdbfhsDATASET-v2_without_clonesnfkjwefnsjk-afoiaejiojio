//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

// Structure to represent an activity
struct Activity {
    int start;
    int finish;
};

// Function to compare two activities according to their finish time
int compare(const void *a, const void *b) {
    return ((struct Activity *)a)->finish - ((struct Activity *)b)->finish;
}

// Function that implements the greedy algorithm for activity selection
void activitySelection(struct Activity activities[], int n) {
    // Sort activities by finish time
    qsort(activities, n, sizeof(activities[0]), compare);

    // The first activity always gets selected
    int i = 0;
    printf("Selected activities: (%d, %d)\n", activities[i].start, activities[i].finish);
    
    // Iterate through the rest of the activities
    for (int j = 1; j < n; j++) {
        // If this activity starts after or when the last selected activity finishes
        if (activities[j].start >= activities[i].finish) {
            printf("Selected activities: (%d, %d)\n", activities[j].start, activities[j].finish);
            i = j; // Update the last selected activity
        }
    }
}

// Driver program to test the activity selection function
int main() {
    struct Activity activities[] = {
        {0, 6},
        {5, 7},
        {1, 4},
        {3, 8},
        {5, 9},
        {8, 9}
    };
    int n = sizeof(activities) / sizeof(activities[0]);

    printf("Given activities:\n");
    for (int i = 0; i < n; i++) {
        printf("Activity %d: Start = %d, Finish = %d\n", i + 1, activities[i].start, activities[i].finish);
    }

    // Function call to select activities
    activitySelection(activities, n);

    return 0;
}