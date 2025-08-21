//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    char name[100];
    char choice;

    printf("Welcome to the romantic adventure!\n");
    printf("What is your name? ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Hello %s!\n", name);
    printf("You are in a beautiful garden.\n");
    printf("There is a bench here.\n");
    printf("Would you like to sit on the bench? (y/n) ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    choice = name[0];
    if (choice == 'y')
    {
        printf("You sit down on the bench.\n");
        printf("There is a lovely rose bush nearby.\n");
        printf("Would you like to smell the roses? (y/n) ");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';

        choice = name[0];
        if (choice == 'y')
        {
            printf("You lean over and take a deep breath.\n");
            printf("You can smell the sweet fragrance of the roses.\n");
            printf("You feel a gentle breeze on your face.\n");
            printf("Suddenly, someone sits down next to you.\n");
            printf("You turn your head and see a beautiful woman.\n");
            printf("She smiles at you and says, 'Hi, I'm %s.'\n", name);
            printf("What do you say? ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = '\0';

            choice = name[0];
            if (choice == 'y')
            {
                printf("She smiles again and says, 'Would you like to go for a walk with me?'\n");
                printf("What do you say? ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';

                choice = name[0];
                if (choice == 'y')
                {
                    printf("You get up from the bench and take her hand.\n");
                    printf("You walk hand in hand through the garden.\n");
                    printf("You talk and laugh as you walk.\n");
                    printf("You feel so happy and content.\n");
                    printf("You turn to her and say, 'I love you, %s.'\n", name);
                    printf("She smiles and says, 'I love you too, %s.'\n", name);
                    printf("You kiss her gently.\n");
                    printf("The End.\n");
                }
                else
                {
                    printf("You politely decline and say, 'I'm sorry, but I have to go now.'\n");
                    printf("She smiles and says, 'It was nice meeting you, %s.'\n", name);
                    printf("You wave goodbye and walk away.\n");
                    printf("The End.\n");
                }
            }
            else
            {
                printf("You politely decline and say, 'I'm sorry, but I have to go now.'\n");
                printf("She smiles and says, 'It was nice meeting you, %s.'\n", name);
                printf("You wave goodbye and walk away.\n");
                printf("The End.\n");
            }
        }
        else
        {
            printf("You politely decline and say, 'I'm sorry, but I have to go now.'\n");
            printf("She smiles and says, 'It was nice meeting you, %s.'\n", name);
            printf("You wave goodbye and walk away.\n");
            printf("The End.\n");
        }
    }
    else
    {
        printf("You politely decline and say, 'I'm sorry, but I have to go now.'\n");
        printf("She smiles and says, 'It was nice meeting you, %s.'\n", name);
        printf("You wave goodbye and walk away.\n");
        printf("The End.\n");
    }
    return 0;
}