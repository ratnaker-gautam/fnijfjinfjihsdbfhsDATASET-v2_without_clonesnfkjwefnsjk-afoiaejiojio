//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

struct entry {
    time_t timestamp;
    char text[MAX_ENTRY_LENGTH];
};

void add_entry(struct entry* diary, int num_entries, char* text) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary is full. Cannot add more entries.\n");
        return;
    }

    strncpy(diary[num_entries].text, text, MAX_ENTRY_LENGTH);
    diary[num_entries].timestamp = time(NULL);
    num_entries++;
}

void print_entry(struct entry entry) {
    printf("%.24s - %s\n", ctime(&entry.timestamp), entry.text);
}

void print_diary(struct entry* diary, int num_entries) {
    printf("Digital Diary:\n");
    for (int i = 0; i < num_entries; i++) {
        print_entry(diary[i]);
    }
}

int main() {
    struct entry diary[MAX_ENTRIES];
    int num_entries = 0;

    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        char text[MAX_ENTRY_LENGTH];
        sprintf(text, "Entry %d: Lorem ipsum dolor sit amet, consectetur adipiscing elit. Sed feugiat nibh vitae elit efficitur, vel gravida leo bibendum. ", i+1);
        add_entry(diary, num_entries, text);
    }

    print_diary(diary, num_entries);

    return 0;
}