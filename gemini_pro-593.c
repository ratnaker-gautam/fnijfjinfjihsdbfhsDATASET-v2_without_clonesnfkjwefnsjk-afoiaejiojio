//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Diary {
  char title[100];
  char date[11]; 
  char entry[500];
};

int main() {
  struct Diary diary[100];
  int num_entries = 0;
  int choice;

  // Initialize the diary
  for (int i = 0; i < 100; i++) {
    strcpy(diary[i].title, "");
    strcpy(diary[i].date, "");
    strcpy(diary[i].entry, "");
  }

  // Display the menu
  while (1) {
    printf("\nDigital Diary\n");
    printf("1. Add an entry\n");
    printf("2. List entries\n");
    printf("3. Read an entry\n");
    printf("4. Edit an entry\n");
    printf("5. Delete an entry\n");
    printf("6. Quit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    // Handle the user's choice
    switch (choice) {
      case 1:
        // Add an entry
        printf("Enter the title of the entry: ");
        scanf(" %[^\n]", diary[num_entries].title); // Read the title with spaces
        printf("Enter the date of the entry (YYYY-MM-DD): ");
        scanf(" %[^\n]", diary[num_entries].date); // Read the date with spaces
        printf("Enter the entry: ");
        scanf(" %[^\n]", diary[num_entries].entry); // Read the entry with spaces
        num_entries++;
        break;
      case 2:
        // List entries
        if (num_entries == 0) {
          printf("No entries found.\n");
        } else {
          for (int i = 0; i < num_entries; i++) {
            printf("%d. %s (%s)\n", i + 1, diary[i].title, diary[i].date);
          }
        }
        break;
      case 3:
        // Read an entry
        int entry_num;
        printf("Enter the number of the entry you want to read: ");
        scanf("%d", &entry_num);
        if (entry_num < 1 || entry_num > num_entries) {
          printf("Invalid entry number.\n");
        } else {
          printf("Title: %s\n", diary[entry_num - 1].title);
          printf("Date: %s\n", diary[entry_num - 1].date);
          printf("Entry: %s\n", diary[entry_num - 1].entry);
        }
        break;
      case 4:
        // Edit an entry
        int edit_num;
        printf("Enter the number of the entry you want to edit: ");
        scanf("%d", &edit_num);
        if (edit_num < 1 || edit_num > num_entries) {
          printf("Invalid entry number.\n");
        } else {
          printf("Enter the new title of the entry: ");
          scanf(" %[^\n]", diary[edit_num - 1].title); // Read the title with spaces
          printf("Enter the new date of the entry (YYYY-MM-DD): ");
          scanf(" %[^\n]", diary[edit_num - 1].date); // Read the date with spaces
          printf("Enter the new entry: ");
          scanf(" %[^\n]", diary[edit_num - 1].entry); // Read the entry with spaces
        }
        break;
      case 5:
        // Delete an entry
        int delete_num;
        printf("Enter the number of the entry you want to delete: ");
        scanf("%d", &delete_num);
        if (delete_num < 1 || delete_num > num_entries) {
          printf("Invalid entry number.\n");
        } else {
          for (int i = delete_num - 1; i < num_entries - 1; i++) {
            strcpy(diary[i].title, diary[i + 1].title);
            strcpy(diary[i].date, diary[i + 1].date);
            strcpy(diary[i].entry, diary[i + 1].entry);
          }
          num_entries--;
        }
        break;
      case 6:
        // Quit
        printf("Goodbye!\n");
        return 0;
      default:
        // Invalid choice
        printf("Invalid choice.\n");
    }
  }

  return 0;
}