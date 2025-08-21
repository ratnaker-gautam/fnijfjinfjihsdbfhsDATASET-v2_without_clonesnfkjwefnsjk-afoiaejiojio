//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100

typedef struct {
    char title[100];
    char content[500];
    time_t timestamp;
} Entry;

void print_entry(Entry entry) {
    printf("Title: %s\n", entry.title);
    printf("Content:\n%s\n", entry.content);
    printf("Timestamp: %s\n\n", ctime(&entry.timestamp));
}

void add_entry(Entry* diary, int num_entries, char* title, char* content) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary is full!\n");
        return;
    }

    strcpy(diary[num_entries].title, title);
    strcpy(diary[num_entries].content, content);
    diary[num_entries].timestamp = time(NULL);
    num_entries++;
}

void view_entries(Entry* diary, int num_entries) {
    printf("Diary Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        print_entry(diary[i]);
    }
}

int main() {
    Entry diary[MAX_ENTRIES];
    int num_entries = 0;

    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        char title[100] = {0};
        sprintf(title, "Entry %d", i + 1);

        char content[500] = {0};
        int content_len = rand() % 500;
        for (int j = 0; j < content_len; j++) {
            content[j] = 'a' + rand() % 26;
        }
        content[content_len] = '\0';

        add_entry(diary, num_entries, title, content);
    }

    view_entries(diary, num_entries);

    return 0;
}