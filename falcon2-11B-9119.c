//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 80
#define MAX_WORDS 10

int main()
{
    char input[MAX_LENGTH];
    char words[MAX_WORDS][MAX_LENGTH];
    int index = 0;
    int choice;
    int i;

    printf("Welcome to the Text-Based Adventure Game!\n");
    printf("Please choose an adventure:\n");
    printf("1. The Wizard's Tower\n");
    printf("2. The Haunted Forest\n");
    printf("3. The Cave of Wonders\n");
    printf("4. The City of Thieves\n");
    printf("5. Exit\n");

    while (1)
    {
        printf("Enter your choice: ");
        fgets(input, MAX_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';
        if (strcmp(input, "1") == 0)
        {
            printf("You have chosen The Wizard's Tower adventure.\n");
            // Code for The Wizard's Tower adventure
        }
        else if (strcmp(input, "2") == 0)
        {
            printf("You have chosen The Haunted Forest adventure.\n");
            // Code for The Haunted Forest adventure
        }
        else if (strcmp(input, "3") == 0)
        {
            printf("You have chosen The Cave of Wonders adventure.\n");
            // Code for The Cave of Wonders adventure
        }
        else if (strcmp(input, "4") == 0)
        {
            printf("You have chosen The City of Thieves adventure.\n");
            // Code for The City of Thieves adventure
        }
        else if (strcmp(input, "5") == 0)
        {
            printf("Thank you for playing. Goodbye!\n");
            exit(0);
        }
        else
        {
            printf("Invalid choice. Please try again.\n");
        }
    }
}