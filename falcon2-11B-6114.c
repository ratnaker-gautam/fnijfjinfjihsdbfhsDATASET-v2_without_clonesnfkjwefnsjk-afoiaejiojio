//Falcon2-11B DATASET v1.0 Category: Digital Diary ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DAYS 100
#define MAX_ENTRIES 500

typedef struct {
    char day[10];
    char entry[500];
} diary_entry;

typedef struct {
    int days[MAX_DAYS];
    diary_entry entries[MAX_ENTRIES];
} diary;

diary* create_diary() {
    diary* d = (diary*)malloc(sizeof(diary));
    if (!d) {
        fprintf(stderr, "Failed to allocate memory for diary\n");
        exit(1);
    }
    memset(d, 0, sizeof(diary));
    return d;
}

void add_entry(diary* d, char* day, char* entry) {
    if (d->days[day[0] - '0'] >= MAX_ENTRIES) {
        fprintf(stderr, "Day %s is already full\n", day);
        return;
    }
    d->entries[d->days[day[0] - '0']].day[0] = day[0];
    d->entries[d->days[day[0] - '0']].entry[0] = entry[0];
    d->days[day[0] - '0']++;
}

void list_entries(diary* d, char* day) {
    if (d->days[day[0] - '0'] >= MAX_ENTRIES) {
        fprintf(stderr, "Day %s is empty\n", day);
        return;
    }
    printf("%s:\n", d->entries[d->days[day[0] - '0']].day);
    printf("%s\n", d->entries[d->days[day[0] - '0']].entry);
}

int main(int argc, char** argv) {
    diary* d = create_diary();
    char* day = "01";
    char* entry = "Hello, world!\n";
    add_entry(d, day, entry);
    list_entries(d, day);
    free(d);
    return 0;
}