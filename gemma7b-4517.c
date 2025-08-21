//Gemma-7B DATASET v1.0 Category: Phone Book ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>

int main()
{
    char phoneBook[10][20];
    int i = 0, j = 0, found = 0;

    // Initialize the phone book
    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 20; j++)
        {
            phoneBook[i][j] = '\0';
        }
    }

    // Add some sample data
    phoneBook[0][0] = 'A';
    phoneBook[0][1] = 'B';
    phoneBook[0][2] = 'C';
    phoneBook[1][0] = 'D';
    phoneBook[1][1] = 'E';
    phoneBook[1][2] = 'F';

    // Search for a name
    char name[20];
    printf("Enter a name: ");
    scanf("%s", name);

    // Search for the name in the phone book
    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 20; j++)
        {
            if (strcmp(name, phoneBook[i][j]) == 0)
            {
                found = 1;
                printf("Phone number: %s\n", phoneBook[i][j + 1]);
            }
        }
    }

    // If the name was not found
    if (!found)
    {
        printf("Name not found.\n");
    }

    return 0;
}