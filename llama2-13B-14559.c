//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_MAX_ENTRIES 10
#define DIARY_ENTRY_LENGTH 256

typedef struct {
    char date[20];
    char entry[DIARY_ENTRY_LENGTH];
} diary_entry_t;

diary_entry_t diary[DIARY_MAX_ENTRIES];
int curr_entry = 0;

void init_diary() {
    for (int i = 0; i < DIARY_MAX_ENTRIES; i++) {
        strcpy(diary[i].date, "");
        strcpy(diary[i].entry, "");
    }
}

void add_entry(char *date, char *entry) {
    if (curr_entry < DIARY_MAX_ENTRIES) {
        strcpy(diary[curr_entry].date, date);
        strcpy(diary[curr_entry].entry, entry);
        curr_entry++;
    } else {
        printf("Oops! The diary is full! 😱\n");
    }
}

void view_entry(int entry_num) {
    if (entry_num < DIARY_MAX_ENTRIES && entry_num >= 0) {
        printf("Diary Entry %d: %s - %s\n", entry_num + 1, diary[entry_num].date, diary[entry_num].entry);
    } else {
        printf("Oops! Invalid entry number! 😱\n");
    }
}

int main() {
    init_diary();

    char date[20];
    char entry[DIARY_ENTRY_LENGTH];

    printf("Welcome to your digital diary! 😊\n");

    while (1) {
        printf("Enter a date (YYYY-MM-DD): ");
        fgets(date, 20, stdin);
        if (date[0] == '\n') {
            printf("Oops! Please enter a valid date! 😱\n");
            continue;
        }

        printf("Enter an entry: ");
        fgets(entry, DIARY_ENTRY_LENGTH, stdin);
        if (entry[0] == '\n') {
            printf("Oops! Please enter a valid entry! 😱\n");
            continue;
        }

        add_entry(date, entry);
        printf("Diary entry added successfully! 😊\n");
    }

    return 0;
}