//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: surprised
#include <stdio.h>

// Define a structure to represent an activity
struct Activity {
    int start;
    int end;
};

// A function to compare two activities based on their finish times
int compare(const void *a, const void *b) {
    struct Activity *activityA = (struct Activity *)a;
    struct Activity *activityB = (struct Activity *)b;
    return activityA->end - activityB->end;
}

// Function to select the maximum number of activities that don't overlap
void activitySelection(struct Activity activities[], int n) {
    // Sort the activities based on their finish times
    qsort(activities, n, sizeof(activities[0]), compare);

    printf("Selected Activities:\n");
    
    // The first activity always gets selected
    int lastIndex = 0;
    printf("Activity %d: Start = %d, End = %d\n", lastIndex, activities[lastIndex].start, activities[lastIndex].end);

    // Iterate through all activities
    for (int i = 1; i < n; i++) {
        // If this activity starts after or when the last selected activity ends
        if (activities[i].start >= activities[lastIndex].end) {
            printf("Activity %d: Start = %d, End = %d\n", i, activities[i].start, activities[i].end);
            lastIndex = i; // Update the last selected activity
        }
    }
}

int main() {
    // Defining an array of activities with their start and end times
    struct Activity activities[] = {
        {0, 6}, {5, 7}, {8, 9}, {5, 9}, {1, 2}, {3, 4}, {5, 9}, {8, 10}
    };

    int n = sizeof(activities) / sizeof(activities[0]);
    
    // The magic begins, let’s see how many activities we can select!
    printf("The total number of activities is: %d\n", n);
    activitySelection(activities, n);
    
    return 0;
}