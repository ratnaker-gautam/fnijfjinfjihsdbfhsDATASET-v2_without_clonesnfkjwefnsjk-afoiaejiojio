//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 1000
#define MAX_ENTRIES 50

typedef struct {
    char date[20];
    char entry[100];
} diary_entry_t;

diary_entry_t diary[MAX_ENTRIES];
int curr_entry = 0;

void init_diary() {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        strcpy(diary[i].date, "");
        strcpy(diary[i].entry, "");
    }
}

void add_entry(const char* date, const char* entry) {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(diary[i].date, date) == 0) {
            strcpy(diary[i].entry, entry);
            return;
        }
    }
    if (curr_entry >= MAX_ENTRIES) {
        printf("Error: Diary is full, cannot add new entry\n");
        return;
    }
    strcpy(diary[curr_entry].date, date);
    strcpy(diary[curr_entry].entry, entry);
    curr_entry++;
}

void view_diary() {
    int i;
    for (i = 0; i < curr_entry; i++) {
        printf("%d. %s\n", i + 1, diary[i].entry);
    }
}

int main() {
    init_diary();
    while (1) {
        printf("Add new entry (y/n)? ");
        char input = getchar();
        if (input == 'y' || input == 'Y') {
            printf("Enter date: ");
            char date[20];
            fgets(date, 20, stdin);
            printf("Enter entry: ");
            char entry[100];
            fgets(entry, 100, stdin);
            add_entry(date, entry);
        } else if (input == 'n' || input == 'N') {
            view_diary();
        } else {
            printf("Invalid input, please try again\n");
        }
    }
    return 0;
}