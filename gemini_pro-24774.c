//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1024

typedef struct {
    time_t timestamp;
    char entry[MAX_ENTRY_LENGTH];
} diary_entry;

int main() {
    // Create a decentralized digital diary with 100 entries
    diary_entry diary[MAX_ENTRIES];

    // Initialize the diary with empty entries
    for (int i = 0; i < MAX_ENTRIES; i++) {
        diary[i].timestamp = 0;
        strcpy(diary[i].entry, "");
    }

    // Read commands from the user
    while (1) {
        char command[100];
        printf("Enter a command (add, view, delete, quit): ");
        scanf("%s", command);

        // Add a new entry to the diary
        if (strcmp(command, "add") == 0) {
            // Get the entry from the user
            char entry[MAX_ENTRY_LENGTH];
            printf("Enter your entry: ");
            scanf(" %[^\n]s", entry);

            // Add the entry to the diary
            int i;
            for (i = 0; i < MAX_ENTRIES; i++) {
                if (diary[i].timestamp == 0) {
                    diary[i].timestamp = time(NULL);
                    strcpy(diary[i].entry, entry);
                    break;
                }
            }

            // If the diary is full, print an error message
            if (i == MAX_ENTRIES) {
                printf("The diary is full.\n");
            }
        }

        // View an entry from the diary
        else if (strcmp(command, "view") == 0) {
            // Get the index of the entry from the user
            int index;
            printf("Enter the index of the entry you want to view: ");
            scanf("%d", &index);

            // Print the entry
            if (index >= 0 && index < MAX_ENTRIES && diary[index].timestamp != 0) {
                printf("Entry %d:\n", index);
                printf("Timestamp: %s\n", ctime(&diary[index].timestamp));
                printf("Entry: %s\n", diary[index].entry);
            } else {
                printf("Invalid index.\n");
            }
        }

        // Delete an entry from the diary
        else if (strcmp(command, "delete") == 0) {
            // Get the index of the entry from the user
            int index;
            printf("Enter the index of the entry you want to delete: ");
            scanf("%d", &index);

            // Delete the entry
            if (index >= 0 && index < MAX_ENTRIES && diary[index].timestamp != 0) {
                diary[index].timestamp = 0;
                strcpy(diary[index].entry, "");
            } else {
                printf("Invalid index.\n");
            }
        }

        // Quit the program
        else if (strcmp(command, "quit") == 0) {
            break;
        }

        // Print an error message for invalid commands
        else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}