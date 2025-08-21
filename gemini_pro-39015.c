//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_NUMBER_LEN 20
#define MAX_ENTRIES 100

typedef struct {
    char name[MAX_NAME_LEN];
    char number[MAX_NUMBER_LEN];
} phonebook_entry_t;

phonebook_entry_t phonebook[MAX_ENTRIES];
int num_entries = 0;

int main() {
    // Initialize the phonebook
    for (int i = 0; i < MAX_ENTRIES; i++) {
        strcpy(phonebook[i].name, "");
        strcpy(phonebook[i].number, "");
    }

    // Get user input
    while (1) {
        printf("> ");
        char input[100];
        fgets(input, sizeof(input), stdin);

        // Parse user input
        char command[20];
        char arg1[50];
        char arg2[50];
        sscanf(input, "%s %s %s", command, arg1, arg2);

        // Process user input
        if (strcmp(command, "add") == 0) {
            // Add a new entry to the phonebook
            if (num_entries >= MAX_ENTRIES) {
                printf("Phonebook is full!\n");
            } else {
                strcpy(phonebook[num_entries].name, arg1);
                strcpy(phonebook[num_entries].number, arg2);
                num_entries++;
            }
        } else if (strcmp(command, "remove") == 0) {
            // Remove an entry from the phonebook
            int index = -1;
            for (int i = 0; i < num_entries; i++) {
                if (strcmp(phonebook[i].name, arg1) == 0) {
                    index = i;
                    break;
                }
            }
            if (index == -1) {
                printf("Entry not found!\n");
            } else {
                for (int i = index; i < num_entries - 1; i++) {
                    strcpy(phonebook[i].name, phonebook[i + 1].name);
                    strcpy(phonebook[i].number, phonebook[i + 1].number);
                }
                num_entries--;
            }
        } else if (strcmp(command, "find") == 0) {
            // Find an entry in the phonebook
            int index = -1;
            for (int i = 0; i < num_entries; i++) {
                if (strcmp(phonebook[i].name, arg1) == 0) {
                    index = i;
                    break;
                }
            }
            if (index == -1) {
                printf("Entry not found!\n");
            } else {
                printf("%s: %s\n", phonebook[index].name, phonebook[index].number);
            }
        } else if (strcmp(command, "list") == 0) {
            // List all entries in the phonebook
            for (int i = 0; i < num_entries; i++) {
                printf("%s: %s\n", phonebook[i].name, phonebook[i].number);
            }
        } else if (strcmp(command, "quit") == 0) {
            // Quit the program
            break;
        } else {
            // Invalid command
            printf("Invalid command!\n");
        }
    }

    return 0;
}