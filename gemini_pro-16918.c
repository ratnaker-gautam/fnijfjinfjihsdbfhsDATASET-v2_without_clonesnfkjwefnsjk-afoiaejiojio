//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: random
// Index file: data_index.txt
// Each line is formatted as: "data_value | index_value"
// Example: "123 | 5"

// Data file: data.txt
// Each line contains a single data value
// Example: "123"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data_value;
    int index_value;
} IndexEntry;

// Load the index file into memory
IndexEntry *load_index(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    // Count the number of lines in the index file
    int num_lines = 0;
    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        num_lines++;
    }
    rewind(fp);

    // Allocate memory for the index entries
    IndexEntry *index = malloc(sizeof(IndexEntry) * num_lines);
    if (index == NULL) {
        return NULL;
    }

    // Read the index file and store the entries in memory
    int i = 0;
    char *line_ptr;
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Split the line into data value and index value
        char *data_value = strtok(line, "|");
        char *index_value = strtok(NULL, "|");

        // Convert the index value to an integer
        index[i].data_value = strdup(data_value);
        index[i].index_value = atoi(index_value);

        i++;
    }

    return index;
}

// Free the memory allocated for the index entries
void free_index(IndexEntry *index) {
    for (int i = 0; index[i].data_value != NULL; i++) {
        free(index[i].data_value);
    }
    free(index);
}

// Binary search the index for a given data value
int binary_search(IndexEntry *index, int num_entries, char *data_value) {
    int low = 0;
    int high = num_entries - 1;

    while (low <= high) {
        int mid = (low + high) / 2;

        int result = strcmp(data_value, index[mid].data_value);

        if (result == 0) {
            return index[mid].index_value;
        } else if (result < 0) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    return -1;
}

// Test the index by searching for a data value
int main() {
    // Load the index file into memory
    IndexEntry *index = load_index("data_index.txt");
    if (index == NULL) {
        fprintf(stderr, "Error loading index file\n");
        return EXIT_FAILURE;
    }

    // Get the number of entries in the index
    int num_entries = 0;
    for (int i = 0; index[i].data_value != NULL; i++) {
        num_entries++;
    }

    // Get the data value to search for from the user
    char data_value[1024];
    printf("Enter the data value to search for: ");
    scanf("%s", data_value);

    // Binary search the index for the data value
    int index_value = binary_search(index, num_entries, data_value);
    if (index_value == -1) {
        printf("Data value not found in index\n");
    } else {
        printf("Data value found at index %d\n", index_value);
    }

    // Free the memory allocated for the index entries
    free_index(index);

    return EXIT_SUCCESS;
}