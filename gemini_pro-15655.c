//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Custom data type for search results.
typedef struct search_result {
    int index;
    int count;
    char *context;
} search_result_t;

// Custom data type for search parameters.
typedef struct search_params {
    char *pattern;
    char *text;
    bool case_sensitive;
} search_params_t;

// Function to compare two search results based on their count.
int compare_search_results(const void *a, const void *b) {
    const search_result_t *result1 = (const search_result_t *)a;
    const search_result_t *result2 = (const search_result_t *)b;

    return result2->count - result1->count;
}

// Function to perform a case-insensitive search.
search_result_t *search_case_insensitive(const char *pattern, const char *text) {
    // Allocate memory for the search results.
    search_result_t *results = malloc(sizeof(search_result_t));
    if (results == NULL) {
        return NULL;
    }

    // Initialize the search results.
    results->index = -1;
    results->count = 0;
    results->context = NULL;

    // Convert both the pattern and the text to lowercase.
    char *pattern_lower = strdup(pattern);
    if (pattern_lower == NULL) {
        free(results);
        return NULL;
    }
    for (int i = 0; i < strlen(pattern_lower); i++) {
        pattern_lower[i] = tolower(pattern_lower[i]);
    }
    char *text_lower = strdup(text);
    if (text_lower == NULL) {
        free(results);
        free(pattern_lower);
        return NULL;
    }
    for (int i = 0; i < strlen(text_lower); i++) {
        text_lower[i] = tolower(text_lower[i]);
    }

    // Perform a case-insensitive search.
    char *match = strstr(text_lower, pattern_lower);
    if (match != NULL) {
        // Update the search results.
        results->index = match - text;
        results->count = 1;
        results->context = strdup(match);
        if (results->context == NULL) {
            free(results);
            free(pattern_lower);
            free(text_lower);
            return NULL;
        }
    }

    // Free the temporary buffers.
    free(pattern_lower);
    free(text_lower);

    // Return the search results.
    return results;
}

// Function to perform a case-sensitive search.
search_result_t *search_case_sensitive(const char *pattern, const char *text) {
    // Allocate memory for the search results.
    search_result_t *results = malloc(sizeof(search_result_t));
    if (results == NULL) {
        return NULL;
    }

    // Initialize the search results.
    results->index = -1;
    results->count = 0;
    results->context = NULL;

    // Perform a case-sensitive search.
    char *match = strstr(text, pattern);
    if (match != NULL) {
        // Update the search results.
        results->index = match - text;
        results->count = 1;
        results->context = strdup(match);
        if (results->context == NULL) {
            free(results);
            return NULL;
        }
    }

    // Return the search results.
    return results;
}

// Function to perform a search based on the specified parameters.
search_result_t *search(const search_params_t *params) {
    if (params->case_sensitive) {
        return search_case_sensitive(params->pattern, params->text);
    } else {
        return search_case_insensitive(params->pattern, params->text);
    }
}

// Function to print the search results.
void print_search_results(const search_result_t *results) {
    if (results->count == 0) {
        printf("No matches found.\n");
    } else {
        printf("Found %d matches:\n", results->count);
        for (int i = 0; i < results->count; i++) {
            printf("Match %d:\n", i + 1);
            printf("    Index: %d\n", results->index);
            printf("    Context: %s\n", results->context);
        }
    }
}

// Main function.
int main(void) {
    // Define the search parameters.
    search_params_t params = {
        .pattern = "the",
        .text = "The quick brown fox jumped over the lazy dog.",
        .case_sensitive = false
    };

    // Perform the search.
    search_result_t *results = search(&params);
    if (results == NULL) {
        perror("Error performing search.");
        return EXIT_FAILURE;
    }

    // Print the search results.
    print_search_results(results);

    // Free the search results.
    free(results->context);
    free(results);

    return EXIT_SUCCESS;
}