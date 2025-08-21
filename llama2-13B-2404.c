//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MIN_VALUE 1000
#define MAX_VALUE 5000
#define INVASION_SIZE 100

int main() {
    int invasion_array[INVASION_SIZE];
    int i, j, k;
    int min_value, max_value;
    char invasion_message[50];

    // Initialize invasion array with random values
    for (i = 0; i < INVASION_SIZE; i++) {
        invasion_array[i] = rand() % (MAX_VALUE - MIN_VALUE) + MIN_VALUE;
    }

    // Invade the array with a random value
    for (i = 0; i < INVASION_SIZE; i++) {
        min_value = INVASION_ARRAY_MIN(invasion_array, i);
        max_value = INVASION_ARRAY_MAX(invasion_array, i);
        invasion_message[0] = '\0';

        // Invade the array with a random value
        for (j = 0; j < INVASION_SIZE; j++) {
            if (invasion_array[j] == min_value) {
                invasion_message[0] = 'A';
                break;
            } else if (invasion_array[j] == max_value) {
                invasion_message[0] = 'Z';
                break;
            } else {
                invasion_message[0] = invasion_array[j] + 'A';
            }
        }

        // Print the invasion message
        printf("Invasion message: %s\n", invasion_message);
    }

    return 0;
}

// INVASION ARRAY HELPER FUNCTIONS

// Return the minimum value in the invasion array
int INVASION_ARRAY_MIN(int invasion_array[], int index) {
    int min_value = invasion_array[0];
    for (int i = 1; i < INVASION_SIZE; i++) {
        if (invasion_array[i] < min_value) {
            min_value = invasion_array[i];
        }
    }
    return min_value;
}

// Return the maximum value in the invasion array
int INVASION_ARRAY_MAX(int invasion_array[], int index) {
    int max_value = invasion_array[0];
    for (int i = 1; i < INVASION_SIZE; i++) {
        if (invasion_array[i] > max_value) {
            max_value = invasion_array[i];
        }
    }
    return max_value;
}