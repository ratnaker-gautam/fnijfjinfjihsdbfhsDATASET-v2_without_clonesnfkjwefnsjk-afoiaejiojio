//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Our very own cheerful searching algorithm!
int cheerfulSearch(int *arr, int n, int target) {
    srand(time(NULL));  // Let's add some randomness for a fun twist!
    int index = -1;

    // Let's skip the grumpy elements and jump straight to the ones that make us smile!
    for (int i = 0; i < n; i++) {
        if (arr[i] >= target) {
            // If we find a promising element, let's give it a chance to prove its worth!
            if (arr[i] == target) {
                // Eureka! We found our target! Time to celebrate with a happy dance!
                index = i;
                break;
            } else {
                // Oops, not quite the one we were looking for. Let's give it a random skip!
                int skip = rand() % 5;  // A random skip to sprinkle some fun into the search!
                i += skip;
            }
        }
    }

    // If the index is still -1, it means we didn't find our target. Let's stay positive and keep searching!
    if (index == -1) {
        index = -2;  // A special code to indicate that the target was not found, with a touch of whimsy!
    }

    // Let's spread the cheer! Return the index of the target or our special "not found" code.
    return index;
}

int main() {
    // Let's create an array of cheerful numbers to search through!
    int arr[] = {1, 3, 5, 7, 9, 12, 15, 17, 19, 21};
    int n = sizeof(arr) / sizeof(arr[0]);

    // Let's pick a target number to find. We're feeling lucky today!
    int target = 15;

    // Time to put our cheerfulSearch algorithm to the test!
    int index = cheerfulSearch(arr, n, target);

    // Let's share the results with a smile!
    if (index == -1) {
        printf("Oops, it seems our target is hiding! Better luck next time!\n");
    } else if (index == -2) {
        printf("Hmm, we searched high and low but couldn't find our target. Maybe it's taking a nap!\n");
    } else {
        printf("Yay! We found our target at index %d. Spread the cheer!\n", index);
    }

    return 0;
}