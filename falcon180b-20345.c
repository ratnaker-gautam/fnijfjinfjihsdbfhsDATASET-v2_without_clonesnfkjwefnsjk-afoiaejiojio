//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 100
#define MAX_NUMBER_LENGTH 20
#define MAX_ENTRIES 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
} entry;

int main() {
    entry phonebook[MAX_ENTRIES];
    int num_entries = 0;
    char input[1000];
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
    char search_name[MAX_NAME_LENGTH];

    printf("Welcome to the surreal phonebook!\n");

    while (1) {
        printf("\n");
        printf("1. Add an entry\n");
        printf("2. Search for an entry\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "1") == 0) {
            printf("\n");
            printf("Enter name: ");
            fgets(name, sizeof(name), stdin);
            printf("Enter number: ");
            fgets(number, sizeof(number), stdin);

            strcpy(phonebook[num_entries].name, name);
            strcpy(phonebook[num_entries].number, number);

            num_entries++;

            if (num_entries >= MAX_ENTRIES) {
                printf("\n");
                printf("Phonebook is full!\n");
            }

        } else if (strcmp(input, "2") == 0) {
            printf("\n");
            printf("Enter name to search: ");
            fgets(search_name, sizeof(search_name), stdin);

            for (int i = 0; i < num_entries; i++) {
                if (strcmp(phonebook[i].name, search_name) == 0) {
                    printf("\n");
                    printf("Name: %s\n", phonebook[i].name);
                    printf("Number: %s\n", phonebook[i].number);
                }
            }

        } else if (strcmp(input, "3") == 0) {
            printf("\n");
            printf("Exiting program...\n");
            break;

        } else {
            printf("\n");
            printf("Invalid choice!\n");
        }
    }

    return 0;
}