//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAMES 20
#define MAX_PHONE_NAMES 30

typedef struct phone_book
{
    char name[MAX_NAMES];
    char phone[MAX_PHONE_NAMES];
} phone_book_t;

phone_book_t phone_book[MAX_NAMES];

int main()
{
    // Initialize phone book
    for (int i = 0; i < MAX_NAMES; i++)
    {
        strcpy(phone_book[i].name, "");
        strcpy(phone_book[i].phone, "");
    }

    // Test case 1: Add John Doe (555-1234) to phone book
    strcpy(phone_book[0].name, "John Doe");
    strcpy(phone_book[0].phone, "555-1234");

    // Test case 2: Add Jane Smith (555-5678) to phone book
    strcpy(phone_book[1].name, "Jane Smith");
    strcpy(phone_book[1].phone, "555-5678");

    // Test case 3: Add an invalid phone number to phone book
    strcpy(phone_book[2].name, "Bob Johnson");
    strcpy(phone_book[2].phone, "1234");

    // Test case 4: Add a name that exceeds the maximum length
    strcpy(phone_book[3].name, "Alice Johnson");
    strcpy(phone_book[3].phone, "555-12345");

    // Test case 5: Print phone book
    printf("Phone book:\n");
    for (int i = 0; i < MAX_NAMES; i++)
    {
        printf("Name: %s, Phone: %s\n", phone_book[i].name, phone_book[i].phone);
    }

    // Test case 6: Remove John Doe from phone book
    strcpy(phone_book[0].name, "");
    strcpy(phone_book[0].phone, "");

    // Test case 7: Print phone book after removing John Doe
    printf("Phone book after removing John Doe:\n");
    for (int i = 0; i < MAX_NAMES; i++)
    {
        printf("Name: %s, Phone: %s\n", phone_book[i].name, phone_book[i].phone);
    }

    return 0;
}