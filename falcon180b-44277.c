//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VALUE 10000
#define MAX_ARRAY_SIZE 1000000

int main() {
    int array[MAX_ARRAY_SIZE];
    int array_size = 0;
    int search_value;
    int found = 0;
    int searches = 0;
    int max_searches = 0;
    int min_searches = MAX_ARRAY_SIZE;
    int avg_searches = 0;
    int i;

    // Fill the array with random values
    srand(time(NULL));
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        array[i] = rand() % MAX_VALUE;
    }

    // Get the search value from the user
    printf("Enter a value to search for: ");
    scanf("%d", &search_value);

    // Perform the search
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        searches++;
        if (array[i] == search_value) {
            found = 1;
            break;
        }
    }

    // Print the results
    if (found) {
        printf("Value found at position %d\n", i);
    } else {
        printf("Value not found\n");
    }

    printf("Number of searches: %d\n", searches);

    // Calculate the statistics
    if (searches > max_searches) {
        max_searches = searches;
    }
    if (searches < min_searches) {
        min_searches = searches;
    }
    avg_searches = (searches - min_searches) / (MAX_ARRAY_SIZE - min_searches);

    printf("Minimum searches: %d\n", min_searches);
    printf("Maximum searches: %d\n", max_searches);
    printf("Average searches: %.2f\n", avg_searches);

    return 0;
}