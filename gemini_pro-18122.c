//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of attributes and records
#define MAX_ATTRIBUTES 100
#define MAX_RECORDS 1000

// Define the data types for attributes and records
typedef struct {
    char name[50];
    int type; // 0 for categorical, 1 for numerical
} Attribute;

typedef struct {
    char values[MAX_ATTRIBUTES][50];
} Record;

// Define the data structures for storing the data
Attribute attributes[MAX_ATTRIBUTES];
Record records[MAX_RECORDS];

// Read the data from a file
int read_data(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return -1;
    }

    // Read the header line
    char line[1024];
    fgets(line, 1024, fp);

    // Parse the header line to get the attribute names and types
    int i;
    char *token = strtok(line, ",");
    for (i = 0; i < MAX_ATTRIBUTES; i++) {
        if (token == NULL) {
            break;
        }
        strcpy(attributes[i].name, token);
        if (strstr(token, "categorical") != NULL) {
            attributes[i].type = 0;
        } else if (strstr(token, "numerical") != NULL) {
            attributes[i].type = 1;
        } else {
            return -1;
        }
        token = strtok(NULL, ",");
    }

    // Read the data records
    int j;
    while (fgets(line, 1024, fp) != NULL) {
        // Parse the data record
        token = strtok(line, ",");
        for (j = 0; j < i; j++) {
            strcpy(records[j].values[i], token);
            token = strtok(NULL, ",");
        }
    }

    fclose(fp);

    return 0;
}

// Print the data
void print_data() {
    int i, j;

    // Print the header line
    printf("Attributes:\n");
    for (i = 0; i < MAX_ATTRIBUTES; i++) {
        printf("%s (%d)\n", attributes[i].name, attributes[i].type);
    }

    // Print the data records
    printf("\nRecords:\n");
    for (j = 0; j < MAX_RECORDS; j++) {
        for (i = 0; i < MAX_ATTRIBUTES; i++) {
            printf("%s ", records[j].values[i]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Read the data from a file
    if (read_data("data.csv") != 0) {
        printf("Error reading data from file.\n");
        return -1;
    }

    // Print the data
    print_data();

    return 0;
}