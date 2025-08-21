//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>

// Define the database structure
typedef struct {
    int id;
    char name[50];
    char description[200];
} evidence;

// Create a database of evidence
evidence database[] = {
    { 1, "Bloody handkerchief", "A bloody handkerchief found at the scene of the crime." },
    { 2, "Torn piece of clothing", "A torn piece of clothing found near the victim's body." },
    { 3, "Footprints", "Footprints found near the scene of the crime." },
    { 4, "Weapon", "The murder weapon, a knife." },
    { 5, "Suspect", "The prime suspect in the case." }
};

// Number of evidence items in the database
int num_evidence = sizeof(database) / sizeof(evidence);

// Print the database
void print_database() {
    for (int i = 0; i < num_evidence; i++) {
        printf("Evidence %d:\n", database[i].id);
        printf(" - Name: %s\n", database[i].name);
        printf(" - Description: %s\n", database[i].description);
    }
}

// Search the database for a specific evidence item
evidence* find_evidence(int id) {
    for (int i = 0; i < num_evidence; i++) {
        if (database[i].id == id) {
            return &database[i];
        }
    }
    return NULL;
}

// Main function
int main() {
    // Print the database
    print_database();

    // Search the database for a specific evidence item
    evidence* evidence = find_evidence(3);
    if (evidence != NULL) {
        printf("Evidence found:\n");
        printf(" - Name: %s\n", evidence->name);
        printf(" - Description: %s\n", evidence->description);
    } else {
        printf("Evidence not found.\n");
    }

    return 0;
}