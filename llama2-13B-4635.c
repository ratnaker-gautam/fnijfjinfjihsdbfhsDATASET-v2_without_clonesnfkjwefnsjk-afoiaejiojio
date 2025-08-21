//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 1000
#define MAX_ENTRIES 100

typedef struct {
    char date[20];
    char entry[100];
} diary_entry_t;

diary_entry_t diary[MAX_ENTRIES];
int current_entry = 0;

void init_diary() {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        strcpy(diary[i].date, "");
        strcpy(diary[i].entry, "");
    }
}

void add_entry(const char *date, const char *entry) {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(diary[i].date, date) == 0) {
            strcpy(diary[i].entry, entry);
            return;
        }
    }
    if (i == MAX_ENTRIES) {
        printf("Error: Diary is full, cannot add new entry.\n");
        return;
    }
    strcpy(diary[i].date, date);
    strcpy(diary[i].entry, entry);
    current_entry = i;
}

void display_diary() {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        printf("%d - %s\n", i + 1, diary[i].entry);
    }
}

int main() {
    init_diary();
    char date[20];
    char entry[100];

    // Example usage
    printf("Adding entry for %s\n", "January 1st");
    add_entry("January 1st", "New Year's Day");
    printf("Adding entry for %s\n", "January 2nd");
    add_entry("January 2nd", "First snowfall");
    display_diary();

    return 0;
}