//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: high level of detail
#include <stdio.h>
#include <string.h>

// Define the structure for a phonebook entry
struct phonebook {
    char name[50];
    char number[15];
};

// Function to add an entry to the phonebook
void add_entry(struct phonebook *phonebook, char *name, char *number) {
    struct phonebook newEntry;
    strcpy(newEntry.name, name);
    strcpy(newEntry.number, number);
    phonebook[strlen(phonebook) + 1] = newEntry;
}

// Function to search for an entry in the phonebook
int search_entry(struct phonebook *phonebook, char *name) {
    int i;
    for (i = 0; i < strlen(phonebook); i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            printf("Name: %s\n", phonebook[i].name);
            printf("Number: %s\n", phonebook[i].number);
            return 1;
        }
    }
    return 0;
}

// Function to display the entire phonebook
void display_phonebook(struct phonebook *phonebook) {
    int i;
    for (i = 0; i < strlen(phonebook); i++) {
        printf("Name: %s\n", phonebook[i].name);
        printf("Number: %s\n", phonebook[i].number);
    }
}

// Main function
int main() {
    // Create an empty phonebook
    struct phonebook phonebook[50];

    // Add entries to the phonebook
    add_entry(phonebook, "John", "1234567890");
    add_entry(phonebook, "Jane", "9876543210");
    add_entry(phonebook, "Alice", "5555555555");

    // Display the phonebook
    display_phonebook(phonebook);

    // Search for an entry in the phonebook
    char name[50];
    printf("Enter the name to search for: ");
    scanf("%s", name);
    search_entry(phonebook, name);

    // Exit the program
    return 0;
}