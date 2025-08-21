//Gemma-7B DATASET v1.0 Category: Phone Book ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

#define MAX_NAMES 10

typedef struct PhoneBookEntry
{
    char name[20];
    int phone_number;
} PhoneBookEntry;

PhoneBookEntry phoneBook[MAX_NAMES];

void addEntry(char *name, int phone_number)
{
    for (int i = 0; i < MAX_NAMES; i++)
    {
        if (phoneBook[i].name[0] == '\0')
        {
            strcpy(phoneBook[i].name, name);
            phoneBook[i].phone_number = phone_number;
            return;
        }
    }

    printf("Error: Phone book is full.\n");
}

void searchEntry(char *name)
{
    for (int i = 0; i < MAX_NAMES; i++)
    {
        if (strcmp(phoneBook[i].name, name) == 0)
        {
            printf("Name: %s\n", phoneBook[i].name);
            printf("Phone number: %d\n", phoneBook[i].phone_number);
            return;
        }
    }

    printf("Error: Name not found.\n");
}

int main()
{
    addEntry("John Doe", 12345);
    addEntry("Jane Doe", 65432);
    addEntry("Peter Pan", 98412);

    searchEntry("John Doe");
    searchEntry("Jane Doe");

    return 0;
}