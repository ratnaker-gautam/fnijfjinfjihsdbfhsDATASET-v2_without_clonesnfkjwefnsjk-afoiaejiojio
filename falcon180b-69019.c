//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 200

struct entry {
    char date[11];
    char time[9];
    char content[MAX_ENTRY_LENGTH];
};

struct diary {
    int num_entries;
    struct entry entries[MAX_ENTRIES];
};

void init_diary(struct diary* d) {
    d->num_entries = 0;
}

int add_entry(struct diary* d, char* date, char* time, char* content) {
    if (d->num_entries >= MAX_ENTRIES) {
        printf("Diary is full.\n");
        return 0;
    }

    strcpy(d->entries[d->num_entries].date, date);
    strcpy(d->entries[d->num_entries].time, time);
    strcpy(d->entries[d->num_entries].content, content);

    d->num_entries++;

    return 1;
}

void print_entry(struct entry* e) {
    printf("%s %s: %s\n", e->date, e->time, e->content);
}

void print_diary(struct diary* d) {
    printf("Digital Diary\n");
    printf("--------------------\n");

    for (int i = 0; i < d->num_entries; i++) {
        print_entry(&d->entries[i]);
    }
}

int main() {
    struct diary diary;
    init_diary(&diary);

    char date[11];
    char time[9];
    char content[MAX_ENTRY_LENGTH];

    while (1) {
        printf("\n");
        printf("Date (YYYY-MM-DD): ");
        scanf("%s", date);

        printf("Time (HH:MM:SS): ");
        scanf("%s", time);

        printf("Content:\n");
        fgets(content, MAX_ENTRY_LENGTH, stdin);

        add_entry(&diary, date, time, content);

        printf("\n");
        printf("Do you want to add another entry? (y/n): ");
        char choice;
        scanf(" %c", &choice);

        if (choice == 'n') {
            break;
        }
    }

    print_diary(&diary);

    return 0;
}