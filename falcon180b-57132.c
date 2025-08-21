//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

// Function to split a string using a delimiter
char *split(char *str, char delimiter) {
    char *token = strtok(str, delimiter);
    while (token!= NULL) {
        str = token;
        token = strtok(NULL, delimiter);
    }
    return str;
}

// Function to read a CSV file and print its contents
void read_csv_file(FILE *file) {
    char line[MAX_LINE_SIZE];
    char *fields[100];
    int num_fields = 0;

    // Read the first line (header) and count the number of fields
    fgets(line, MAX_LINE_SIZE, file);
    char *header = split(line, ',');
    num_fields = strlen(header);

    // Read the rest of the lines and print the data
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        fields[0] = split(line, ',');
        for (int i = 1; i < num_fields; i++) {
            fields[i] = split(NULL, ',');
        }

        // Print the data
        for (int i = 0; i < num_fields; i++) {
            printf("%s ", fields[i]);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <csv_file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    read_csv_file(file);

    fclose(file);
    return 0;
}