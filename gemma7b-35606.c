//Gemma-7B DATASET v1.0 Category: Phone Book ; Style: creative
#include <stdio.h>
#include <string.h>

#define MAX_PHONE_NUMBERS 10

typedef struct PhoneNumber
{
    char name[50];
    char number[20];
} PhoneNumber;

PhoneNumber phoneNumbers[MAX_PHONE_NUMBERS];

void insertPhoneNumber(char *name, char *number)
{
    int i = 0;
    for (; i < MAX_PHONE_NUMBERS && phoneNumbers[i].name[0] != '\0'; i++) {}

    phoneNumbers[i].name[0] = '\0';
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
            break;
        }
    }

    if (phoneNumbers[i].name[0] == '\0')
    {
        printf("No phone number found for that name.\n");
    }
}

int main()
{
    insertPhoneNumber("John Doe", "555-123-4567");
    insertPhoneNumber("Jane Doe", "555-234-5678");
    insertPhoneNumber("Bill Smith", "555-345-6789");

    searchPhoneNumber("John Doe");
    searchPhoneNumber("Jane Doe");
    searchPhoneNumber("Bill Smith");
    searchPhoneNumber("Bob White");

    return 0;
}