//Falcon2-11B DATASET v1.0 Category: Building a CSV Reader ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the structure to store the CSV data
typedef struct {
    char name[50];
    char email[50];
} Data;

// Function to read CSV data and store it in an array
void readCSV(const char *filename, Data *data, int maxSize) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", filename);
        return;
    }

    char line[100];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *ptr = strtok(line, ",");
        if (ptr == NULL) {
            continue;
        }
        strncpy(data->name, ptr, sizeof(data->name));
        ptr = strtok(NULL, ",");
        if (ptr == NULL) {
            continue;
        }
        strncpy(data->email, ptr, sizeof(data->email));
        data++;
        if (data >= (data + maxSize)) {
            break;
        }
    }

    fclose(fp);
}

int main() {
    Data data[10]; // Assuming a maximum of 10 entries in the CSV file
    int size = sizeof(data) / sizeof(data[0]);

    const char *filename = "example.csv";
    readCSV(filename, data, size);

    printf("Name: %s\n", data[0].name);
    printf("Email: %s\n", data[0].email);

    return 0;
}