//Gemma-7B DATASET v1.0 Category: Phone Book ; Style: modular
#include <stdio.h>
#include <string.h>

#define MAX_ENTRIES 10

typedef struct Entry
{
    char name[20];
    int number;
} Entry;

Entry entries[MAX_ENTRIES];

void insertEntry(char name, int number)
{
    for (int i = 0; i < MAX_ENTRIES; i++)
    {
        if (entries[i].name[0] == '\0')
        {
            strcpy(entries[i].name, name);
            entries[i].number = number;
            return;
        }
    }

    printf("Error: Phone book is full.\n");
}

void searchEntry(char name)
{
    for (int i = 0; i < MAX_ENTRIES; i++)
    {
        if (strcmp(entries[i].name, name) == 0)
        {
            printf("Name: %s, Number: %d\n", entries[i].name, entries[i].number);
            return;
        }
    }

    printf("Error: Entry not found.\n");
}

int main()
{
    insertEntry("John Doe", 1234);
    insertEntry("Jane Doe", 5678);
    insertEntry("Peter Pan", 9841);

    searchEntry("John Doe");
    searchEntry("Jane Doe");

    return 0;
}