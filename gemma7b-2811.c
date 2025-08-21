//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

void main()
{
    system("clear");
    printf("You wake up in a dimly lit room, the only sound being your breathing and the ticking of a clock.\n");
    printf("A single flickering lightbulb casts long shadows across the peeling paint of the walls.\n");
    printf("Suddenly, a gust of wind blows through the window, extinguishing the light.\n");
    printf("You are plunged into darkness, the only sound being your heart pounding in your chest.\n");
    printf("You hear a click, followed by a shuffling sound. You are alone, but the feeling of dread is overwhelming.\n");
    printf("What do you do?");

    char input;
    scanf("%c", &input);

    switch (input)
    {
        case 'f':
            printf("You flee, running out of the room. The door slams shut behind you.\n");
            break;
        case 'c':
            printf("You cautiously approach the source of the sound, your senses on high alert. You find a hidden switch and flip it on.\n");
            break;
        default:
            printf("Invalid input. Please try again.\n");
    }

    system("clear");
    printf("The room is bathed in a soft, yellow glow. You are safe for now, but the feeling of unease remains.\n");
    printf("What do you do next?");

    scanf("%c", &input);

    switch (input)
    {
        case 'e':
            printf("You exit the room. The door swings open as you push it. You find yourself in a hallway.\n");
            break;
        case 's':
            printf("You search the room for clues. You find a hidden message on the wall: 'The key is in the past.'\n");
            break;
        default:
            printf("Invalid input. Please try again.\n");
    }

    system("clear");
    printf("The hallway is long and winding. You are alone, but you feel a sense of peace. You have a good feeling that you are on the right track.\n");
    printf("What do you do next?");

    scanf("%c", &input);

    switch (input)
    {
        case 'f':
            printf("You flee, running down the hallway. The sound of your own footsteps echoes through the corridor.\n");
            break;
        case 'p':
            printf("You pause, taking a moment to breathe. You feel a sense of accomplishment and relief.\n");
            break;
        default:
            printf("Invalid input. Please try again.\n");
    }

    system("clear");
    printf("You have completed the journey. You have found the key to the past and used it to unlock the secrets of the room.\n");
    printf("The room is bathed in a soft, golden light. You feel a sense of satisfaction and peace.\n");

    return 0;
}