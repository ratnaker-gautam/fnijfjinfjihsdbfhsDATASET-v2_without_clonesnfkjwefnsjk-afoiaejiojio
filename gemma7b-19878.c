//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void main()
{
    char username[20];
    char password[20];

    printf("Welcome to the C Online Examination System!\n");
    printf("Please enter your username: ");
    scanf("%s", username);

    printf("Please enter your password: ");
    scanf("%s", password);

    // Validate username and password
    if (strcmp(username, "admin") == 0 && strcmp(password, "secret") == 0)
    {
        // User is authenticated
        printf("Welcome, %s! You are now logged in.", username);
        printf("\nWhat would you like to do? (1) Take a test, (2) View your results, (3) Exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                // Take a test
                printf("Please select the test you want to take:");
                break;
            case 2:
                // View your results
                printf("Your results are available here:");
                break;
            case 3:
                // Exit
                printf("Thank you for using the C Online Examination System, %s. See you next time.", username);
                break;
            default:
                printf("Invalid choice. Please try again.");
                break;
        }
    }
    else
    {
        // User is not authenticated
        printf("Invalid username or password. Please try again.");
    }

    return 0;
}