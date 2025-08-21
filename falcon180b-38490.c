//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LEN 100
#define MAX_VAL_LEN 1000

// Define a structure for a key-value pair
typedef struct {
    char key[MAX_KEY_LEN];
    char val[MAX_VAL_LEN];
} pair_t;

// Function to compare two key strings
int compare_keys(const void *a, const void *b) {
    const char *key_a = ((pair_t *)a)->key;
    const char *key_b = ((pair_t *)b)->key;
    return strcmp(key_a, key_b);
}

// Function to print a key-value pair
void print_pair(pair_t *pair) {
    printf("Key: %s\nValue: %s\n", pair->key, pair->val);
}

// Function to extract metadata from a file
int extract_metadata(const char *filename) {
    // Open the file for reading
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", filename);
        return -1;
    }

    // Initialize a list of key-value pairs
    pair_t pairs[100];
    int num_pairs = 0;

    // Read each line of the file
    char line[MAX_VAL_LEN];
    while (fgets(line, MAX_VAL_LEN, fp)!= NULL) {
        // Look for a key-value pair in the line
        char *key = strtok(line, ":");
        char *val = strtok(NULL, ":");
        if (key == NULL || val == NULL) {
            continue;
        }

        // Add the key-value pair to the list
        strncpy(pairs[num_pairs].key, key, MAX_KEY_LEN);
        strncpy(pairs[num_pairs].val, val, MAX_VAL_LEN);
        num_pairs++;
    }

    // Sort the list of key-value pairs by key
    qsort(pairs, num_pairs, sizeof(pair_t), compare_keys);

    // Print the list of key-value pairs
    for (int i = 0; i < num_pairs; i++) {
        print_pair(&pairs[i]);
    }

    // Close the file
    fclose(fp);
    return 0;
}

// Example usage
int main() {
    extract_metadata("example.txt");
    return 0;
}