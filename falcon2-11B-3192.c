//Falcon2-11B DATASET v1.0 Category: Building a CSV Reader ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to read a CSV file and print the contents
void read_csv(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return;
    }

    // Read the header row
    char line[1000];
    int header_count = 0;
    while (fgets(line, sizeof(line), file)) {
        if (strlen(line) > 0 && isspace(line[0])) {
            header_count++;
        }
    }

    // Read the remaining rows
    char* row = malloc(sizeof(char) * 1000);
    int row_count = 0;
    while (fgets(line, sizeof(line), file)) {
        if (strlen(line) > 0 && isspace(line[0])) {
            row_count++;
            continue;
        }

        // Split the row into individual fields
        char* field;
        char* delimiter = ",";
        int i = 0;
        while ((field = strsep(&line, delimiter))!= NULL) {
            // Remove leading and trailing whitespace
            field = strdup(field);
            int j = 0;
            while (isspace(field[j])) {
                field[j] = 0;
                j++;
            }
            while (isspace(field[j + strlen(field) - 1])) {
                field[j + strlen(field) - 1] = 0;
                j++;
            }

            // Print the field
            printf("%s", field);
            free(field);
        }

        printf("\n");
    }

    fclose(file);
    free(row);
}

int main() {
    read_csv("example.csv");
    return 0;
}