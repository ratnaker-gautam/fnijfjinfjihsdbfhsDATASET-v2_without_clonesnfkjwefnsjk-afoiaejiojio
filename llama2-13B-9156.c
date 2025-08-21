//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_NAME_LEN 20
#define MAX_PHONE_LEN 20

struct phone_book {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
};

int main() {
    struct phone_book phone_book[10];
    int i;

    // Generate random names and phone numbers
    for (i = 0; i < 10; i++) {
        srand(time(NULL));
        strcpy(phone_book[i].name, "Random Name ");
        strcat(phone_book[i].name, (char)(rand() % 26 + 'A'));
        strcat(phone_book[i].name, (char)(rand() % 10 + '0'));
        strcpy(phone_book[i].phone, "Random Phone ");
        strcat(phone_book[i].phone, (char)(rand() % 10 + '0'));
        strcat(phone_book[i].phone, (char)(rand() % 10 + '0'));
    }

    // Print the phone book
    for (i = 0; i < 10; i++) {
        printf("%d: %s %s\n", i, phone_book[i].name, phone_book[i].phone);
    }

    // Add a new entry to the phone book
    printf("Add a new entry: ");
    fgets(phone_book[9].name, MAX_NAME_LEN, stdin);
    fgets(phone_book[9].phone, MAX_PHONE_LEN, stdin);
    printf("New entry added: %s %s\n", phone_book[9].name, phone_book[9].phone);

    // Remove an entry from the phone book
    printf("Remove an entry: ");
    scanf("%d", &i);
    if (i < 10) {
        strcpy(phone_book[i].name, "Deleted Entry");
        strcpy(phone_book[i].phone, "N/A");
        printf("Entry removed: %s %s\n", phone_book[i].name, phone_book[i].phone);
    } else {
        printf("Error: invalid entry number\n");
    }

    // Search the phone book
    printf("Search for a name: ");
    gets(phone_book[9].name);
    for (i = 0; i < 10; i++) {
        if (strcmp(phone_book[i].name, phone_book[9].name) == 0) {
            printf("Found %s %s\n", phone_book[i].name, phone_book[i].phone);
            break;
        }
    }

    return 0;
}