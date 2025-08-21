//Gemma-7B DATASET v1.0 Category: Phone Book ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char **phoneBook = NULL;
    int size = 0;

    // Allocate memory for the phone book
    phoneBook = malloc(sizeof(char *) * size);

    // Insert data into the phone book
    insertData(phoneBook, &size);

    // Print the phone book
    printPhoneBook(phoneBook, size);

    // Free the phone book memory
    free(phoneBook);

    return 0;
}

void insertData(char **phoneBook, int *size)
{
    // Allocate memory for a new entry
    *phoneBook = realloc(*phoneBook, sizeof(char *) * (*size + 1));

    // Insert the new entry into the phone book
    phoneBook[*size] = malloc(sizeof(char) * 20);

    // Get the name and phone number of the new entry
    printf("Enter name: ");
    scanf("%s", phoneBook[*size]);

    printf("Enter phone number: ");
    scanf("%s", phoneBook[*size] + 20);

    // Increment the size of the phone book
    *size++;
}

void printPhoneBook(char **phoneBook, int size)
{
    // Print the phone book
    for (int i = 0; i < size; i++)
    {
        printf("%s - %s\n", phoneBook[i], phoneBook[i] + 20);
    }
}