//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int start;
    int finish;
} Activity;

// Function to compare two activities based on their finish times
int activityCompare(const void *a, const void *b) {
    return ((Activity *)a)->finish - ((Activity *)b)->finish;
}

// Function to perform activity selection
void activitySelection(Activity activities[], int n) {
    // Sort the activities by finish time
    qsort(activities, n, sizeof(Activity), activityCompare);

    printf("Selected activities:\n");
    int lastFinish = 0;
    int count = 0;

    for (int i = 0; i < n; i++) {
        // If this activity starts after or when the last selected one finishes
        if (activities[i].start >= lastFinish) {
            printf("Activity %d: Start = %d, Finish = %d\n", 
                    count + 1, activities[i].start, activities[i].finish);
            lastFinish = activities[i].finish;
            count++;
        }
    }
    printf("Total selected activities: %d\n", count);
}

int main() {
    // Sample activities (start, finish)
    Activity activities[] = {
        {1, 3}, {2, 5}, {4, 6}, {6, 7}, {5, 9}, {8, 9}
    };
    
    int n = sizeof(activities) / sizeof(activities[0]);

    // Display the activities
    printf("Input activities (Start, Finish):\n");
    for (int i = 0; i < n; i++) {
        printf("Activity %d: Start = %d, Finish = %d\n", 
                i + 1, activities[i].start, activities[i].finish);
    }
    
    // Call the activity selection function
    activitySelection(activities, n);
    
    return 0;
}