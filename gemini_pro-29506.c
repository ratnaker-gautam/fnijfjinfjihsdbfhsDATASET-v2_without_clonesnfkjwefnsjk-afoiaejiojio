//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

typedef struct Activity {
    int start;
    int end;
} Activity;

Activity activities[] = {
    {1, 2},
    {3, 4},
    {0, 6},
    {5, 7},
    {8, 9},
    {5, 9}
};

int compareActivities(const void *a, const void *b) {
    Activity *activityA = (Activity *)a;
    Activity *activityB = (Activity *)b;
    return activityA->end - activityB->end;
}

int main() {
    // Sort the activities by their ending time
    qsort(activities, 6, sizeof(Activity), compareActivities);

    // Select the first activity
    Activity selectedActivity = activities[0];

    // Iterate over the remaining activities
    for (int i = 1; i < 6; i++) {
        // If the current activity starts after the end of the selected activity, then select it
        if (activities[i].start >= selectedActivity.end) {
            selectedActivity = activities[i];
        }
    }

    // Print the selected activities
    printf("Selected activities:\n");
    printf("{");
    int first = 1;
    for (int i = 0; i < 6; i++) {
        if (!first) {
            printf(", ");
        }
        printf("{%d, %d}", activities[i].start, activities[i].end);
        first = 0;
    }
    printf("}\n");

    return 0;
}