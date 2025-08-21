//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <utime.h>

#define MAX_LENGTH 1000
#define MAX_ENTRIES 100

struct entry {
    char name[50];
    char date[20];
    char text[MAX_LENGTH];
};

struct diary {
    int num_entries;
    struct entry entries[MAX_ENTRIES];
};

void create_diary(struct diary *d) {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        d->entries[i].name[0] = '\0';
        d->entries[i].date[0] = '\0';
        d->entries[i].text[0] = '\0';
    }
}

void add_entry(struct diary *d, char *name, char *date, char *text) {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (d->entries[i].name[0] == '\0') {
            strcpy(d->entries[i].name, name);
            strcpy(d->entries[i].date, date);
            strcpy(d->entries[i].text, text);
            break;
        }
    }
}

void display_diary(struct diary *d) {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        printf("%s - %s - %s\n", d->entries[i].name, d->entries[i].date, d->entries[i].text);
    }
}

void secret_crush(struct diary *d, char *name) {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (d->entries[i].name[0] == '\0') {
            strcpy(d->entries[i].name, name);
            strcpy(d->entries[i].date, "SECRET CRUSH");
            strcpy(d->entries[i].text, "😍");
            break;
        }
    }
}

void wish_list(struct diary *d, char *name) {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (d->entries[i].name[0] == '\0') {
            strcpy(d->entries[i].name, name);
            strcpy(d->entries[i].date, "WISH LIST");
            strcpy(d->entries[i].text, "🌟");
            break;
        }
    }
}

int main() {
    struct diary d;
    create_diary(&d);

    char name[50];
    char date[20];
    char text[50];

    // Example entries
    add_entry(&d, "Alice", "Today", "Went to the park and saw a puppy!");
    add_entry(&d, "Bob", "Yesterday", "Had a delicious burger for lunch!");
    add_entry(&d, "Charlie", "Last Week", "Went on a fun hike with friends!");

    // Secret crush
    secret_crush(&d, "David");

    // Wish list
    wish_list(&d, "A trip to Hawaii");

    display_diary(&d);

    return 0;
}