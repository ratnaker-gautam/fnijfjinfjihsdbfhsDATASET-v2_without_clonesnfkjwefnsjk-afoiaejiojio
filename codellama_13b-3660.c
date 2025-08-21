//Code Llama-13B DATASET v1.0 Category: Building a CSV Reader ; Style: multivariable
/*
 * CSV Reader Program
 * ----------------
 *
 * This program reads a CSV file and prints the contents to the console.
 * It uses a multivariable style to store the data in an array of structs.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure to store the data
typedef struct {
    char name[256];
    int age;
    char gender[256];
} Person;

// Define the array of structs to store the data
Person people[100];

// Function to read the CSV file
void readCSV(const char* filename) {
    // Open the file
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    // Read the data from the file
    int i = 0;
    char line[1024];
    while (fgets(line, sizeof(line), file) != NULL) {
        // Split the line into fields
        char* field = strtok(line, ",");
        int field_index = 0;
        while (field != NULL) {
            // Store the field in the appropriate struct
            switch (field_index) {
                case 0:
                    strcpy(people[i].name, field);
                    break;
                case 1:
                    people[i].age = atoi(field);
                    break;
                case 2:
                    strcpy(people[i].gender, field);
                    break;
                default:
                    break;
            }
            field = strtok(NULL, ",");
            field_index++;
        }
        i++;
    }

    // Close the file
    fclose(file);
}

// Function to print the data
void printData() {
    // Print the data
    for (int i = 0; i < 100; i++) {
        printf("Name: %s\nAge: %d\nGender: %s\n", people[i].name, people[i].age, people[i].gender);
    }
}

int main(void) {
    // Read the CSV file
    readCSV("data.csv");

    // Print the data
    printData();

    return 0;
}