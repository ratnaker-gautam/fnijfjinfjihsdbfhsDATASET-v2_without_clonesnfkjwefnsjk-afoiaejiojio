//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 1000
#define PASSWORD "secret"

typedef struct {
    char name[50];
    char date[50];
    char entry[200];
} diary_entry_t;

typedef struct {
    diary_entry_t entries[DIARY_SIZE];
    int curr_entry;
} diary_t;

diary_t *create_diary(void) {
    diary_t *d = malloc(sizeof(diary_t));
    d->curr_entry = 0;
    return d;
}

void add_entry(diary_t *d, const char *name, const char *date, const char *entry) {
    diary_entry_t *e = &d->entries[d->curr_entry];
    strcpy(e->name, name);
    strcpy(e->date, date);
    strcpy(e->entry, entry);
    d->curr_entry++;
}

void view_entry(diary_t *d, int entry_num) {
    if (entry_num < d->curr_entry) {
        printf("Entry %d: %s - %s - %s\n", entry_num + 1, d->entries[entry_num].name, d->entries[entry_num].date, d->entries[entry_num].entry);
    } else {
        printf("Invalid entry number\n");
    }
}

void password_protect(diary_t *d) {
    int guess = 0;
    char password[50];
    printf("Enter password: ");
    fgets(password, 50, stdin);
    if (strcmp(password, PASSWORD) == 0) {
        // Password correct, allow access
        d->curr_entry = 0;
    } else {
        // Password incorrect, keep guessing
        guess++;
        printf("Incorrect password, try again (%d/%d)\n", guess, 3);
        if (guess == 3) {
            // Password incorrect too many times, exit
            printf("Too many incorrect passwords, exiting...\n");
            exit(1);
        }
    }
}

int main(void) {
    diary_t *d = create_diary();
    password_protect(d);
    while (1) {
        int choice;
        printf("Choose an option (1/2/3): ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                // Add entry
                char name[50];
                char date[50];
                char entry[200];
                printf("Enter name: ");
                fgets(name, 50, stdin);
                printf("Enter date: ");
                fgets(date, 50, stdin);
                printf("Enter entry: ");
                fgets(entry, 200, stdin);
                add_entry(d, name, date, entry);
                break;
            case 2:
                // View entry
                int entry_num;
                printf("Enter entry number (1-%d): ", d->curr_entry);
                scanf("%d", &entry_num);
                view_entry(d, entry_num);
                break;
            case 3:
                // Exit
                printf("Exiting...\n");
                exit(0);
                break;
        }
    }
    return 0;
}