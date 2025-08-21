//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1000

// Function to calculate the checksum of a line
int calculate_checksum(char* line) {
    int sum = 0;
    int len = strlen(line);

    // Calculate the checksum
    for (int i = 0; i < len; i++) {
        sum += line[i];
    }

    // Return the checksum
    return sum % 256;
}

// Function to read a line from the file
char* read_line(FILE* file) {
    char line[MAX_LINE_LEN];
    fgets(line, MAX_LINE_LEN, file);

    // Remove the newline character from the end of the line
    line[strcspn(line, "\n")] = '\0';

    return strdup(line);
}

int main() {
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    // Read the file line by line and calculate the checksum
    char* line = read_line(file);
    int checksum = 0;

    while (line!= NULL) {
        int line_checksum = calculate_checksum(line);
        checksum += line_checksum;
        free(line);

        line = read_line(file);
    }

    // Print the checksum
    printf("Checksum: %d\n", checksum);

    fclose(file);
    return 0;
}