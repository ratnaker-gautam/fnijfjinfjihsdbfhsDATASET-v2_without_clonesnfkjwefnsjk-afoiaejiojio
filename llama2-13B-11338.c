//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define GRATITUDE_BOOK_SIZE 100

typedef struct gratitude_entry {
    char date[20];
    char description[50];
    char feeling[20];
} gratitude_entry_t;

gratitude_entry_t gratitude_list[GRATITUDE_BOOK_SIZE];
int current_entry = 0;

void add_gratitude(char *date, char *description, char *feeling) {
    gratitude_entry_t new_entry;
    strcpy(new_entry.date, date);
    strcpy(new_entry.description, description);
    strcpy(new_entry.feeling, feeling);
    gratitude_list[current_entry] = new_entry;
    current_entry++;
    if (current_entry >= GRATITUDE_BOOK_SIZE) {
        current_entry = 0;
    }
}

void display_gratitude() {
    int i;
    for (i = 0; i < current_entry; i++) {
        printf("Date: %s\n", gratitude_list[i].date);
        printf("Description: %s\n", gratitude_list[i].description);
        printf("Feeling: %s\n", gratitude_list[i].feeling);
    }
}

int main() {
    setbuf(stdout, NULL);

    // Add some gratitude entries
    add_gratitude("Today", "I am grateful for my cozy home", "happy");
    add_gratitude("Yesterday", "I am grateful for my loving family", "blessed");
    add_gratitude("Last Week", "I am grateful for my good health", "thankful");

    // Display the gratitude entries
    display_gratitude();

    return 0;
}