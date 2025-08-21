//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

#define MAX_ENTRIES 100
#define ENTRY_SIZE 100

typedef struct {
    char date[20];
    char entry[100];
} diary_entry;

diary_entry entries[MAX_ENTRIES];
int curr_entry = 0;

void init_diary() {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        strcpy(entries[i].date, "");
        strcpy(entries[i].entry, "");
    }
}

void add_entry() {
    char date[20];
    char entry[100];
    struct tm now;

    // Get the current date and time
    time_t now_time = time(NULL);
    localtime_r(&now_time, &now);
    strftime(date, sizeof(date), "%Y-%m-%d", &now);

    // Ask the user for their entry
    printf("What's your entry for %s? ", date);
    fgets(entry, sizeof(entry), stdin);

    // Add the entry to the diary
    strcpy(entries[curr_entry].date, date);
    strcpy(entries[curr_entry].entry, entry);
    curr_entry++;

    // Check if the diary is full
    if (curr_entry >= MAX_ENTRIES) {
        printf("Your diary is full! Would you like to delete an entry to make room for this one? (y/n) ");
        char delete_response;
        scanf(" %c", &delete_response);
        if (delete_response == 'y') {
            // Ask the user to select the entry to delete
            int delete_index = 0;
            while (delete_index < curr_entry) {
                printf("%d) %s\n", delete_index + 1, entries[delete_index].date);
                if (strcmp(entries[delete_index].date, date) == 0) break;
                delete_index++;
            }
            if (delete_index != curr_entry) {
                // Delete the selected entry
                memmove(entries + delete_index, entries + delete_index + 1,
                        (curr_entry - delete_index) * sizeof(diary_entry));
                curr_entry--;
            }
        }
    }
}

void display_diary() {
    int i;
    for (i = 0; i < curr_entry; i++) {
        printf("%d) %s\n", i + 1, entries[i].date);
    }
}

int main() {
    init_diary();

    while (1) {
        printf("What would you like to do? (a) Add an entry, (d) Display the diary, (q) Quit\n");
        char response;
        scanf(" %c", &response);

        if (response == 'a') {
            add_entry();
        } else if (response == 'd') {
            display_diary();
        } else if (response == 'q') {
            break;
        }
    }

    return 0;
}