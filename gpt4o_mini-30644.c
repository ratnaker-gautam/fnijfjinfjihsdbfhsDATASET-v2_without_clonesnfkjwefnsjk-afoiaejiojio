//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLUMNS 10
#define MAX_COLUMN_LENGTH 100
#define MAX_ROWS 100

// Function to split a string into tokens based on a delimiter
int split_string(const char* str, const char delimiter, char result[MAX_COLUMNS][MAX_COLUMN_LENGTH]) {
    int count = 0;
    const char* p = str;
    const char* start = p;

    while (*p) {
        if (*p == delimiter) {
            if (count < MAX_COLUMNS) {
                size_t length = p - start;
                strncpy(result[count], start, length);
                result[count][length] = '\0'; // Null-terminate the string
                count++;
                start = p + 1; 
            }
        }
        p++;
    }

    if (start < p && count < MAX_COLUMNS) { // Last token
        size_t length = p - start;
        strncpy(result[count], start, length);
        result[count][length] = '\0';
        count++;
    }

    return count;
}

// Function to read and parse the CSV file
void read_csv(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        return;
    }

    char line[256];
    char columns[MAX_COLUMNS][MAX_COLUMN_LENGTH];
    
    // Read header
    if (fgets(line, sizeof(line), file)) {
        int col_count = split_string(line, ',', columns);
        printf("Header:\n");
        for (int i = 0; i < col_count; i++) {
            printf("%s\t", columns[i]);
        }
        printf("\n");
    }

    // Read the rest of the file
    while (fgets(line, sizeof(line), file)) {
        int col_count = split_string(line, ',', columns);
        printf("Row:\n");
        for (int i = 0; i < col_count; i++) {
            printf("%s\t", columns[i]);
        }
        printf("\n");
    }

    fclose(file);
}

int main() {
    const char* filename = "data.csv";

    printf("CSV Reader Program\n");
    printf("-------------------\n");
    read_csv(filename);

    return 0;
}