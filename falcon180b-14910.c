//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 10

// Function to split a line into fields
int split_line(char* line, char fields[MAX_FIELDS][MAX_LINE_LENGTH]) {
    int count = 0;
    char* token = strtok(line, ",");
    while (token!= NULL && count < MAX_FIELDS) {
        strcpy(fields[count], token);
        count++;
        token = strtok(NULL, ",");
    }
    return count;
}

// Function to read a CSV file and print its contents
void read_csv(FILE* file) {
    char line[MAX_LINE_LENGTH];
    char fields[MAX_FIELDS][MAX_LINE_LENGTH];
    int num_fields;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        num_fields = split_line(line, fields);
        for (int i = 0; i < num_fields; i++) {
            printf("%s\t", fields[i]);
        }
        printf("\n");
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <csv_file>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    read_csv(file);

    fclose(file);
    return 0;
}