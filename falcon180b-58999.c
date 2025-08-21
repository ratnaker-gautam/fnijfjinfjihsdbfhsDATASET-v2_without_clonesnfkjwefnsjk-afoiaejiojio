//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

struct entry {
    char date[20];
    char time[10];
    char content[MAX_ENTRY_LENGTH];
};

void add_entry(struct entry* diary, int num_entries, char* content) {
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    strftime(diary[num_entries].date, 20, "%Y-%m-%d", tm);
    strftime(diary[num_entries].time, 10, "%H:%M:%S", tm);
    strncpy(diary[num_entries].content, content, MAX_ENTRY_LENGTH);
}

void print_entry(struct entry entry) {
    printf("Date: %s\n", entry.date);
    printf("Time: %s\n", entry.time);
    printf("Content:\n%s\n", entry.content);
}

void print_diary(struct entry* diary, int num_entries) {
    for(int i = 0; i < num_entries; i++) {
        print_entry(diary[i]);
        printf("\n");
    }
}

int main() {
    struct entry diary[MAX_ENTRIES];
    int num_entries = 0;

    char content[MAX_ENTRY_LENGTH];
    while(1) {
        printf("Enter your diary entry:\n");
        fgets(content, MAX_ENTRY_LENGTH, stdin);

        add_entry(diary, num_entries, content);
        num_entries++;

        if(num_entries >= MAX_ENTRIES) {
            printf("Diary is full!\n");
            break;
        }
    }

    print_diary(diary, num_entries);

    return 0;
}