//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

struct entry {
    char date[20];
    char time[10];
    char text[MAX_ENTRY_LENGTH];
};

void add_entry(struct entry* entries, int num_entries, char* text) {
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    strftime(entries[num_entries].date, 20, "%m/%d/%Y", tm);
    strftime(entries[num_entries].time, 10, "%I:%M %p", tm);
    strcpy(entries[num_entries].text, text);
    num_entries++;
}

void print_entries(struct entry* entries, int num_entries) {
    printf("Digital Diary\n");
    printf("====================\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s %s\n%s\n", entries[i].date, entries[i].time, entries[i].text);
    }
}

int main() {
    struct entry entries[MAX_ENTRIES];
    int num_entries = 0;

    printf("Welcome to the Digital Diary!\n");
    printf("Please enter your name:\n");
    char name[20];
    scanf("%s", name);
    printf("Hello, %s! What would you like to do?\n", name);

    while (1) {
        printf("\nOptions:\n");
        printf("1. Write a new entry\n");
        printf("2. View entries\n");
        printf("3. Exit\n");
        printf("Please enter your choice:\n");
        char choice;
        scanf(" %c", &choice);

        switch (choice) {
            case '1':
                char text[MAX_ENTRY_LENGTH];
                printf("Enter your entry:\n");
                fgets(text, MAX_ENTRY_LENGTH, stdin);
                add_entry(entries, num_entries, text);
                printf("Entry saved!\n");
                break;
            case '2':
                print_entries(entries, num_entries);
                break;
            case '3':
                printf("Goodbye, %s!\n", name);
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}