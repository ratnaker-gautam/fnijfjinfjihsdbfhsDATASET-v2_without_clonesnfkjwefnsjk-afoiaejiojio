//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: retro
#include <stdio.h>
#include <string.h>
#include <time.h>

#define DAY_NAMES {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"}
#define MONTH_NAMES {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"}

#define MAX_ENTRIES 30
#define ENTRY_LENGTH 100

struct entry {
    char date[10];
    char description[100];
};

struct diary {
    struct entry entries[MAX_ENTRIES];
    int current_entry;
};

void init_diary(struct diary *d) {
    memset(d, 0, sizeof(struct diary));
}

void add_entry(struct diary *d, char *date, char *description) {
    int i = 0;
    for (; i < MAX_ENTRIES; i++) {
        if (strcmp(d->entries[i].date, date) == 0) break;
    }
    if (i == MAX_ENTRIES) {
        printf("Error: No more space for entries!\n");
        return;
    }
    strcpy(d->entries[i].date, date);
    strcpy(d->entries[i].description, description);
}

void print_diary(struct diary *d) {
    int i = 0;
    for (; i < MAX_ENTRIES; i++) {
        printf("%s - %s\n", d->entries[i].date, d->entries[i].description);
    }
}

int main() {
    struct diary d;
    init_diary(&d);

    char date[10];
    char description[100];

    printf("Welcome to your retro digital diary!\n");
    printf("Please enter the date (YYYY-MM-DD): ");
    fgets(date, 10, stdin);
    printf("Please enter the description: ");
    fgets(description, 100, stdin);

    add_entry(&d, date, description);

    print_diary(&d);

    return 0;
}