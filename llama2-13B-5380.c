//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 1000

typedef struct {
    char date[20];
    char entry[100];
} diary_entry_t;

diary_entry_t diary[DIARY_SIZE];
int current_entry = 0;

void init_diary() {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        strcpy(diary[i].date, "");
        strcpy(diary[i].entry, "");
    }
}

void add_entry(const char *date, const char *entry) {
    int i;
    for (i = 0; i < current_entry; i++) {
        if (strcmp(diary[i].date, date) > 0) {
            break;
        }
    }
    if (i == current_entry) {
        strcpy(diary[i].date, date);
        strcpy(diary[i].entry, entry);
        current_entry++;
    }
}

void display_diary() {
    int i;
    for (i = 0; i < current_entry; i++) {
        printf("%s: %s\n", diary[i].date, diary[i].entry);
    }
}

int main() {
    init_diary();

    // Example usage
    add_entry("Sunday", "Went to the park and had a picnic");
    add_entry("Monday", "Worked on a project and had a meeting");
    add_entry("Tuesday", "Went to the library and studied");

    display_diary();

    return 0;
}