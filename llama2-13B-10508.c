//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define GRATITUDE_MAX_ENTRIES 10
#define GRATITUDE_ENTRY_LENGTH 256

typedef struct {
    char date[20];
    char entry[GRATITUDE_ENTRY_LENGTH];
} gratitude_entry_t;

typedef struct {
    gratitude_entry_t entries[GRATITUDE_MAX_ENTRIES];
    int curr_entry;
} gratitude_t;

void init_gratitude(gratitude_t *gratitude) {
    memset(gratitude, 0, sizeof(gratitude_t));
    gratitude->curr_entry = 0;
}

void add_gratitude(gratitude_t *gratitude, const char *date, const char *entry) {
    if (gratitude->curr_entry >= GRATITUDE_MAX_ENTRIES) {
        printf("Error: Maximum number of gratitude entries reached. Please delete some entries before adding new ones.\n");
        return;
    }

    strcpy(gratitude->entries[gratitude->curr_entry].date, date);
    strcpy(gratitude->entries[gratitude->curr_entry].entry, entry);
    gratitude->curr_entry++;
}

void display_gratitude(gratitude_t *gratitude) {
    printf("--- Gratitude Log ---\n");
    for (int i = 0; i < gratitude->curr_entry; i++) {
        printf("[%s] - %s\n", gratitude->entries[i].date, gratitude->entries[i].entry);
    }
    printf("--- End of Gratitude Log ---\n");
}

int main() {
    gratitude_t gratitude;
    init_gratitude(&gratitude);

    // Add some gratitude entries
    add_gratitude(&gratitude, "2023-02-20", "I am grateful for my loving family.");
    add_gratitude(&gratitude, "2023-02-21", "I am grateful for my cozy home.");
    add_gratitude(&gratitude, "2023-02-22", "I am grateful for my delicious breakfast.");

    // Display the gratitude log
    display_gratitude(&gratitude);

    return 0;
}