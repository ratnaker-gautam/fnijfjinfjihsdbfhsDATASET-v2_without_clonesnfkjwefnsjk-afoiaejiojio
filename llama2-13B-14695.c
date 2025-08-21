//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_MAX_ENTRIES 100
#define ENTRY_LENGTH 256

typedef struct {
    char title[ENTRY_LENGTH];
    char text[ENTRY_LENGTH];
    time_t date;
} diary_entry_t;

diary_entry_t diary[DIARY_MAX_ENTRIES];
int num_entries = 0;

void init_diary() {
    for (int i = 0; i < DIARY_MAX_ENTRIES; i++) {
        diary[i].title[0] = '\0';
        diary[i].text[0] = '\0';
        diary[i].date = 0;
    }
}

void add_entry(char *title, char *text) {
    if (num_entries >= DIARY_MAX_ENTRIES) {
        printf("Error: Diary is full, cannot add new entry\n");
        return;
    }
    strcpy(diary[num_entries].title, title);
    strcpy(diary[num_entries].text, text);
    diary[num_entries].date = time(NULL);
    num_entries++;
}

void view_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("Entry %d: %s - %s\n", i + 1, diary[i].title, diary[i].text);
    }
}

int main() {
    init_diary();

    char title[ENTRY_LENGTH];
    char text[ENTRY_LENGTH];

    printf("Welcome to my digital diary!\n");

    while (1) {
        printf("Add new entry (type 'q' to quit): ");
        fgets(title, ENTRY_LENGTH, stdin);
        printf("Add text: ");
        fgets(text, ENTRY_LENGTH, stdin);
        add_entry(title, text);
    }

    view_entries();

    return 0;
}