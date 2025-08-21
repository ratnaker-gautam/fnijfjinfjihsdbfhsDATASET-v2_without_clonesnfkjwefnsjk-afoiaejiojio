//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int health = 100;
    int armor = 50;
    char name[20];
    printf("Enter your name: ");
    scanf("%s", name);

    printf("Welcome, %s, to the wacky world of Text-Based Adventure!", name);

    printf("You are in a dingy tavern, the smell of cheap ale and desperation hanging thick in the air.");

    // The bartender is a suspicious character
    printf("A greasy bartender, known only as 'Screech,' is glaring at you.");

    // You have three options:
    // 1. Attack Screech
    // 2. Try to bribe him
    // 3. Attempt to sneak out

    int choice = 0;
    printf("Please enter your choice (1, 2, 3): ");
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            printf("You lunged at Screech, but he's too quick. He dodged your attack and poured a glass of cheap ale on your head.");
            health -= 20;
            break;
        case 2:
            printf("You offered Screech a wad of cash, but he's a greedy man and wants more. You failed to bribe him.");
            break;
        case 3:
            printf("You tried to sneak out, but Screech caught you. He's a very angry bartender, and he's not afraid to use violence.");
            health -= 30;
            break;
        default:
            printf("Invalid choice. Please try again.");
    }

    // You have to leave the tavern
    if (health <= 0)
    {
        printf("You are dead. Game Over!");
    }
    else
    {
        printf("You managed to escape the tavern. You're a lucky person, %s.", name);
    }

    return 0;
}