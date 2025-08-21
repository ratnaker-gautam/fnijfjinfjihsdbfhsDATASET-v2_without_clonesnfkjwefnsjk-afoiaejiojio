//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 5000

struct entry {
    char date[20];
    char time[10];
    char content[MAX_ENTRY_LENGTH];
};

void add_entry(struct entry* entries, int count, char* content) {
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    strftime(entries[count].date, sizeof(entries[count].date), "%Y-%m-%d", tm);
    strftime(entries[count].time, sizeof(entries[count].time), "%H:%M:%S", tm);
    strncpy(entries[count].content, content, MAX_ENTRY_LENGTH - 1);
    entries[count].content[MAX_ENTRY_LENGTH - 1] = '\0';
    count++;
}

void print_entries(struct entry* entries, int count) {
    printf("Date\tTime\tContent\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%s\t%s\n", entries[i].date, entries[i].time, entries[i].content);
    }
}

int main() {
    char content[MAX_ENTRY_LENGTH];
    struct entry entries[MAX_ENTRIES];
    int count = 0;

    printf("Welcome to your digital diary!\n");
    printf("Press enter to add a new entry.\n");

    while (count < MAX_ENTRIES) {
        fgets(content, sizeof(content), stdin);
        add_entry(entries, count, content);
        printf("\n");
        count++;
    }

    printf("Your entries:\n");
    print_entries(entries, count);

    return 0;
}