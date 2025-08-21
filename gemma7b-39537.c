//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int health = 100;
    int experience = 0;
    char name[20];
    printf("What is your name, adventurer?\n");
    scanf("%s", name);

    printf("Greetings, %s! You are in the wacky world of Blootopia.\n", name);

    // The wacky adventures begin...

    // You encounter a giant spider. What do you do?
    printf("Suddenly, a giant spider with glowing red eyes appears. What do you want to do? (Attack/Flee)\n");
    scanf(" %s", name);

    if (strcmp(name, "Attack") == 0)
    {
        printf("You bravely attack the spider, but it's too quick. It webs you and you lose health.\n");
        health -= 20;
    }
    else if (strcmp(name, "Flee") == 0)
    {
        printf("You flee like a scared cat, but the spider chases you. You lose health.\n");
        health -= 15;
    }
    else
    {
        printf("Invalid input. Please try again.\n");
    }

    // You encounter a talking parrot. What do you do?
    printf("As you wander deeper into Blootopia, you encounter a talking parrot. What do you want to do? (Talk/Steal Food)\n");
    scanf(" %s", name);

    if (strcmp(name, "Talk") == 0)
    {
        printf("The parrot tells you secrets and riddles. You gain experience.\n");
        experience++;
    }
    else if (strcmp(name, "Steal Food") == 0)
    {
        printf("You try to steal food from the parrot, but it bites you. You lose health.\n");
        health -= 10;
    }
    else
    {
        printf("Invalid input. Please try again.\n");
    }

    // You fight a giant troll. What do you do?
    printf("Finally, you encounter a giant troll. It's your final battle! What do you want to do? (Attack/Parry/Negotiate)\n");
    scanf(" %s", name);

    if (strcmp(name, "Attack") == 0)
    {
        printf("You attack the troll, but it's too strong. You lose health.\n");
        health -= 30;
    }
    else if (strcmp(name, "Parry") == 0)
    {
        printf("You parry the troll's attacks, but it still manages to damage you. You lose health.\n");
        health -= 25;
    }
    else if (strcmp(name, "Negotiate") == 0)
    {
        printf("You negotiate with the troll, and he agrees to let you go. You gain experience.\n");
        experience++;
    }
    else
    {
        printf("Invalid input. Please try again.\n");
    }

    // The game ends.
    printf("Congratulations, %s! You have completed your journey in Blootopia.\n", name);

    // Your stats.
    printf("Your health: %d\n", health);
    printf("Your experience: %d\n", experience);

    return 0;
}