//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1024
#define MAX_FIELDS 1000

// Function to split a line into fields
int split_line(char* line, char fields[][MAX_LINE]) {
    char* token = strtok(line, ",");
    int count = 0;

    while (token!= NULL) {
        strcpy(fields[count], token);
        count++;
        token = strtok(NULL, ",");
    }

    return count;
}

// Function to read a CSV file
void read_csv(FILE* file, char fields[][MAX_LINE]) {
    char line[MAX_LINE];
    int row = 0;

    while (fgets(line, MAX_LINE, file)!= NULL) {
        int cols = split_line(line, fields);

        for (int i = 0; i < cols; i++) {
            printf("%s\t", fields[i]);
        }

        printf("\n");
        row++;
    }
}

int main() {
    FILE* file = fopen("example.csv", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char fields[MAX_FIELDS][MAX_LINE];

    read_csv(file, fields);

    fclose(file);

    return 0;
}