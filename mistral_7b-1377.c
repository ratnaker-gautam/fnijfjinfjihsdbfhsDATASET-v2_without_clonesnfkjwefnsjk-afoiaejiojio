//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_NAME_LEN 50
#define MAX_ITEM_LEN 20

// Function to sanitize user input for names
void sanitize_name(char* name) {
    int i;
    for (i = 0; i < strlen(name); i++) {
        name[i] = tolower(name[i]);
        if (isalnum(name[i])) {
            continue;
        } else if (name[i] == ' ' || name[i] == '\'' || name[i] == '\'' || name[i] == '.' || name[i] == ',' || name[i] == '-') {
            continue;
        } else {
            name[i] = '_';
        }
    }
    name[strlen(name)] = '\0';
}

// Function to sanitize user input for items
void sanitize_item(char* item) {
    int i;
    for (i = 0; i < strlen(item); i++) {
        item[i] = tolower(item[i]);
        if (isalnum(item[i])) {
            continue;
        } else if (item[i] == ' ' || item[i] == '\'' || item[i] == '\'' || item[i] == '-') {
            continue;
        } else {
            item[i] = '_';
        }
    }
    item[strlen(item)] = '\0';
}

int main() {
    char name[MAX_NAME_LEN];
    char item[MAX_ITEM_LEN];
    bool valid_input = false;

    printf("\nWelcome to The Enchanted Forest Adventure Game!\n");
    printf("Please enter your name: ");
    fgets(name, MAX_NAME_LEN, stdin);
    name[strcspn(name, "\n")] = '\0';
    sanitize_name(name);

    do {
        printf("\nNow, please enter the name of your magical item: ");
        fgets(item, MAX_ITEM_LEN, stdin);
        item[strcspn(item, "\n")] = '\0';
        sanitize_item(item);

        if (strlen(item) > 0) {
            valid_input = true;
            printf("\nHello, %s, your magical item is %s.\n", name, item);
        } else {
            printf("\nInvalid input. Please enter a valid name and magical item.\n");
        }
    } while (!valid_input);

    return 0;
}