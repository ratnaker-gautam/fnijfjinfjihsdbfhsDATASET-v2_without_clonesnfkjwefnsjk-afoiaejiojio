//Gemma-7B DATASET v1.0 Category: Phone Book ; Style: protected
#include <stdio.h>
#include <string.h>

#define MAX_PHONE_NUMBERS 50

typedef struct PhoneNumber
{
    char name[50];
    char phone_number[20];
} PhoneNumber;

PhoneNumber phone_book[MAX_PHONE_NUMBERS];

void add_phone_number(char *name, char *phone_number)
{
    int i = 0;
    for (i = 0; i < MAX_PHONE_NUMBERS; i++)
    {
        if (phone_book[i].name[0] == '\0')
        {
            strcpy(phone_book[i].name, name);
            strcpy(phone_book[i].phone_number, phone_number);
            return;
        }
    }

    printf("Error: Phone book is full.\n");
}

void search_phone_number(char *name)
{
    int i = 0;
    for (i = 0; i < MAX_PHONE_NUMBERS; i++)
    {
        if (strcmp(phone_book[i].name, name) == 0)
        {
            printf("Name: %s\n", phone_book[i].name);
            printf("Phone Number: %s\n", phone_book[i].phone_number);
            return;
        }
    }

    printf("Error: Phone number not found.\n");
}

int main()
{
    add_phone_number("John Doe", "555-123-4567");
    add_phone_number("Jane Doe", "555-432-8901");
    add_phone_number("Bob Smith", "555-761-2348");

    search_phone_number("John Doe");

    return 0;
}