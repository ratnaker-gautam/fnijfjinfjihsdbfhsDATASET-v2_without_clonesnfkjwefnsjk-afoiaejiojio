//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

void func_a(void)
{
    printf("You are in a dark room. You hear a rustling in the bushes.\n");
    printf("What do you do? (Press 1 for fight, 2 for flee): ");

    int choice = getchar();

    switch (choice)
    {
        case 1:
            printf("You charge at the source of the sound, but nothing is there.\n");
            func_a();
            break;
        case 2:
            printf("You flee into the night. You hear the sound of footsteps chasing you.\n");
            func_b();
            break;
        default:
            printf("Invalid input.\n");
            func_a();
    }
}

void func_b(void)
{
    printf("You run through the forest, but the footsteps are close behind.\n");
    printf("What do you do? (Press 1 for fight, 2 for flee): ");

    int choice = getchar();

    switch (choice)
    {
        case 1:
            printf("You fight back, but the footsteps stop. You hear a sigh.\n");
            func_a();
            break;
        case 2:
            printf("You flee deeper into the forest. You hear the sound of someone catching up.\n");
            func_c();
            break;
        default:
            printf("Invalid input.\n");
            func_b();
    }
}

void func_c(void)
{
    printf("You are trapped in a cage. You hear a voice.\n");
    printf("What do you do? (Press 1 for fight, 2 for surrender): ");

    int choice = getchar();

    switch (choice)
    {
        case 1:
            printf("You fight back, but the voice is too strong. You are defeated.\n");
            exit(0);
        case 2:
            printf("You surrender, and the voice is satisfied.\n");
            exit(0);
        default:
            printf("Invalid input.\n");
            func_c();
    }
}

int main(void)
{
    func_a();

    return 0;
}