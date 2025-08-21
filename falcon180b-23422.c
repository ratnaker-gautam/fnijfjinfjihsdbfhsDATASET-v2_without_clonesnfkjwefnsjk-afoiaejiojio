//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 2048

// Function prototypes
void calculate_checksum(char* filename);
void print_checksum(char* filename, int checksum);

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    char* filename = argv[1];
    calculate_checksum(filename);

    return 0;
}

// Calculates the checksum of the given file
void calculate_checksum(char* filename) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }

    int checksum = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int line_length = strlen(line);
        for (int i = 0; i < line_length; i++) {
            if (isalnum(line[i])) {
                checksum += (int)line[i];
            }
        }
    }

    fclose(file);
    print_checksum(filename, checksum);
}

// Prints the checksum of the given file
void print_checksum(char* filename, int checksum) {
    printf("Checksum of %s: %d\n", filename, checksum);
}