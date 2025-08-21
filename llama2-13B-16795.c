//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_ENTRIES 10
#define MAX_LENGTH 256

typedef struct {
    char date[20];
    char entry[MAX_LENGTH];
} diary_entry_t;

diary_entry_t diary[DIARY_ENTRIES];
int curr_entry = 0;

void init_diary() {
    int i;
    for (i = 0; i < DIARY_ENTRIES; i++) {
        strcpy(diary[i].date, "");
        strcpy(diary[i].entry, "");
    }
}

void add_entry(char *date, char *entry) {
    int i;
    for (i = 0; i < DIARY_ENTRIES; i++) {
        if (strcmp(diary[i].date, "") == 0) {
            strcpy(diary[i].date, date);
            strcpy(diary[i].entry, entry);
            break;
        }
    }
}

void display_diary() {
    int i;
    for (i = 0; i < DIARY_ENTRIES; i++) {
        printf("%s - %s\n", diary[i].date, diary[i].entry);
    }
}

int main() {
    init_diary();

    // Example usage
    add_entry("Monday", "Woke up late, had breakfast at home.");
    add_entry("Tuesday", "Met with John and discussed project plans.");
    add_entry("Wednesday", "Worked on project all day, made good progress.");

    display_diary();

    return 0;
}