//Gemma-7B DATASET v1.0 Category: Mailing list manager ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

// Define the two warring factions
#define TEAM_RED "Red Capulets"
#define TEAM_GREEN "Green Montagues"

// Define the structure of a mailing list entry
typedef struct MailEntry {
    char name[50];
    char email[50];
    char team;
} MailEntry;

// Create an array of mailing list entries
MailEntry entries[100];

// Function to add a new entry to the mailing list
void addEntry(char *name, char *email, char team) {
    int i = 0;
    for (i = 0; i < 100; i++) {
        if (entries[i].name[0] == '\0') {
            strcpy(entries[i].name, name);
            strcpy(entries[i].email, email);
            entries[i].team = team;
            return;
        }
    }

    // If no empty slot is found, expand the array
    printf("Error: Mailing list is full.\n");
}

// Function to print the mailing list
void printEntries() {
    int i = 0;
    for (i = 0; i < 100; i++) {
        if (entries[i].name[0] != '\0') {
            printf("%s (Team: %s) - Email: %s\n", entries[i].name, entries[i].team, entries[i].email);
        }
    }
}

// Main function
int main() {
    // Add some sample entries
    addEntry("Romeo Montague", "romeo@montague.com", TEAM_GREEN);
    addEntry("Juliet Capulet", "juliet@capulet.com", TEAM_RED);
    addEntry(" Mercutio Capulet", "mercutio@capulet.com", TEAM_RED);
    addEntry("Benvolio Montague", "benvolio@montague.com", TEAM_GREEN);

    // Print the mailing list
    printEntries();

    return 0;
}