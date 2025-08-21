//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LEN 1000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LEN];
} diary_entry;

diary_entry entries[MAX_ENTRIES];
int entry_count = 0;

void add_entry(char* date, char* entry) {
    if (entry_count >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strcpy(entries[entry_count].date, date);
    strcpy(entries[entry_count].entry, entry);
    entry_count++;
}

void display_entries() {
    printf("Digital Diary\n");
    printf("=================\n");

    for (int i = 0; i < entry_count; i++) {
        printf("%s\n%s\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    srand(time(NULL));

    char* dates[] = {"January 1, 2021", "February 14, 2021", "March 17, 2021", "April 25, 2021", "May 30, 2021", "June 15, 2021", "July 4, 2021", "August 22, 2021", "September 12, 2021", "October 31, 2021", "November 26, 2021", "December 25, 2021"};
    char* entries[] = {"Started my new job today!", "Went on a date with Sarah.", "Had a great time at the St. Patrick's Day parade.", "Went hiking in the mountains.", "Tried a new restaurant and loved it.", "Went to the beach with friends.", "Celebrated Independence Day with family.", "Went to a concert and had a blast.", "Went apple picking with my partner.", "Dressed up for Halloween and went to a party.", "Had a delicious Thanksgiving dinner with family.", "Spent Christmas with loved ones."};

    for (int i = 0; i < sizeof(dates)/sizeof(dates[0]); i++) {
        char* date = dates[i];
        char* entry = entries[i];
        add_entry(date, entry);
    }

    display_entries();

    return 0;
}