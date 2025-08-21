//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: mind-bending
// Embark on a mind-bending expedition into the depths of Greedy Algorithms!

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// A vortex of activities, each seeking a moment under the spotlight.
typedef struct Activity {
    int start;
    int finish;
} Activity;

// An enigmatic list of activities, concealed within the confines of an array.
Activity activities[] = {
    {1, 4}, {3, 5}, {0, 6}, {5, 7}, {3, 8}, {5, 9}, {6, 10}, {8, 11}, {8, 12}, {2, 13},
    {12, 14}, {2, 16}, {1, 17}, {10, 18}, {4, 19}, {12, 20}, {7, 21}, {0, 22}, {3, 23}, {6, 24}
};

// A celestial body named 'count', orbited by the number of activities.
int count = sizeof(activities) / sizeof(activities[0]);

// A mystic function that unravels the enigma of activity scheduling.
void scheduleActivities() {
    // An array of otherworldly beings, each representing an activity's selection status.
    bool selected[count];
    // Initialize the celestial tapestry with stars of falsehood.
    for (int i = 0; i < count; i++) {
        selected[i] = false;
    }

    // The first activity, a beacon of wisdom in the darkness.
    int current = 0;
    selected[current] = true;

    // A celestial dance, where activities gracefully intertwine.
    for (int i = 1; i < count; i++) {
        // Seek activities that align with the celestial harmony.
        if (activities[i].start >= activities[current].finish) {
            current = i;
            selected[current] = true;
        }
    }

    // Unveiling the tapestry of selected activities, radiating with celestial brilliance.
    printf("Activities Selected: ");
    for (int i = 0; i < count; i++) {
        if (selected[i]) {
            printf("%d, ", i + 1);
        }
    }
    printf("\n");
}

int main() {
    // Invoke the celestial dance, orchestrating the symphony of activities.
    scheduleActivities();

    return 0;
}