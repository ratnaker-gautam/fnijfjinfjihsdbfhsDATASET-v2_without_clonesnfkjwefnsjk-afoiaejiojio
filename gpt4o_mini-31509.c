//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: lively
#include <stdio.h>
#include <stdlib.h>

// Structure to represent an activity
typedef struct {
    int start, finish;
} Activity;

// Function to compare two activities based on their finish times
int compare(const void *a, const void *b) {
    Activity *activity1 = (Activity *)a;
    Activity *activity2 = (Activity *)b;
    return activity1->finish - activity2->finish;
}

// Function to select activities using a greedy approach
void selectActivities(Activity activities[], int n) {
    // First, sort the activities by their finish times
    qsort(activities, n, sizeof(Activity), compare);

    printf("Selected activities are:\n");
    
    // The first activity always gets selected
    int i = 0;
    printf("Activity %d (Start: %d, Finish: %d)\n", i, activities[i].start, activities[i].finish);
    
    // Now, iterate through the rest of the activities
    for (int j = 1; j < n; j++) {
        // If the start time of the current activity is greater or 
        // equal to the finish time of the last selected activity
        if (activities[j].start >= activities[i].finish) {
            printf("Activity %d (Start: %d, Finish: %d)\n", j, activities[j].start, activities[j].finish);
            i = j;  // Update the last selected activity to the current one
        }
    }
}

// Entry point of the program
int main() {
    // Here's a lineup of activities, each with a start and finish time!
    Activity activities[] = {
        {0, 6}, {5, 7}, {8, 9}, {5, 9}, 
        {1, 2}, {3, 4}, {8, 10}, {5, 6}
    };
    
    int n = sizeof(activities) / sizeof(activities[0]); // Number of activities

    // Let's put on our sorting hats and bust out the greedy algorithm!
    selectActivities(activities, n);

    return 0; // Always end with a show-stopping return!
}