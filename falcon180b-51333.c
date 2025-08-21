//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1024

struct entry {
    char date[32];
    char time[32];
    char content[MAX_ENTRY_LENGTH];
};

void add_entry(struct entry* entries, int count, char* content) {
    if (count >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    struct tm now = {0};
    time_t rawtime;
    time(&rawtime);
    localtime_r(&rawtime, &now);

    strftime(entries[count].date, 32, "%Y-%m-%d", &now);
    strftime(entries[count].time, 32, "%H:%M:%S", &now);

    strncpy(entries[count].content, content, MAX_ENTRY_LENGTH - 1);
    entries[count].content[MAX_ENTRY_LENGTH - 1] = '\0';

    count++;
}

void view_entries(struct entry* entries, int count) {
    if (count == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Date\tTime\tContent\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%s\t%s\n", entries[i].date, entries[i].time, entries[i].content);
    }
}

int main() {
    struct entry entries[MAX_ENTRIES] = {0};
    int count = 0;

    char input[MAX_ENTRY_LENGTH] = {0};
    while (1) {
        printf("Enter your thoughts: ");
        fgets(input, MAX_ENTRY_LENGTH, stdin);

        char* content = input;
        while (*content!= '\0' && *content!= '\n') {
            if (!isprint(*content)) {
                *content = '\0';
                break;
            }
            content++;
        }

        add_entry(entries, count, input);
        count++;
    }

    view_entries(entries, count);

    return 0;
}