//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

// Structure to represent an activity
typedef struct {
    int start;
    int finish;
} Activity;

// A comparison function to sort activities by finish time
int compare(const void *a, const void *b) {
    return ((Activity *)a)->finish - ((Activity *)b)->finish;
}

// Function to select activities
void selectActivities(Activity activities[], int n) {
    // Sort activities by finish time
    qsort(activities, n, sizeof(Activity), compare);
    
    // The first activity always gets selected
    int i = 0;
    printf("Selected activities:\n");
    printf("Activity: %d, Start: %d, Finish: %d\n", 1, activities[i].start, activities[i].finish);
    
    // Consider the rest of the activities
    for (int j = 1; j < n; j++) {
        if (activities[j].start >= activities[i].finish) {
            printf("Activity: %d, Start: %d, Finish: %d\n", j + 1, activities[j].start, activities[j].finish);
            i = j; // Update the last selected activity
        }
    }
}

int main() {
    // Number of activities
    int n = 10;
    
    // Array of activities: start and finish times
    Activity activities[] = {
        {0, 6}, {1, 4}, {3, 5}, {5, 7}, {2, 9},
        {8, 9}, {5, 9}, {1, 2}, {3, 8}, {6, 10}
    };
    
    // A poetic introduction to the algorithm
    printf("Amidst the dawn of time, we embark on a quest,\n");
    printf("To weave through schedules and select the best.\n");
    printf("Our journey begins, with ten activities in sight,\n");
    printf("From morning till evening, we shall choose right.\n\n");
    
    // Call the function to select activities
    selectActivities(activities, n);
    
    printf("\nIn the tapestry of time, we danced and soared,\n");
    printf("For every choice made, a moment restored.\n");
    printf("The sun shall set, yet memories will remain,\n");
    printf("In the hearts of the doers, echoing our gain.\n");
    
    return 0;
}