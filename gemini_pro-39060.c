//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

// Define the search algorithm type
typedef enum {
    LINEAR_SEARCH,
    BINARY_SEARCH
} search_algorithm_type;

// Define the search direction type
typedef enum {
    ASCENDING,
    DESCENDING
} search_direction_type;

// Define the search result type
typedef enum {
    FOUND,
    NOT_FOUND
} search_result_type;

// Define the search configuration structure
typedef struct {
    search_algorithm_type algorithm;
    search_direction_type direction;
    int *array;
    int size;
    int target;
} search_config;

// Define the search function
search_result_type search(search_config *config) {
    // Initialize the search result
    search_result_type result = NOT_FOUND;

    // Get the array and the size
    int *array = config->array;
    int size = config->size;

    // Get the target
    int target = config->target;

    // Get the algorithm type
    search_algorithm_type algorithm = config->algorithm;

    // Get the direction type
    search_direction_type direction = config->direction;

    // Perform the search
    switch (algorithm) {
        case LINEAR_SEARCH:
            if (direction == ASCENDING) {
                for (int i = 0; i < size; i++) {
                    if (array[i] == target) {
                        result = FOUND;
                        break;
                    }
                }
            } else if (direction == DESCENDING) {
                for (int i = size - 1; i >= 0; i--) {
                    if (array[i] == target) {
                        result = FOUND;
                        break;
                    }
                }
            }
            break;
        case BINARY_SEARCH:
            if (direction == ASCENDING) {
                int low = 0;
                int high = size - 1;
                while (low <= high) {
                    int mid = (low + high) / 2;
                    if (array[mid] == target) {
                        result = FOUND;
                        break;
                    } else if (array[mid] < target) {
                        low = mid + 1;
                    } else {
                        high = mid - 1;
                    }
                }
            } else if (direction == DESCENDING) {
                int low = 0;
                int high = size - 1;
                while (low <= high) {
                    int mid = (low + high) / 2;
                    if (array[mid] == target) {
                        result = FOUND;
                        break;
                    } else if (array[mid] > target) {
                        low = mid + 1;
                    } else {
                        high = mid - 1;
                    }
                }
            }
            break;
    }

    // Return the search result
    return result;
}

// Define the main function
int main() {
    // Create a search configuration
    search_config config;

    // Set the algorithm type
    config.algorithm = LINEAR_SEARCH;

    // Set the direction type
    config.direction = ASCENDING;

    // Set the array
    int array[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    config.array = array;

    // Set the size of the array
    config.size = sizeof(array) / sizeof(array[0]);

    // Set the target value
    config.target = 5;

    // Perform the search
    search_result_type result = search(&config);

    // Print the search result
    if (result == FOUND) {
        printf("The target value was found.\n");
    } else if (result == NOT_FOUND) {
        printf("The target value was not found.\n");
    }

    return 0;
}