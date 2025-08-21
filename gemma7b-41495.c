//Gemma-7B DATASET v1.0 Category: Phone Book ; Style: protected
#include <stdio.h>
#include <string.h>

#define MAX_PHONE_NUMBER_LENGTH 10

typedef struct PhoneNumber
{
    char name[50];
    char number[MAX_PHONE_NUMBER_LENGTH];
} PhoneNumber;

PhoneNumber phoneBook[100];

void addPhoneNumber(char *name, char *number)
{
    int i = 0;
    for (i = 0; i < 100; i++)
    {
        if (phoneBook[i].name[0] == '\0')
        {
            strcpy(phoneBook[i].name, name);
            strcpy(phoneBook[i].number, number);
            return;
        }
    }

    printf("Error: Phone book is full.\n");
}

void findPhoneNumber(char *name)
{
    int i = 0;
    for (i = 0; i < 100; i++)
    {
        if (strcmp(phoneBook[i].name, name) == 0)
        {
            printf("Name: %s\n", phoneBook[i].name);
            printf("Number: %s\n", phoneBook[i].number);
            return;
        }
    }

    printf("Error: Phone number not found.\n");
}

int main()
{
    addPhoneNumber("John Doe", "555-123-4567");
    addPhoneNumber("Jane Doe", "555-234-5678");
    findPhoneNumber("John Doe");

    return 0;
}