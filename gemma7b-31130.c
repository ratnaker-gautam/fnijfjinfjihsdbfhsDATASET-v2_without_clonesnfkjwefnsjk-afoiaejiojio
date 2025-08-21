//Gemma-7B DATASET v1.0 Category: Phone Book ; Style: rigorous
#include <stdio.h>
#include <string.h>

#define MAX_PHONE_NUMBERS 10

typedef struct PhoneNumber
{
    char name[20];
    char number[20];
} PhoneNumber;

PhoneNumber phoneNumbers[MAX_PHONE_NUMBERS];

void insertPhoneNumber(char *name, char *number)
{
    int i = 0;

    for (; i < MAX_PHONE_NUMBERS && phoneNumbers[i].name[0] != '\0'; i++) {}

    if (i == MAX_PHONE_NUMBERS)
    {
        printf("Error: Phone number list is full.\n");
        return;
    }

    strcpy(phoneNumbers[i].name, name);
    strcpy(phoneNumbers[i].number, number);
}

void searchPhoneNumber(char *name)
{
    int i = 0;

    for (; i < MAX_PHONE_NUMBERS && phoneNumbers[i].name[0] != '\0'; i++)
    {
        if (strcmp(phoneNumbers[i].name, name) == 0)
        {
            printf("Name: %s\n", phoneNumbers[i].name);
            printf("Number: %s\n", phoneNumbers[i].number);
            return;
        }
    }

    printf("Error: Phone number not found.\n");
}

int main()
{
    insertPhoneNumber("John Doe", "123-456-7890");
    insertPhoneNumber("Jane Doe", "456-789-0123");
    insertPhoneNumber("Bill Smith", "789-012-3456");

    searchPhoneNumber("John Doe");
    searchPhoneNumber("Jane Doe");
    searchPhoneNumber("Bob Smith");

    return 0;
}