//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_ENTRIES 10
#define ENTRY_LENGTH 256

typedef struct {
    char date[16];
    char entry[ENTRY_LENGTH];
} diary_entry_t;

diary_entry_t diary[DIARY_ENTRIES];
int curr_entry = 0;

void init_diary() {
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    strftime(diary[0].date, sizeof(diary[0].date), "%Y-%m-%d", tm);
    diary[0].entry[0] = '\0';
}

void add_entry(const char *entry) {
    if (curr_entry < DIARY_ENTRIES) {
        strcpy(diary[curr_entry].entry, entry);
        diary[curr_entry].date[15] = '\0';
        curr_entry++;
    }
}

void display_diary() {
    printf("Digital Diary:\n");
    for (int i = 0; i < curr_entry; i++) {
        printf("%s\n", diary[i].date);
        printf("   %s\n", diary[i].entry);
    }
}

int main() {
    init_diary();

    // Add some entries
    add_entry("Woke up feeling refreshed and ready for the day!");
    add_entry("Had a productive meeting at work.");
    add_entry("Learned a new skill at a coding workshop.");

    // Display the diary
    display_diary();

    return 0;
}