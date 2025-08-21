//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_MAX_ENTRIES 100
#define ENTRY_MAX_LENGTH 256

typedef struct {
    char date[20];
    char entry[ENTRY_MAX_LENGTH];
} diary_entry_t;

diary_entry_t diary[DIARY_MAX_ENTRIES];
int curr_entry = 0;

void init_diary() {
    memset(diary, 0, sizeof(diary));
}

void add_entry(char *date, char *entry) {
    if (curr_entry == DIARY_MAX_ENTRIES) {
        printf("Error: Diary is full. Please delete some entries before adding more.\n");
        return;
    }

    strcpy(diary[curr_entry].date, date);
    strcpy(diary[curr_entry].entry, entry);
    curr_entry++;
}

void view_diary() {
    printf("Diary Entries:\n");
    for (int i = 0; i < curr_entry; i++) {
        printf("[%s] %s\n", diary[i].date, diary[i].entry);
    }
}

int main() {
    init_diary();

    while (1) {
        char date[20];
        char entry[ENTRY_MAX_LENGTH];

        printf("Enter date (mm/dd/yyyy): ");
        fgets(date, 20, stdin);
        printf("Enter entry: ");
        fgets(entry, ENTRY_MAX_LENGTH, stdin);

        add_entry(date, entry);
        view_diary();

        printf("Do you want to add another entry? (y/n): ");
        char ch = getchar();
        if (ch == 'n') break;
    }

    return 0;
}