//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of suspects and clues
#define MAX_SUSPECTS 10
#define MAX_CLUES 10

// Define the data structures for the suspects and clues
typedef struct {
    char name[50];
    int age;
    char occupation[50];
    char alibi[50];
} suspect_t;

typedef struct {
    char description[50];
    char location[50];
    char time[50];
} clue_t;

// Define the database of suspects and clues
suspect_t suspects[MAX_SUSPECTS];
clue_t clues[MAX_CLUES];

// Initialize the database with some sample data
void initialize_database() {
    // Suspects
    strcpy(suspects[0].name, "Sherlock Holmes");
    suspects[0].age = 40;
    strcpy(suspects[0].occupation, "Detective");
    strcpy(suspects[0].alibi, "Was investigating a case");

    strcpy(suspects[1].name, "Dr. Watson");
    suspects[1].age = 35;
    strcpy(suspects[1].occupation, "Doctor");
    strcpy(suspects[1].alibi, "Was treating a patient");

    strcpy(suspects[2].name, "Mycroft Holmes");
    suspects[2].age = 45;
    strcpy(suspects[2].occupation, "Government agent");
    strcpy(suspects[2].alibi, "Was on a secret mission");

    // Clues
    strcpy(clues[0].description, "A bloody fingerprint");
    strcpy(clues[0].location, "On the murder weapon");
    strcpy(clues[0].time, "Time of murder");

    strcpy(clues[1].description, "A torn piece of clothing");
    strcpy(clues[1].location, "Near the body");
    strcpy(clues[1].time, "Time of murder");

    strcpy(clues[2].description, "A witness statement");
    strcpy(clues[2].location, "Near the crime scene");
    strcpy(clues[2].time, "After the murder");
}

// Print the database to the console
void print_database() {
    int i;

    printf("Suspects:\n");
    for (i = 0; i < MAX_SUSPECTS; i++) {
        printf("  %s (%d) - %s - %s\n", suspects[i].name, suspects[i].age, suspects[i].occupation, suspects[i].alibi);
    }

    printf("\nClues:\n");
    for (i = 0; i < MAX_CLUES; i++) {
        printf("  %s - %s - %s\n", clues[i].description, clues[i].location, clues[i].time);
    }
}

// Query the database for suspects matching a given criteria
void query_database(char *criteria) {
    int i;
    int found = 0;

    printf("Searching for suspects matching the following criteria: %s\n", criteria);

    for (i = 0; i < MAX_SUSPECTS; i++) {
        if (strstr(suspects[i].name, criteria) != NULL ||
            strstr(suspects[i].occupation, criteria) != NULL ||
            strstr(suspects[i].alibi, criteria) != NULL) {
            printf("  %s (%d) - %s - %s\n", suspects[i].name, suspects[i].age, suspects[i].occupation, suspects[i].alibi);
            found = 1;
        }
    }

    if (!found) {
        printf("No suspects found matching the given criteria.\n");
    }
}

// Main function
int main() {
    // Initialize the database
    initialize_database();

    // Print the database to the console
    print_database();

    // Query the database for suspects matching a given criteria
    query_database("Sherlock");

    return 0;
}