//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main() {
    // Define the metadata extractor function
    int extract_metadata(char *filename) {
        FILE *fp;
        char buffer[MAX_BUFFER_SIZE];
        char *key, *value;
        int i = 0;

        // Open the file
        fp = fopen(filename, "r");
        if (fp == NULL) {
            return -1;
        }

        // Read the file contents
        while (!feof(fp)) {
            fgets(buffer, MAX_BUFFER_SIZE, fp);

            // Search for key-value pairs
            key = strstr(buffer, ":");
            if (key) {
                // Extract the key and value
                value = key + 1;
                printf("%s: %s\n", key, value);

                // Increment the index
                i++;
            }
        }

        // Close the file
        fclose(fp);

        // Return the number of key-value pairs
        return i;
    }

    // Extract metadata from a file
    int main_extract() {
        char filename[256];
        printf("Enter the filename: ");
        scanf("%s", filename);

        int num_pairs = extract_metadata(filename);

        printf("Number of key-value pairs: %d\n", num_pairs);

        return 0;
    }

    main_extract();

    return 0;
}