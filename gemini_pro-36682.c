//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 30            // Maximum length of a name
#define MAX_PHONE_NUMBERS 10       // Maximum number of phone numbers per person
#define MAX_PHONE_LEN 15            // Maximum length of a phone number

struct Person
{
    char name[MAX_NAME_LEN + 1];     // Name of the person
    char phoneNumbers[MAX_PHONE_NUMBERS][MAX_PHONE_LEN + 1]; // Array of phone numbers
    int numOfPhoneNumbers;           // Number of phone numbers
};

void addPerson(struct Person persons[], int *pNumPersons, const char *name, const char *phoneNumber);
void removePerson(struct Person persons[], int *pNumPersons, const char *name);
void printPhoneBook(const struct Person persons[], int numPersons);

int main()
{
    struct Person persons[100];   // Array of persons
    int numPersons = 0;          // Number of persons

    // Add some persons to the phone book
    addPerson(persons, &numPersons, "John Doe", "123-456-7890");
    addPerson(persons, &numPersons, "Jane Smith", "987-654-3210");
    addPerson(persons, &numPersons, "Michael Jones", "111-222-3333");
    addPerson(persons, &numPersons, "Sarah Miller", "444-555-6666");
    addPerson(persons, &numPersons, "Robert Brown", "555-666-7777");

    // Print the phone book
    printPhoneBook(persons, numPersons);

    // Remove a person from the phone book
    removePerson(persons, &numPersons, "Jane Smith");

    // Print the phone book again
    printf("\nPhone book after removing Jane Smith:\n");
    printPhoneBook(persons, numPersons);

    return 0;
}

void addPerson(struct Person persons[], int *pNumPersons, const char *name, const char *phoneNumber)
{
    int i;

    // Check if the person already exists
    for (i = 0; i < *pNumPersons; i++)
    {
        if (strcmp(persons[i].name, name) == 0)
        {
            // Person already exists, just add the phone number
            strcpy(persons[i].phoneNumbers[persons[i].numOfPhoneNumbers++], phoneNumber);
            return;
        }
    }

    // Person does not exist, create a new entry
    strcpy(persons[*pNumPersons].name, name);
    strcpy(persons[*pNumPersons].phoneNumbers[0], phoneNumber);
    persons[*pNumPersons].numOfPhoneNumbers = 1;
    (*pNumPersons)++;
}

void removePerson(struct Person persons[], int *pNumPersons, const char *name)
{
    int i, j;

    // Find the person to remove
    for (i = 0; i < *pNumPersons; i++)
    {
        if (strcmp(persons[i].name, name) == 0)
        {
            // Person found, remove it
            for (j = i + 1; j < *pNumPersons; j++)
            {
                persons[j - 1] = persons[j];
            }
            (*pNumPersons)--;
            return;
        }
    }
}

void printPhoneBook(const struct Person persons[], int numPersons)
{
    int i, j;

    for (i = 0; i < numPersons; i++)
    {
        printf("%s:\n", persons[i].name);
        for (j = 0; j < persons[i].numOfPhoneNumbers; j++)
        {
            printf("  %s\n", persons[i].phoneNumbers[j]);
        }
    }
}