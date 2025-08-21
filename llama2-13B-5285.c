//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ncurses.h>

#define DIARY_SIZE 10000
#define MAX_ENTRIES 100

typedef struct {
    char date[20];
    char entry[100];
} diary_entry_t;

diary_entry_t diary[MAX_ENTRIES];
int curr_entry = 0;

void init_diary() {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        diary[i].date[0] = '\0';
        diary[i].entry[0] = '\0';
    }
}

void add_entry(char *date, char *entry) {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(diary[i].date, date) == 0) {
            strcpy(diary[i].entry, entry);
            break;
        }
    }
    if (i == MAX_ENTRIES) {
        printf("Error: Diary full, cannot add new entry\n");
        return;
    }
}

void display_diary() {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        printf("%s - %s\n", diary[i].date, diary[i].entry);
    }
}

void main() {
    init_diary();

    while (1) {
        char date[20];
        char entry[100];
        printf("Enter date (mm/dd/yyyy): ");
        fgets(date, 20, stdin);
        printf("Enter entry: ");
        fgets(entry, 100, stdin);
        add_entry(date, entry);
        display_diary();
    }
}