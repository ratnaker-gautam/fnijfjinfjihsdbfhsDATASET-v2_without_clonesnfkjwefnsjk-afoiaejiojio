//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000
#define MIN_ENTRY_LENGTH 5

typedef struct {
    char text[MAX_ENTRY_LENGTH];
    time_t timestamp;
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* text) {
    if(num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    if(strlen(text) < MIN_ENTRY_LENGTH) {
        printf("Error: Entry must be at least %d characters long.\n", MIN_ENTRY_LENGTH);
        return;
    }

    strcpy(entries[num_entries].text, text);
    entries[num_entries].timestamp = time(NULL);
    num_entries++;
}

void display_entries() {
    printf("Digital Diary\n\n");
    printf("--------------------\n");
    printf("Date and Time\t\tEntry\n");
    printf("--------------------\n");

    for(int i=0; i<num_entries; i++) {
        printf("%s\t\t%s\n", ctime(&entries[i].timestamp), entries[i].text);
    }
    printf("\n");
}

void search_entries(char* keyword) {
    printf("Search results for '%s':\n", keyword);
    printf("--------------------\n");
    printf("Date and Time\t\tEntry\n");
    printf("--------------------\n");

    for(int i=0; i<num_entries; i++) {
        if(strstr(entries[i].text, keyword)) {
            printf("%s\t\t%s\n", ctime(&entries[i].timestamp), entries[i].text);
        }
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    add_entry("Hello, World!");
    add_entry("This is my digital diary.");
    add_entry("I can write anything I want here.");
    add_entry("I love programming in C.");

    display_entries();

    search_entries("diary");
    search_entries("programming");

    return 0;
}