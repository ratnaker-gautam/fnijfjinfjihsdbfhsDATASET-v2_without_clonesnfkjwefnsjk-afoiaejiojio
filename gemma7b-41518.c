//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

#define MAX_SHAPE_FORMS 5

typedef struct ShapeForm
{
    char name[20];
    int health;
    int attack;
    int defense;
} ShapeForm;

ShapeForm forms[MAX_SHAPE_FORMS] =
{
    {"Human", 100, 15, 10},
    {"Bear", 80, 18, 12},
    {"Lion", 60, 20, 14},
    {"Snake", 40, 19, 16},
    {"Dragon", 20, 22, 18}
};

int main()
{
    int current_form = 0;
    char command;

    printf("You are a shape shifter. Choose your form:\n");
    for (int i = 0; i < MAX_SHAPE_FORMS; i++)
    {
        printf("%d. %s\n", i + 1, forms[i].name);
    }

    scanf("Enter your choice: ", &command);

    switch (command - '1')
    {
        case 0:
            current_form = 0;
            break;
        case 1:
            current_form = 1;
            break;
        case 2:
            current_form = 2;
            break;
        case 3:
            current_form = 3;
            break;
        case 4:
            current_form = 4;
            break;
        default:
            printf("Invalid choice.\n");
            return 1;
    }

    printf("You have chosen the %s form.\n", forms[current_form].name);
    printf("Health: %d, Attack: %d, Defense: %d\n", forms[current_form].health, forms[current_form].attack, forms[current_form].defense);

    return 0;
}