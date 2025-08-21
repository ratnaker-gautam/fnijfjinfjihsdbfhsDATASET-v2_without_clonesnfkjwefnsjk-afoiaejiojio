//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of fields in a resume
#define MAX_FIELDS 10

// Define the maximum length of a field name
#define MAX_FIELD_NAME_LENGTH 50

// Define the maximum length of a field value
#define MAX_FIELD_VALUE_LENGTH 100

// Define the structure of a resume field
typedef struct {
    char name[MAX_FIELD_NAME_LENGTH];
    char value[MAX_FIELD_VALUE_LENGTH];
} ResumeField;

// Define the structure of a resume
typedef struct {
    int numFields;
    ResumeField fields[MAX_FIELDS];
} Resume;

// Function to initialize a resume
void initResume(Resume* r) {
    r->numFields = 0;
}

// Function to add a field to a resume
void addField(Resume* r, char* name, char* value) {
    if (r->numFields >= MAX_FIELDS) {
        printf("Error: Maximum number of fields reached.\n");
        return;
    }

    strcpy(r->fields[r->numFields].name, name);
    strcpy(r->fields[r->numFields].value, value);

    r->numFields++;
}

// Function to print a resume
void printResume(Resume* r) {
    printf("Resume:\n");

    for (int i = 0; i < r->numFields; i++) {
        printf("%s: %s\n", r->fields[i].name, r->fields[i].value);
    }
}

// Main function
int main() {
    Resume r;
    initResume(&r);

    // Add fields to the resume
    addField(&r, "Name", "John Doe");
    addField(&r, "Email", "johndoe@example.com");
    addField(&r, "Phone", "555-1234");
    addField(&r, "Address", "123 Main St");

    // Print the resume
    printResume(&r);

    return 0;
}