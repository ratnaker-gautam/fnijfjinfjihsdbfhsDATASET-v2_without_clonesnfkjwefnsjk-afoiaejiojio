//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to store a diary entry
typedef struct diary_entry {
    char date[11];
    char title[31];
    char content[256];
} diary_entry;

// Function to create a new diary entry
diary_entry* create_entry() {
    diary_entry *entry = malloc(sizeof(diary_entry));
    if (entry == NULL) {
        printf("Error allocating memory for diary entry.\n");
        return NULL;
    }

    // Get the current date
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    strftime(entry->date, sizeof(entry->date), "%Y-%m-%d", tm);

    // Get the title of the entry
    printf("Enter the title of your entry: ");
    fgets(entry->title, sizeof(entry->title), stdin);
    entry->title[strlen(entry->title) - 1] = '\0';  // Remove newline character

    // Get the content of the entry
    printf("Enter the content of your entry: ");
    fgets(entry->content, sizeof(entry->content), stdin);
    entry->content[strlen(entry->content) - 1] = '\0';  // Remove newline character

    return entry;
}

// Function to print a diary entry
void print_entry(diary_entry *entry) {
    printf("Date: %s\n", entry->date);
    printf("Title: %s\n", entry->title);
    printf("Content: %s\n", entry->content);
}

// Function to save a diary entry to a file
void save_entry(diary_entry *entry, FILE *fp) {
    fprintf(fp, "%s\n", entry->date);
    fprintf(fp, "%s\n", entry->title);
    fprintf(fp, "%s\n", entry->content);
}

// Function to load a diary entry from a file
diary_entry* load_entry(FILE *fp) {
    diary_entry *entry = malloc(sizeof(diary_entry));
    if (entry == NULL) {
        printf("Error allocating memory for diary entry.\n");
        return NULL;
    }

    // Read the date of the entry
    fscanf(fp, "%s\n", entry->date);

    // Read the title of the entry
    fscanf(fp, "%s\n", entry->title);

    // Read the content of the entry
    fscanf(fp, "%s\n", entry->content);

    return entry;
}

// Function to print the menu
void print_menu() {
    printf("\n\nDigital Diary\n\n");
    printf("1. Create a new entry\n");
    printf("2. Print an entry\n");
    printf("3. Save entries to a file\n");
    printf("4. Load entries from a file\n");
    printf("5. Exit\n");
    printf("\nEnter your choice: ");
}

// Function to get the user's choice
int get_choice() {
    int choice;
    scanf("%d", &choice);
    return choice;
}

// Main function
int main() {
    // Create a linked list to store the diary entries
    struct node {
        diary_entry *entry;
        struct node *next;
    };
    struct node *head = NULL;

    // Main loop
    while (1) {
        // Print the menu
        print_menu();

        // Get the user's choice
        int choice = get_choice();

        // Handle the user's choice
        switch (choice) {
            case 1:
                // Create a new diary entry
                diary_entry *entry = create_entry();
                if (entry != NULL) {
                    // Add the new entry to the linked list
                    struct node *new_node = malloc(sizeof(struct node));
                    new_node->entry = entry;
                    new_node->next = head;
                    head = new_node;
                }
                break;

            case 2:
                // Print an entry
                if (head == NULL) {
                    printf("No entries to print.\n");
                } else {
                    // Get the date of the entry to print
                    char date[11];
                    printf("Enter the date of the entry to print (YYYY-MM-DD): ");
                    scanf("%s", date);

                    // Find the entry in the linked list
                    struct node *current = head;
                    while (current != NULL) {
                        if (strcmp(current->entry->date, date) == 0) {
                            // Print the entry
                            print_entry(current->entry);
                            break;
                        }
                        current = current->next;
                    }

                    if (current == NULL) {
                        printf("No entry found for the given date.\n");
                    }
                }
                break;

            case 3:
                // Save entries to a file
                if (head == NULL) {
                    printf("No entries to save.\n");
                } else {
                    // Get the name of the file to save to
                    char filename[256];
                    printf("Enter the name of the file to save to: ");
                    scanf("%s", filename);

                    // Open the file
                    FILE *fp = fopen(filename, "w");
                    if (fp == NULL) {
                        printf("Error opening file for writing.\n");
                    } else {
                        // Save the entries to the file
                        struct node *current = head;
                        while (current != NULL) {
                            save_entry(current->entry, fp);
                            current = current->next;
                        }

                        // Close the file
                        fclose(fp);
                    }
                }
                break;

            case 4:
                // Load entries from a file
                // Get the name of the file to load from
                char filename[256];
                printf("Enter the name of the file to load from: ");
                scanf("%s", filename);

                // Open the file
                FILE *fp = fopen(filename, "r");
                if (fp == NULL) {
                    printf("Error opening file for reading.\n");
                } else {
                    // Load the entries from the file
                    while (1) {
                        diary_entry *entry = load_entry(fp);
                        if (entry == NULL) {
                            break;
                        }

                        // Add the new entry to the linked list
                        struct node *new_node = malloc(sizeof(struct node));
                        new_node->entry = entry;
                        new_node->next = head;
                        head = new_node;
                    }

                    // Close the file
                    fclose(fp);
                }
                break;

            case 5:
                // Exit the program
                return 0;

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}