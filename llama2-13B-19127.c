//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 256
#define MAX_PHONE_NUMBER_LENGTH 10

struct phone_book {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
};

int main() {
    int i, j;
    struct phone_book phone_book[10];

    // Initialize phone book with empty entries
    for (i = 0; i < 10; i++) {
        strcpy(phone_book[i].name, "");
        strcpy(phone_book[i].phone_number, "");
    }

    // Read names and phone numbers from the user
    for (i = 0; i < 10; i++) {
        printf("Enter name: ");
        fgets(phone_book[i].name, MAX_NAME_LENGTH, stdin);
        printf("Enter phone number: ");
        fgets(phone_book[i].phone_number, MAX_PHONE_NUMBER_LENGTH, stdin);
    }

    // Print the phone book
    for (i = 0; i < 10; i++) {
        printf("%s\n", phone_book[i].name);
        printf("%s\n", phone_book[i].phone_number);
    }

    // Add a romantic touch
    for (i = 0; i < 10; i++) {
        for (j = i + 1; j < 10; j++) {
            if (strcmp(phone_book[i].name, phone_book[j].name) == 0) {
                // If the name is already in the phone book, add a heart
                strcat(phone_book[i].name, " <3");
                break;
            }
        }
    }

    // Print the phone book again
    for (i = 0; i < 10; i++) {
        printf("%s\n", phone_book[i].name);
        printf("%s\n", phone_book[i].phone_number);
    }

    return 0;
}