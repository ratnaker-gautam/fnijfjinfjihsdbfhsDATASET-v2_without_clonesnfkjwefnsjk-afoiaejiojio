//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

#define MAX_NAME_LEN 256
#define MAX_DESCR_LEN 512

// Structure to hold a person's name and description
typedef struct {
    char name[MAX_NAME_LEN];
    char descr[MAX_DESCR_LEN];
} person_t;

// Function to create a new person
person_t* create_person(char* name, char* descr) {
    // Check if name and descr are not NULL
    if (name == NULL || descr == NULL) {
        printf("Error: One or both of the parameters are NULL\n");
        return NULL;
    }

    // Allocate memory for the person structure
    person_t* p = (person_t*) malloc(sizeof(person_t));
    if (p == NULL) {
        printf("Error: Memory allocation failed\n");
        return NULL;
    }

    // Copy the name and descr into the structure
    strcpy(p->name, name);
    strcpy(p->descr, descr);

    return p;
}

// Function to print a person's details
void print_person(person_t* p) {
    printf("Name: %s\n", p->name);
    printf("Description: %s\n", p->descr);
}

int main() {
    // Create a person
    person_t* p = create_person("Alice", "A brilliant programmer");
    if (p == NULL) {
        printf("Error: Creating person failed\n");
        return 1;
    }

    // Print the person's details
    print_person(p);

    // Get a random name and description from the user
    char* name = NULL;
    char* descr = NULL;
    do {
        printf("Enter a name (max %d characters): ", MAX_NAME_LEN);
        fgets(name, MAX_NAME_LEN, stdin);
        name[MAX_NAME_LEN - 1] = '\0'; // Truncate the input to MAX_NAME_LEN - 1

        printf("Enter a description (max %d characters): ", MAX_DESCR_LEN);
        fgets(descr, MAX_DESCR_LEN, stdin);
        descr[MAX_DESCR_LEN - 1] = '\0'; // Truncate the input to MAX_DESCR_LEN - 1
    } while (name[0] == '\0' || descr[0] == '\0');

    // Create a new person with the random name and description
    p = create_person(name, descr);
    if (p == NULL) {
        printf("Error: Creating person failed\n");
        return 1;
    }

    // Print the person's details
    print_person(p);

    return 0;
}