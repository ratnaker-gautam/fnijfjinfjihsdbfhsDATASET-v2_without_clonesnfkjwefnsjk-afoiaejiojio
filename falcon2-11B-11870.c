//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

void main()
{
    srand(time(0));
    int choice;
    char name[100];
    char verb[100];
    char noun[100];
    
    printf("Welcome to the Text-Based Adventure Game!\n\n");
    printf("What is your name? ");
    fgets(name, sizeof(name), stdin);
    
    printf("Hello, %s!\n", name);
    printf("You find yourself in a dark and mysterious forest.\n");
    printf("You see a path leading to your left and a path leading to your right.\n");
    
    do
    {
        printf("Which path will you take? (left/right): ");
        fgets(verb, sizeof(verb), stdin);
        
        printf("What do you see? ");
        fgets(noun, sizeof(noun), stdin);
        
        choice = rand() % 2;
        
        if (choice == 0)
        {
            printf("You stumble upon a magical crystal!\n");
            printf("The crystal grants you the power to control the elements!\n");
            printf("What will you do with your newfound power?\n");
            printf("(1) Control the wind\n");
            printf("(2) Control the water\n");
            printf("(3) Control the earth\n");
        }
        else
        {
            printf("You find a mysterious chest!\n");
            printf("The chest is locked and you need a key to open it.\n");
            printf("What will you do?\n");
            printf("(1) Look for the key\n");
            printf("(2) Leave the chest alone\n");
        }
        
        printf("> ");
        fgets(verb, sizeof(verb), stdin);
    } while (strcmp(verb, "quit")!= 0);
    
    printf("Game Over!\n");
}