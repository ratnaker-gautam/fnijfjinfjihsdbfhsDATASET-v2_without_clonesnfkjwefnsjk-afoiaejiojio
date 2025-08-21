//Code Llama-13B DATASET v1.0 Category: Digital Diary ; Style: Ada Lovelace
/*
 * Digital Diary
 *
 * A program to keep a digital diary, inspired by Ada Lovelace.
 *
 * Usage:
 *   $ ./digital-diary
 *
 *   To add a new entry, press 'n' and enter the entry.
 *   To view the diary, press 'v' and enter the date.
 *   To exit, press 'q'.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

// Entry structure
typedef struct {
    char date[11];
    char entry[1000];
} Entry;

// Diary structure
typedef struct {
    Entry entries[MAX_ENTRIES];
    int num_entries;
} Diary;

// Function prototypes
void print_menu();
void add_entry(Diary *diary);
void view_diary(Diary *diary);

int main() {
    Diary diary = {.num_entries = 0};

    // Main loop
    char command;
    do {
        print_menu();
        scanf(" %c", &command);

        switch (command) {
            case 'n':
                add_entry(&diary);
                break;
            case 'v':
                view_diary(&diary);
                break;
            case 'q':
                return 0;
            default:
                printf("Invalid command\n");
                break;
        }
    } while (command != 'q');

    return 0;
}

void print_menu() {
    printf("Menu:\n");
    printf("  n - Add a new entry\n");
    printf("  v - View the diary\n");
    printf("  q - Quit\n");
}

void add_entry(Diary *diary) {
    if (diary->num_entries >= MAX_ENTRIES) {
        printf("Diary is full\n");
        return;
    }

    printf("Enter date (dd/mm/yyyy): ");
    scanf("%10s", diary->entries[diary->num_entries].date);
    printf("Enter entry: ");
    scanf("%999[^\n]", diary->entries[diary->num_entries].entry);

    diary->num_entries++;
}

void view_diary(Diary *diary) {
    printf("Viewing diary:\n");

    for (int i = 0; i < diary->num_entries; i++) {
        printf("Date: %s\n", diary->entries[i].date);
        printf("Entry: %s\n", diary->entries[i].entry);
        printf("\n");
    }
}