//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

// A structure to represent an activity
typedef struct Activity
{
    int start;  // Start time of the activity
    int finish; // Finish time of the activity
} Activity;

// A function to compare two activities based on their finish times
int compare(const void *a, const void *b)
{
    Activity *activity1 = (Activity *)a;
    Activity *activity2 = (Activity *)b;
    return activity1->finish - activity2->finish;
}

// A function to print the activities in the sorted order
void printActivities(Activity activities[], int n)
{
    printf("The activities in the sorted order are:\n");
    for (int i = 0; i < n; i++)
    {
        printf("(%d, %d) ", activities[i].start, activities[i].finish);
    }
    printf("\n");
}

// A function to find the maximum number of non-overlapping activities
int maxActivities(Activity activities[], int n)
{
    // Sort the activities based on their finish times in increasing order
    qsort(activities, n, sizeof(Activity), compare);

    // Initialize the maximum number of activities
    int count = 1;

    // Initialize the last activity
    Activity last = activities[0];

    // Iterate over the remaining activities
    for (int i = 1; i < n; i++)
    {
        // If the current activity starts after the finish time of the last activity
        if (activities[i].start >= last.finish)
        {
            // Increment the maximum number of activities
            count++;

            // Update the last activity
            last = activities[i];
        }
    }

    // Return the maximum number of activities
    return count;
}

// A function to test the maxActivities function
int main()
{
    // Create an array of activities
    Activity activities[] = {{1, 2}, {3, 4}, {0, 6}, {5, 7}, {8, 9}, {5, 9}};
    int n = sizeof(activities) / sizeof(activities[0]);

    // Sort the activities based on their finish times
    qsort(activities, n, sizeof(Activity), compare);

    // Print the activities in the sorted order
    printActivities(activities, n);

    // Find the maximum number of non-overlapping activities
    int count = maxActivities(activities, n);

    // Print the maximum number of activities
    printf("The maximum number of non-overlapping activities is: %d\n", count);

    return 0;
}