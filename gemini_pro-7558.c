//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 30
#define NUM_LEN 15

typedef struct {
    char name[NAME_LEN];
    char num[NUM_LEN];
} entry;

void add_entry(entry *phonebook, int *size) {
    printf("Enter name: ");
    scanf("%s", phonebook[*size].name);
    printf("Enter number: ");
    scanf("%s", phonebook[*size].num);
    (*size)++;
}

void print_entry(entry *phonebook, int index) {
    printf("%s %s\n", phonebook[index].name, phonebook[index].num);
}

void print_phonebook(entry *phonebook, int size) {
    for (int i = 0; i < size; i++) {
        print_entry(phonebook, i);
    }
}

void search_phonebook(entry *phonebook, int size) {
    char name[NAME_LEN];
    printf("Enter name: ");
    scanf("%s", name);
    for (int i = 0; i < size; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            print_entry(phonebook, i);
            return;
        }
    }
    printf("Name not found.\n");
}

void delete_entry(entry *phonebook, int *size, int index) {
    for (int i = index; i < *size - 1; i++) {
        phonebook[i] = phonebook[i + 1];
    }
    (*size)--;
}

int main() {
    entry phonebook[100];
    int size = 0;
    int choice;

    while (1) {
        printf("1. Add entry\n2. Print phonebook\n3. Search phonebook\n4. Delete entry\n5. Quit\n\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_entry(phonebook, &size);
                break;
            case 2:
                print_phonebook(phonebook, size);
                break;
            case 3:
                search_phonebook(phonebook, size);
                break;
            case 4:
                int index;
                printf("Enter index of entry to delete: ");
                scanf("%d", &index);
                delete_entry(phonebook, &size, index);
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}