//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 1000

struct entry {
    char date[20];
    char time[10];
    char content[500];
};

void add_entry(struct entry* entries, int num_entries, char* content) {
    time_t now = time(0);
    struct tm* tm = localtime(&now);
    strftime(entries[num_entries].date, 20, "%Y-%m-%d", tm);
    strftime(entries[num_entries].time, 10, "%H:%M:%S", tm);
    strcpy(entries[num_entries].content, content);
    num_entries++;
}

void print_entries(struct entry* entries, int num_entries) {
    for (int i = 0; i < num_entries; i++) {
        printf("%s %s - %s\n", entries[i].date, entries[i].time, entries[i].content);
    }
}

int main() {
    struct entry entries[MAX_ENTRIES];
    int num_entries = 0;

    printf("Welcome to the Digital Diary!\n");
    printf("---------------------------------\n");

    while (1) {
        printf("Enter your thoughts:\n");
        char content[500];
        fgets(content, 500, stdin);
        add_entry(entries, num_entries, content);
        printf("---------------------------------\n");
        printf("Your entry has been saved.\n");
        printf("---------------------------------\n");

        if (num_entries >= MAX_ENTRIES - 1) {
            printf("The diary is full. Exiting...\n");
            break;
        }
    }

    printf("---------------------------------\n");
    printf("Your diary entries:\n");
    print_entries(entries, num_entries);

    return 0;
}