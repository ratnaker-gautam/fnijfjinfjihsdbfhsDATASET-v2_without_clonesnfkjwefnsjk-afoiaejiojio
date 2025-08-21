//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: retro
// Retro Digital Diary v1.0

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define DAY_LENGTH 20
#define ENTRY_LENGTH 100

typedef struct {
    char date[DAY_LENGTH];
    char entry[ENTRY_LENGTH];
} diary_entry_t;

diary_entry_t diary[5]; // Array to store 5 diary entries
int current_entry = 0; // Current entry index

void init_diary(); // Function to initialize diary array
void add_entry(); // Function to add a new entry
void display_entries(); // Function to display all entries

void init_diary() {
    int i;
    for (i = 0; i < 5; i++) {
        strcpy(diary[i].date, "");
        strcpy(diary[i].entry, "");
    }
}

void add_entry() {
    char date[DAY_LENGTH];
    char entry[ENTRY_LENGTH];

    printf("Enter date (mm/dd/yy): ");
    fgets(date, DAY_LENGTH, stdin);
    date[DAY_LENGTH - 1] = '\0';

    printf("Enter entry: ");
    fgets(entry, ENTRY_LENGTH, stdin);
    entry[ENTRY_LENGTH - 1] = '\0';

    strcpy(diary[current_entry].date, date);
    strcpy(diary[current_entry].entry, entry);

    current_entry++;

    if (current_entry >= 5) {
        current_entry = 0;
    }
}

void display_entries() {
    int i;
    for (i = 0; i < current_entry; i++) {
        printf("%s - %s\n", diary[i].date, diary[i].entry);
    }
}

int main() {
    init_diary();

    while (1) {
        system("clear");
        printf("Retro Digital Diary v1.0\n");
        printf("Current Entry: %d/%d\n", current_entry, 5);

        add_entry();

        display_entries();

        printf("Do you want to add another entry? (y/n): ");
        char choice = getchar();

        if (choice == 'n') {
            break;
        }
    }

    return 0;
}