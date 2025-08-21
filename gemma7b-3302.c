//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

void main()
{
    char ch;
    int room = 1;

    printf("Welcome to the peaceful town of Willow Creek.\n");
    printf("You find yourself standing in the town square.\n");

    while (1)
    {
        printf("What would you like to do? (type a letter): ");
        ch = getchar();

        switch (ch)
        {
            case 'w':
                room = 2;
                printf("You walk west and enter the forest.\n");
                break;
            case 'e':
                room = 3;
                printf("You walk east and find an ancient temple.\n");
                break;
            case 's':
                room = 4;
                printf("You walk south and encounter a friendly cat.\n");
                break;
            case 'n':
                room = 5;
                printf("You walk north and find a hidden treasure.\n");
                break;
            default:
                printf("Invalid input. Please try again.\n");
                break;
        }

        if (room == 2)
        {
            printf("You are in the forest. The trees are tall and the leaves are thick.\n");
        }
        else if (room == 3)
        {
            printf("You are in the ancient temple. The walls are covered in hieroglyphs.\n");
        }
        else if (room == 4)
        {
            printf("You are in the town square. The houses are small and the streets are narrow.\n");
        }
        else if (room == 5)
        {
            printf("You are in the hidden treasure. The treasure is a gold coin.\n");
        }

        if (room == 5)
        {
            break;
        }
    }

    printf("Thank you for playing. See you again soon.\n");
}