//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: ephemeral
// fleeting phone book

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 1000

typedef struct {
    char name[20];
    char number[20];
} contact;

contact phonebook[N];
int size = 0;

void add_contact(char *name, char *number) {
    if (size == N) {
        printf("Phone book is full!\n");
        return;
    }
    strcpy(phonebook[size].name, name);
    strcpy(phonebook[size].number, number);
    size++;
}

void remove_contact(char *name) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            phonebook[i] = phonebook[size - 1];
            size--;
            return;
        }
    }
    printf("Contact not found!\n");
}

void print_phonebook() {
    int i;
    for (i = 0; i < size; i++) {
        printf("%s: %s\n", phonebook[i].name, phonebook[i].number);
    }
}

int main() {
    char name[20];
    char number[20];
    char command[20];
    
    // These contacts will vanish when the program terminates
    add_contact("Alice", "555-1212");
    add_contact("Bob", "555-1213");
    add_contact("Carol", "555-1214");

    while (1) {
        printf("> ");
        scanf("%s %s %s", command, name, number);

        if (strcmp(command, "add") == 0) {
            add_contact(name, number);
        } else if (strcmp(command, "remove") == 0) {
            remove_contact(name);
        } else if (strcmp(command, "print") == 0) {
            print_phonebook();
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Invalid command!\n");
        }
    }

    // Goodbye, contacts!
    
    return 0;
}