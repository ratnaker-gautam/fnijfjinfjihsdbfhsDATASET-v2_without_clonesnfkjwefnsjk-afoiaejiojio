//Gemma-7B DATASET v1.0 Category: Phone Book ; Style: lively
#include <stdio.h>
#include <string.h>

int main()
{
    char name[20];
    char phone[20];
    int i = 0;
    int num_entries = 0;

    // Create a phone book
    FILE *phone_book = fopen("phone_book.txt", "w");

    // Get the user input
    printf("Enter the name of the person: ");
    scanf("%s", name);

    // Get the user input for phone number
    printf("Enter the phone number: ");
    scanf("%s", phone);

    // Add the entry to the phone book
    fprintf(phone_book, "%s, %s\n", name, phone);

    // Close the phone book
    fclose(phone_book);

    // Print a confirmation message
    printf("Entry added successfully!\n");

    // Get the number of entries in the phone book
    num_entries = count_entries(phone_book);

    // Print the list of entries
    print_entries(phone_book);

    return 0;
}

int count_entries(FILE *phone_book)
{
    int num_entries = 0;
    char line[20];

    // Read the phone book file line by line
    while (fgets(line, 20, phone_book) != NULL)
    {
        // Increment the number of entries if the line is not empty
        if (line[0] != '\n')
        {
            num_entries++;
        }
    }

    return num_entries;
}

void print_entries(FILE *phone_book)
{
    char line[20];

    // Read the phone book file line by line
    while (fgets(line, 20, phone_book) != NULL)
    {
        // Print the line if it is not empty
        if (line[0] != '\n')
        {
            printf("%s, %s\n", line);
        }
    }
}