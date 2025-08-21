//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

void main()
{
    char location = 'a';
    char character = 'p';
    int inventory = 0;

    // Scene 1: The Study
    if (location == 'a')
    {
        printf("You are in Sherlock Holmes' study.\n");
        printf("A mysterious letter sits on his desk.\n");
        printf("What do you want to do? (e.g. examine, search, etc.) ");
        scanf("%c", &character);

        // Examine the letter
        if (character == 'e')
        {
            printf("You examine the letter carefully. It is from Mr. Moriarty, a notorious criminal.\n");
            printf("The letter contains a secret message. Can you decipher it? (yes/no) ");
            scanf("%c", &character);

            // Decipher the message
            if (character == 'y')
            {
                printf("The message reads: 'Meet me at the wax museum at midnight.'\n");
                location = 'b';
            }
        }

        // Search the room
        else if (character == 's')
        {
            printf("You search the room for clues. You find a hidden compartment containing a lockpick.\n");
            inventory++;
        }
    }

    // Scene 2: The Wax Museum
    else if (location == 'b')
    {
        printf("You arrive at the wax museum. Mr. Moriarty is waiting for you.\n");
        printf("What do you want to do? (e.g. attack, negotiate, etc.) ");
        scanf("%c", &character);

        // Attack Mr. Moriarty
        if (character == 'a')
        {
            printf("You attack Mr. Moriarty. A fight ensues. You win, but Mr. Moriarty escapes.\n");
            location = 'c';
        }

        // Negotiate with Mr. Moriarty
        else if (character == 'n')
        {
            printf("You negotiate with Mr. Moriarty. He agrees to give you the stolen jewels.\n");
            inventory++;
            location = 'c';
        }
    }

    // Scene 3: The Conclusion
    else if (location == 'c')
    {
        printf("You have solved the case! You have recovered the stolen jewels.\n");
        printf("Thank you for playing!\n");
    }

    return 0;
}