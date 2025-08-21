//Code Llama-13B DATASET v1.0 Category: Digital Diary ; Style: multivariable
// Digital Diary in C
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Structure to store entry information
typedef struct {
    char date[11];
    char title[50];
    char body[100];
} Entry;

// Function to add an entry to the diary
void addEntry(Entry *diary) {
    printf("Enter the date of the entry (DD/MM/YYYY): ");
    scanf("%10s", diary->date);

    printf("Enter the title of the entry: ");
    scanf("%49s", diary->title);

    printf("Enter the body of the entry: ");
    scanf("%99[^\n]s", diary->body);
}

// Function to display an entry from the diary
void displayEntry(Entry *diary) {
    printf("Date: %s\n", diary->date);
    printf("Title: %s\n", diary->title);
    printf("Body: %s\n", diary->body);
}

// Function to search for an entry in the diary
void searchEntry(Entry *diary) {
    char searchDate[11];
    char searchTitle[50];

    printf("Enter the date of the entry you want to search for (DD/MM/YYYY): ");
    scanf("%10s", searchDate);

    printf("Enter the title of the entry you want to search for: ");
    scanf("%49s", searchTitle);

    for (int i = 0; i < 10; i++) {
        if (strcmp(diary[i].date, searchDate) == 0 && strcmp(diary[i].title, searchTitle) == 0) {
            printf("Found entry!\n");
            displayEntry(&diary[i]);
            break;
        }
    }
}

// Function to delete an entry from the diary
void deleteEntry(Entry *diary) {
    char deleteDate[11];
    char deleteTitle[50];

    printf("Enter the date of the entry you want to delete (DD/MM/YYYY): ");
    scanf("%10s", deleteDate);

    printf("Enter the title of the entry you want to delete: ");
    scanf("%49s", deleteTitle);

    for (int i = 0; i < 10; i++) {
        if (strcmp(diary[i].date, deleteDate) == 0 && strcmp(diary[i].title, deleteTitle) == 0) {
            printf("Deleted entry!\n");
            diary[i].date[0] = '\0';
            diary[i].title[0] = '\0';
            diary[i].body[0] = '\0';
            break;
        }
    }
}

// Main function
int main() {
    Entry diary[10];
    int option;

    do {
        printf("1. Add an entry\n");
        printf("2. Display an entry\n");
        printf("3. Search for an entry\n");
        printf("4. Delete an entry\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                addEntry(&diary[0]);
                break;
            case 2:
                displayEntry(&diary[0]);
                break;
            case 3:
                searchEntry(&diary[0]);
                break;
            case 4:
                deleteEntry(&diary[0]);
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (option != 5);

    return 0;
}