//Gemma-7B DATASET v1.0 Category: Phone Book ; Style: complete
#include <stdio.h>
#include <string.h>

#define MAX_PHONE_NUMBERS 10

struct PhoneBookEntry
{
    char name[50];
    char phone_number[20];
};

struct PhoneBookEntry phoneBook[MAX_PHONE_NUMBERS];

void addEntry(char *name, char *phone_number)
{
    int i = 0;
    for (; phoneBook[i].name[0] != '\0'; i++) {}

    strcpy(phoneBook[i].name, name);
    strcpy(phoneBook[i].phone_number, phone_number);
}

void searchEntry(char *name)
{
    int i = 0;
    for (; phoneBook[i].name[0] != '\0'; i++)
    {
        if (strcmp(phoneBook[i].name, name) == 0)
        {
            printf("Name: %s\n", phoneBook[i].name);
            printf("Phone Number: %s\n", phoneBook[i].phone_number);
            return;
        }
    }

    printf("No entry found for name: %s\n", name);
}

int main()
{
    addEntry("John Doe", "555-123-4567");
    addEntry("Jane Doe", "555-456-7890");
    addEntry("Bill Smith", "555-987-2654");

    searchEntry("John Doe");
    searchEntry("Jane Doe");
    searchEntry("Bill Smith");
    searchEntry("Bob Smith");

    return 0;
}