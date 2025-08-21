//Code Llama-13B DATASET v1.0 Category: Building a CSV Reader ; Style: immersive
// Building a CSV Reader in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store CSV data
typedef struct {
    char* name;
    int age;
    char* email;
} csv_data;

// Function to read a CSV file
void read_csv(char* filename, csv_data* data, int size) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: File not found.\n");
        return;
    }

    // Read each line of the file
    char line[1024];
    int i = 0;
    while (fgets(line, 1024, file) != NULL) {
        // Ignore the first line (header)
        if (i == 0) {
            i++;
            continue;
        }

        // Split the line into tokens
        char* token = strtok(line, ",");
        if (token == NULL) {
            continue;
        }

        // Store the data in the structure
        data[i].name = token;
        token = strtok(NULL, ",");
        if (token == NULL) {
            continue;
        }
        data[i].age = atoi(token);
        token = strtok(NULL, ",");
        if (token == NULL) {
            continue;
        }
        data[i].email = token;

        i++;
    }

    // Close the file
    fclose(file);
}

// Function to print the data
void print_data(csv_data* data, int size) {
    for (int i = 0; i < size; i++) {
        printf("%s, %d, %s\n", data[i].name, data[i].age, data[i].email);
    }
}

int main() {
    // Read the CSV file
    csv_data data[100];
    read_csv("data.csv", data, 100);

    // Print the data
    print_data(data, 100);

    return 0;
}