//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct TelephoneBook
{
    char name[50];
    char address[100];
    char phoneNumber[20];
} TelephoneBookEntry;

int main()
{
    // Allocate memory for a phone book with 100 entries
    TelephoneBookEntry *phoneBook = malloc(100 * sizeof(TelephoneBookEntry));
    if (phoneBook == NULL)
    {
        printf("Unable to allocate memory for phone book\n");
        return 1;
    }

    // Populate the phone book with some sample data
    for (int i = 0; i < 100; i++)
    {
        sprintf(phoneBook[i].name, "Person %d", i + 1);
        sprintf(phoneBook[i].address, "Address %d", i + 1);
        sprintf(phoneBook[i].phoneNumber, "0123456789");
    }

    // Get the user's input for the name they want to search for
    char name[50];
    printf("Enter the name you want to search for: ");
    scanf("%s", name);

    // Search for the name in the phone book
    int found = 0;
    for (int i = 0; i < 100; i++)
    {
        if (strcmp(phoneBook[i].name, name) == 0)
        {
            // Print the entry for the name
            printf("Name: %s\n", phoneBook[i].name);
            printf("Address: %s\n", phoneBook[i].address);
            printf("Phone Number: %s\n", phoneBook[i].phoneNumber);
            found = 1;
            break;
        }
    }

    // If the name was not found, print an error message
    if (!found)
    {
        printf("Name not found in phone book\n");
    }

    // Free the memory allocated for the phone book
    free(phoneBook);

    return 0;
}