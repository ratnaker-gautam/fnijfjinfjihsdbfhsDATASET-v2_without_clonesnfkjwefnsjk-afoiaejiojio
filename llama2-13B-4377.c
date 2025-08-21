//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to hold a "Happy File"
typedef struct {
    char name[50];  // Name of the file
    int age;        // Age of the file (in seconds)
    char description[100]; // Description of the file
} happy_file_t;

// Function to read a happy file
happy_file_t read_happy_file(const char* filename) {
    // Open the file in read mode
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return (happy_file_t) {0, 0, ""};
    }

    // Read the name, age, and description of the file
    char line[100];
    fgets(line, sizeof(line), file);
    sscanf(line, "%49s %d %99s", &((happy_file_t*)0)->name, &((happy_file_t*)0)->age, &((happy_file_t*)0)->description);

    // Return the happy file
    return *((happy_file_t*)0);
}

// Function to write a happy file
void write_happy_file(const char* filename, const happy_file_t* happy_file) {
    // Open the file in write mode
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }

    // Write the name, age, and description of the file
    fprintf(file, "%s %d %s\n", happy_file->name, happy_file->age, happy_file->description);

    // Close the file
    fclose(file);
}

int main() {
    // Read a happy file
    happy_file_t happy_file = read_happy_file("happy_file.txt");
    printf("Name: %s\nAge: %d\nDescription: %s\n", happy_file.name, happy_file.age, happy_file.description);

    // Write a new happy file
    happy_file_t new_happy_file = (happy_file_t) {
        .name = "New Happy File",
        .age = 100,
        .description = "This is a new happy file!"
    };
    write_happy_file("new_happy_file.txt", &new_happy_file);

    return 0;
}