//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define TABLE_SIZE 11

typedef struct Entry {
    char title[50];
    char content[200];
    int hash;
} Entry;

Entry table[TABLE_SIZE];
int num_entries = 0;

int hash_func(const char *str) {
    int hash = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        hash += tolower(str[i]);
    }
    return hash % TABLE_SIZE;
}

void add_entry(const char *title, const char *content) {
    int hash = hash_func(title);

    while (table[hash].hash != -1) {
        hash = (hash + 1) % TABLE_SIZE;
    }

    strcpy(table[hash].title, title);
    strcpy(table[hash].content, content);
    table[hash].hash = hash;
    num_entries++;
}

void view_entry(const char *title) {
    int hash = hash_func(title);

    if (table[hash].hash == -1) {
        printf("Entry not found.\n");
        return;
    }

    printf("Title: %s\n", table[hash].title);
    printf("Content: %s\n", table[hash].content);
}

void delete_entry(const char *title) {
    int hash = hash_func(title);

    if (table[hash].hash == -1) {
        printf("Entry not found.\n");
        return;
    }

    table[hash].hash = -1;
    num_entries--;
}

int main() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i].hash = -1;
    }

    while (true) {
        printf("\nDigital Diary\n");
        printf("1. Add entry\n");
        printf("2. View entry\n");
        printf("3. Delete entry\n");
        printf("4. Quit\n");
        printf("Enter your choice: ");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                char title[50], content[200];
                printf("Enter title: ");
                scanf("%s", title);
                printf("Enter content: ");
                scanf("%s", content);
                add_entry(title, content);
                break;
            }
            case 2: {
                char title[50];
                printf("Enter title: ");
                scanf("%s", title);
                view_entry(title);
                break;
            }
            case 3: {
                char title[50];
                printf("Enter title: ");
                scanf("%s", title);
                delete_entry(title);
                break;
            }
            case 4: {
                return 0;
            }
            default: {
                printf("Invalid choice.\n");
            }
        }
    }

    return 0;
}