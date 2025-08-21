//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 1000

struct entry {
    time_t timestamp;
    char text[MAX_LENGTH];
};

struct entry diary[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* text) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary is full.\n");
        return;
    }
    struct entry new_entry;
    strncpy(new_entry.text, text, MAX_LENGTH);
    new_entry.timestamp = time(NULL);
    diary[num_entries++] = new_entry;
    printf("Entry added.\n");
}

void view_entries() {
    if (num_entries == 0) {
        printf("Diary is empty.\n");
        return;
    }
    for (int i = 0; i < num_entries; i++) {
        printf("Entry %d:\n", i+1);
        printf("Timestamp: %s\n", ctime(&diary[i].timestamp));
        printf("Text: %s\n", diary[i].text);
        printf("\n");
    }
}

void search_entries(char* keyword) {
    if (num_entries == 0) {
        printf("Diary is empty.\n");
        return;
    }
    for (int i = 0; i < num_entries; i++) {
        if (strstr(diary[i].text, keyword)) {
            printf("Entry %d:\n", i+1);
            printf("Timestamp: %s\n", ctime(&diary[i].timestamp));
            printf("Text: %s\n", diary[i].text);
            printf("\n");
        }
    }
}

int main() {
    srand(time(NULL));
    add_entry("Dear Diary, today I started writing a digital diary program in C. It's going to be awesome!");
    add_entry("I spent hours coding and debugging, but finally got the basic structure working.");
    add_entry("I added functionality to view all entries and search for specific keywords.");
    view_entries();
    search_entries("coding");
    return 0;
}