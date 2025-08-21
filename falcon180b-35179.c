//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Structure for a single mailing list entry
typedef struct {
    char name[50];
    char email[100];
} mailing_list_entry;

// Function to add an entry to the mailing list
void add_entry(mailing_list_entry *list, int size, char *name, char *email) {
    if (size >= MAX_SIZE) {
        printf("Mailing list is full.\n");
        return;
    }

    strcpy(list[size].name, name);
    strcpy(list[size].email, email);

    size++;
}

// Function to remove an entry from the mailing list
void remove_entry(mailing_list_entry *list, int size, char *email) {
    int i;

    for (i = 0; i < size; i++) {
        if (strcmp(list[i].email, email) == 0) {
            memmove(&list[i], &list[i+1], (size - i - 1) * sizeof(mailing_list_entry));
            size--;
            break;
        }
    }
}

// Function to search for an entry in the mailing list
int search_entry(mailing_list_entry *list, int size, char *email) {
    int i;

    for (i = 0; i < size; i++) {
        if (strcmp(list[i].email, email) == 0) {
            return i;
        }
    }

    return -1;
}

// Function to print the entire mailing list
void print_list(mailing_list_entry *list, int size) {
    int i;

    for (i = 0; i < size; i++) {
        printf("%s (%s)\n", list[i].name, list[i].email);
    }
}

int main() {
    mailing_list_entry list[MAX_SIZE];
    int size = 0;

    add_entry(list, size, "John Doe", "johndoe@example.com");
    add_entry(list, size, "Jane Smith", "janesmith@example.com");

    print_list(list, size);

    remove_entry(list, size, "johndoe@example.com");

    print_list(list, size);

    int index = search_entry(list, size, "janesmith@example.com");

    if (index!= -1) {
        printf("Found entry at index %d\n", index);
    } else {
        printf("Entry not found.\n");
    }

    return 0;
}