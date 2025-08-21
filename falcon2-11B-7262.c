//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 20
#define MAX_NUMBER_LENGTH 20

struct PhoneBookEntry {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
};

int main() {
    struct PhoneBookEntry entries[100];
    int n, i;

    printf("Phone Book\n");
    printf("===================\n");

    for (i = 0; i < 100; i++) {
        entries[i].name[0] = '\0';
        entries[i].number[0] = '\0';
    }

    n = 0;
    while (1) {
        printf("Enter name: ");
        fgets(entries[n].name, MAX_NAME_LENGTH, stdin);

        if (strlen(entries[n].name) == 0) {
            break;
        }

        entries[n].name[strlen(entries[n].name) - 1] = '\0';

        printf("Enter number: ");
        fgets(entries[n].number, MAX_NUMBER_LENGTH, stdin);

        if (strlen(entries[n].number) == 0) {
            break;
        }

        entries[n].number[strlen(entries[n].number) - 1] = '\0';

        n++;
    }

    printf("\n");

    for (i = 0; i < n; i++) {
        printf("%s : %s\n", entries[i].name, entries[i].number);
    }

    return 0;
}