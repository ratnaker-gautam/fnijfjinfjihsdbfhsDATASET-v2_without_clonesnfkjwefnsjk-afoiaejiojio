//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

typedef struct entry {
    char date[20];
    char time[20];
    char content[MAX_ENTRY_LENGTH];
} Entry;

void add_entry(Entry* diary, int num_entries, char* content) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary is full!\n");
        return;
    }

    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    strftime(diary[num_entries].date, 20, "%Y-%m-%d", tm);
    strftime(diary[num_entries].time, 20, "%H:%M:%S", tm);

    strncpy(diary[num_entries].content, content, MAX_ENTRY_LENGTH);
    diary[num_entries].content[MAX_ENTRY_LENGTH - 1] = '\0';

    num_entries++;
}

void view_entries(Entry* diary, int num_entries) {
    printf("Diary Entries:\n");
    printf("-----------------\n");

    for (int i = 0; i < num_entries; i++) {
        printf("%s %s - %s\n", diary[i].date, diary[i].time, diary[i].content);
    }
}

int main() {
    Entry diary[MAX_ENTRIES];
    int num_entries = 0;

    srand(time(NULL));
    add_entry(diary, num_entries, "Hello World!");
    add_entry(diary, num_entries, "Today was a good day. I did some programming and learned something new.");

    view_entries(diary, num_entries);

    return 0;
}