//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: active
#include <stdlib.h>
#include <stdio.h>

// Classic hide and seek game implemented with array and binary search.

// A player can hide at any position in the array.
int hiding_spots[] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
#define NUM_SPOTS (sizeof(hiding_spots) / sizeof(hiding_spots[0]))

// The seeker will search through the array to find the hidden player.
int seeker_search(int target) {
    int low = 0;
    int high = NUM_SPOTS - 1;

    while (low <= high) {
        // Calculate the midpoint of the search range.
        int mid = (low + high) / 2;

        // Check if the target is at the midpoint.
        if (hiding_spots[mid] == target) {
            return mid;
        }
        // If the target is less than the midpoint, search the lower half.
        else if (hiding_spots[mid] > target) {
            high = mid - 1;
        }
        // If the target is greater than the midpoint, search the upper half.
        else {
            low = mid + 1;
        }
    }

    // The target was not found in the array.
    return -1;
}

int main() {
    // Generate a random hiding spot for the player.
    int hiding_spot = hiding_spots[rand() % NUM_SPOTS];

    // The seeker searches for the hidden player.
    int seeker_result = seeker_search(hiding_spot);

    // Print the result of the search.
    if (seeker_result >= 0) {
        printf("The seeker found the hidden player at position %d.\n", seeker_result + 1);
    } else {
        printf("The seeker did not find the hidden player.\n");
    }

    return 0;
}