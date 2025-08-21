//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Ada Lovelace style CSV Reader

// Function to read a CSV file and print its contents
void read_csv(FILE *file) {
    char line[1024];
    char *token;
    int num_tokens = 0;

    // Read the first line (header)
    fgets(line, sizeof(line), file);
    printf("Header: %s\n", line);

    // Read the rest of the lines (data)
    while (fgets(line, sizeof(line), file)) {
        num_tokens = 0;
        token = strtok(line, ",");
        while (token!= NULL) {
            printf("%d: %s\n", num_tokens++, token);
            token = strtok(NULL, ",");
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    // Open the input file for reading
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Read the CSV file
    read_csv(file);

    // Close the input file
    fclose(file);

    return 0;
}