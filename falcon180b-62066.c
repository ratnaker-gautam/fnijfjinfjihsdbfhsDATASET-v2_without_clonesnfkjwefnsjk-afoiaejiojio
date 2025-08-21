//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to remove leading and trailing spaces
void trim(char* str) {
    int i = 0, j = strlen(str) - 1;
    while (isspace(str[i])) i++;
    while (isspace(str[j])) j--;
    if (i > j) *str = '\0';
    else {
        memmove(str, str + i, j - i + 1);
        str[j - i + 1] = '\0';
    }
}

// Function to read CSV file
void read_csv(FILE* fp, char delimiter) {
    char line[1024];
    char* token = NULL;
    int rows = 0, cols = 0;

    // Read first line (header)
    fgets(line, sizeof(line), fp);
    rows++;
    cols = strlen(line) - strcspn(line, "\r\n") - 1;

    // Allocate memory for 2D array
    char** data = malloc(rows * sizeof(char*));
    for (int i = 0; i < rows; i++) {
        data[i] = malloc(cols * sizeof(char));
    }

    // Read remaining lines (data)
    while (fgets(line, sizeof(line), fp)) {
        rows++;
        token = strtok(line, ",");
        for (int i = 0; i < cols; i++) {
            strcpy(data[rows - 1][i], token);
            token = strtok(NULL, delimiter);
        }
    }

    // Print 2D array
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%s ", data[i][j]);
        }
        printf("\n");
    }

    // Free memory
    for (int i = 0; i < rows; i++) {
        free(data[i]);
    }
    free(data);
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Usage: %s <filename> <delimiter>\n", argv[0]);
        return 1;
    }

    FILE* fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Cannot open file %s.\n", argv[1]);
        return 1;
    }

    char delimiter = argv[2][0];
    read_csv(fp, delimiter);

    fclose(fp);
    return 0;
}