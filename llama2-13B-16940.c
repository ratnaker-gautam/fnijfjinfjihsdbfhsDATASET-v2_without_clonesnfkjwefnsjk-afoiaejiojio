//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100
#define SEARCH_ALGO 2 // 0 for linear search, 1 for binary search

// Function to print the search results
void print_results(int found, const char *search_str, const char *haystack) {
    if (found) {
        printf("Found %s in %s\n", search_str, haystack);
    } else {
        printf("Not found %s in %s\n", search_str, haystack);
    }
}

// Function to perform the search
int search(const char *search_str, const char *haystack) {
    int found = 0;

    // Binary search
    if (SEARCH_ALGO == 1) {
        int low = 0;
        int high = strlen(haystack) - 1;
        while (low <= high) {
            int mid = (low + high) / 2;
            if (strcmp(search_str, haystack + mid) == 0) {
                found = 1;
                break;
            } else if (strcmp(search_str, haystack + mid) < 0) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
    } else {
        // Linear search
        for (int i = 0; i < strlen(haystack); i++) {
            if (strcmp(search_str, haystack + i) == 0) {
                found = 1;
                break;
            }
        }
    }

    return found;
}

int main() {
    char search_str[MAX_LENGTH];
    char haystack[MAX_LENGTH];

    printf("Enter the search string: ");
    fgets(search_str, MAX_LENGTH, stdin);
    printf("Enter the haystack: ");
    fgets(haystack, MAX_LENGTH, stdin);

    int found = search(search_str, haystack);
    print_results(found, search_str, haystack);

    return 0;
}