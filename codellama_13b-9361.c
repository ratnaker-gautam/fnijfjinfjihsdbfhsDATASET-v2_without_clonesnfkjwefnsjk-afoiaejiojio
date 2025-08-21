//Code Llama-13B DATASET v1.0 Category: Searching algorithm ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold the search data
typedef struct {
    char *key;
    char *value;
} SearchData;

// Function to perform the search
int search(SearchData *data, int n, char *key) {
    // Initialize the lower and upper bounds of the search
    int lower = 0;
    int upper = n - 1;

    // Perform the binary search
    while (lower <= upper) {
        int mid = (lower + upper) / 2;
        if (strcmp(data[mid].key, key) == 0) {
            return mid;
        } else if (strcmp(data[mid].key, key) < 0) {
            lower = mid + 1;
        } else {
            upper = mid - 1;
        }
    }
    return -1;
}

int main() {
    // Initialize the search data
    SearchData data[] = {
        {"apple", "red"},
        {"banana", "yellow"},
        {"cherry", "red"},
        {"date", "purple"},
        {"eggplant", "purple"}
    };

    // Perform the search
    int index = search(data, 5, "cherry");
    if (index != -1) {
        printf("Found: %s\n", data[index].value);
    } else {
        printf("Not found.\n");
    }

    return 0;
}