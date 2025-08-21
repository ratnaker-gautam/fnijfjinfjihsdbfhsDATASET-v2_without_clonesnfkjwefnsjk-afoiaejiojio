//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 200

struct entry {
    char date[11];
    char time[9];
    char content[MAX_ENTRY_LENGTH];
};

int num_entries = 0;
struct entry entries[MAX_ENTRIES];

void add_entry(char *date, char *time, char *content) {
    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].time, time);
    strcpy(entries[num_entries].content, content);
    num_entries++;
}

void edit_entry(int index, char *date, char *time, char *content) {
    strcpy(entries[index].date, date);
    strcpy(entries[index].time, time);
    strcpy(entries[index].content, content);
}

void delete_entry(int index) {
    for (int i = index; i < num_entries - 1; i++) {
        strcpy(entries[i].date, entries[i + 1].date);
        strcpy(entries[i].time, entries[i + 1].time);
        strcpy(entries[i].content, entries[i + 1].content);
    }
    num_entries--;
}

void print_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("%s %s - %s\n", entries[i].date, entries[i].time, entries[i].content);
    }
}

int main() {
    add_entry("2022-01-01", "12:00:00", "Hello, world!");
    add_entry("2022-01-02", "12:00:00", "How are you?");
    print_entries();
    edit_entry(0, "2022-01-03", "12:00:00", "Goodbye, world!");
    print_entries();
    delete_entry(1);
    print_entries();
    return 0;
}