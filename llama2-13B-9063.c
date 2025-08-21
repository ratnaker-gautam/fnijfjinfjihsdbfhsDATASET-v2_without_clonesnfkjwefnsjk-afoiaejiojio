//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define a struct for a person
struct person {
    char name[50];
    int age;
    char address[100];
};

// Function to read a person's details from a file
struct person read_person(FILE *file) {
    struct person p;
    fscanf(file, "%s %d %s", p.name, &p.age, p.address);
    return p;
}

// Function to write a person's details to a file
void write_person(struct person p, FILE *file) {
    fprintf(file, "%s %d %s", p.name, p.age, p.address);
}

// Function to read and write a list of people from/to a file
void read_write_list(FILE *file, struct person *list, int size) {
    int i;
    for (i = 0; i < size; i++) {
        struct person p = read_person(file);
        list[i] = p;
    }
    write_list(list, size);
}

// Function to write a list of people to a file
void write_list(struct person *list, int size, FILE *file) {
    int i;
    for (i = 0; i < size; i++) {
        write_person(list[i], file);
    }
}

int main() {
    // Open a file in read/write mode
    FILE *file = fopen("people.dat", "r+");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    // Read a list of people from the file
    struct person list[5];
    read_write_list(file, list, 5);

    // Print the list of people
    for (int i = 0; i < 5; i++) {
        printf("%d. %s %s\n", i + 1, list[i].name, list[i].address);
    }

    // Modify a person's details
    list[2].age++;

    // Write the modified list of people back to the file
    write_list(list, 5, file);

    // Close the file
    fclose(file);

    return 0;
}