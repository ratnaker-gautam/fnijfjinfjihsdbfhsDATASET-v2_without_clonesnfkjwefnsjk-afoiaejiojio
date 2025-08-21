//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char title[100];
    char content[1000];
    int date;
} Entry;

int main() {
    // Create a new digital diary!
    Entry diary[100];
    int numEntries = 0;

    // Add a few sample entries
    strcpy(diary[0].title, "My First Entry");
    strcpy(diary[0].content, "This is my first entry in my digital diary. I'm so excited to start using it!");
    diary[0].date = 20230101;

    strcpy(diary[1].title, "My Second Entry");
    strcpy(diary[1].content, "Today I went to the park with my friends. We had a lot of fun playing on the swings and slides.");
    diary[1].date = 20230102;

    numEntries = 2;

    // Main loop
    while (1) {
        // Print the menu
        printf("Welcome to your digital diary!\n");
        printf("1. Add a new entry\n");
        printf("2. View an entry\n");
        printf("3. Search for an entry\n");
        printf("4. Quit\n");

        // Get the user's choice
        int choice;
        scanf("%d", &choice);

        // Handle the user's choice
        switch (choice) {
            case 1:
                // Add a new entry
                printf("Enter the title of the entry: ");
                scanf(" %[^\n]", diary[numEntries].title);

                printf("Enter the content of the entry: ");
                scanf(" %[^\n]", diary[numEntries].content);

                printf("Enter the date of the entry (YYYYMMDD): ");
                scanf("%d", &diary[numEntries].date);

                numEntries++;
                break;

            case 2:
                // View an entry
                printf("Enter the index of the entry you want to view: ");
                int index;
                scanf("%d", &index);

                if (index >= 0 && index < numEntries) {
                    printf("Title: %s\n", diary[index].title);
                    printf("Content: %s\n", diary[index].content);
                    printf("Date: %d\n", diary[index].date);
                } else {
                    printf("Invalid index\n");
                }
                break;

            case 3:
                // Search for an entry
                printf("Enter the search term: ");
                char searchTerm[100];
                scanf(" %[^\n]", searchTerm);

                for (int i = 0; i < numEntries; i++) {
                    if (strstr(diary[i].title, searchTerm) || strstr(diary[i].content, searchTerm)) {
                        printf("Found entry:\n");
                        printf("Title: %s\n", diary[i].title);
                        printf("Content: %s\n", diary[i].content);
                        printf("Date: %d\n", diary[i].date);
                    }
                }
                break;

            case 4:
                // Quit
                printf("Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}