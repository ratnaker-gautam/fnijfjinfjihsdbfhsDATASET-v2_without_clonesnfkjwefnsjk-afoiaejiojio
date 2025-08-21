//Gemma-7B DATASET v1.0 Category: Phone Book ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int i, n, choice, found = 0;
    char name[20];
    struct phone_book
    {
        char name[20];
        int number;
    } phone_book_array[100];

    // Create and initialize the phone book array
    for (i = 0; i < 100; i++)
    {
        phone_book_array[i].name[0] = '\0';
        phone_book_array[i].number = 0;
    }

    // Get the number of entries
    printf("Enter the number of entries: ");
    scanf("%d", &n);

    // Add entries to the phone book
    for (i = 0; i < n; i++)
    {
        printf("Enter the name: ");
        scanf("%s", phone_book_array[i].name);

        printf("Enter the phone number: ");
        scanf("%d", &phone_book_array[i].number);
    }

    // Search for a name in the phone book
    printf("Enter the name of the person you want to find: ");
    scanf("%s", name);

    // Iterate over the phone book to find the name
    for (i = 0; i < n; i++)
    {
        if (strcmp(name, phone_book_array[i].name) == 0)
        {
            found = 1;
            printf("The phone number is: %d\n", phone_book_array[i].number);
        }
    }

    // If the name was not found, print an error message
    if (found == 0)
    {
        printf("The name was not found.\n");
    }

    return 0;
}