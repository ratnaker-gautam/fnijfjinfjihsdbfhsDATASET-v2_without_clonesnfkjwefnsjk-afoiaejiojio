//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main()
{
    char email[100];
    int length = 0;
    int size = 10;
    int option = 0;
    char ch;

    // Initialize the mailing list
    int *mailing_list = (int *)malloc(sizeof(int) * size);
    if (mailing_list == NULL)
    {
        printf("Mailing list allocation failed\n");
        return 1;
    }

    // Display the initial mailing list
    printf("Mailing List\n");
    for (int i = 0; i < size; i++)
    {
        if (mailing_list[i]!= 0)
        {
            printf("%s\n", email);
        }
    }

    // Loop to get user input
    while (1)
    {
        printf("Enter option:\n1. Add a new subscriber\n2. Remove a subscriber\n3. Display the list\n4. Exit\n");
        scanf("%d", &option);

        // Add a new subscriber
        if (option == 1)
        {
            printf("Enter the email address: ");
            fgets(email, 100, stdin);
            email[strcspn(email, "\n")] = '\0'; // remove the newline character
            strcpy(mailing_list[length], email);
            length++;
        }

        // Remove a subscriber
        else if (option == 2)
        {
            printf("Enter the email address to remove: ");
            fgets(email, 100, stdin);
            email[strcspn(email, "\n")] = '\0';
            for (int i = 0; i < size; i++)
            {
                if (strcmp(email, mailing_list[i]) == 0)
                {
                    mailing_list[i] = 0;
                    break;
                }
            }
        }

        // Display the list
        else if (option == 3)
        {
            printf("Mailing List\n");
            for (int i = 0; i < size; i++)
            {
                if (mailing_list[i]!= 0)
                {
                    printf("%s\n", email);
                }
            }
        }

        // Exit the program
        else if (option == 4)
        {
            break;
        }
        else
        {
            printf("Invalid option\n");
        }
    }

    // Free the memory
    free(mailing_list);

    return 0;
}