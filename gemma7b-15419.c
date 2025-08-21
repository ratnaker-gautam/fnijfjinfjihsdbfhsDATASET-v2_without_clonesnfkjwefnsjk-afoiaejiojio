//Gemma-7B DATASET v1.0 Category: Digital Diary ; Style: happy
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int num_entries = 0;
    char **entries = NULL;

    // Allocate memory for the entries
    entries = malloc(sizeof(char *) * 10);
    for (int i = 0; i < 10; i++)
    {
        entries[i] = malloc(1024);
    }

    // Loop until the user enters a command
    char command;
    printf("Enter a command (add, view, exit): ");
    scanf(" %c", &command);

    // Add an entry
    if (command == 'a')
    {
        entries[num_entries] = malloc(1024);
        printf("Enter the title of your entry: ");
        scanf(" %s", entries[num_entries]);
        printf("Enter the content of your entry: ");
        scanf(" %s", entries[num_entries] + 1);
        num_entries++;
    }

    // View an entry
    else if (command == 'v')
    {
        int entry_num;
        printf("Enter the number of the entry you want to view: ");
        scanf(" %d", &entry_num);
        printf("Title: %s\n", entries[entry_num]);
        printf("Content: %s\n", entries[entry_num] + 1);
    }

    // Exit the program
    else if (command == 'e')
    {
        free(entries);
        exit(0);
    }

    // Invalid command
    else
    {
        printf("Invalid command.\n");
    }

    // Free the memory allocated for the entries
    free(entries);

    return 0;
}