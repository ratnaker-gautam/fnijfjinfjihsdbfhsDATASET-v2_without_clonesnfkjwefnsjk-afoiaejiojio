//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

int main()
{
    char team_a[20] = "Montague";
    char team_b[20] = "Capulet";
    int score_a = 0;
    int score_b = 0;
    int round = 1;

    system("cls");
    printf("Welcome to the Battle of the Roses!\n");
    printf("------------------------\n");
    printf("Teams: %s vs. %s\n", team_a, team_b);
    printf("Round: %d\n", round);
    printf("------------------------\n");

    // Game loop
    while (score_a < 5 && score_b < 5)
    {
        // Player chooses action
        printf("Enter 'a' to attack, 'd' to defend, or 's' to surrender: ");
        char action = getchar();

        // Action processing
        switch (action)
        {
            case 'a':
                score_a++;
                printf("Your team has scored a point!\n");
                break;
            case 'd':
                score_b++;
                printf("The opposing team has scored a point.\n");
                break;
            case 's':
                printf("You have surrendered. Game over.\n");
                break;
            default:
                printf("Invalid input. Please try again.\n");
                break;
        }

        // Round increment
        round++;

        system("cls");
        printf("Welcome to the Battle of the Roses!\n");
        printf("------------------------\n");
        printf("Teams: %s vs. %s\n", team_a, team_b);
        printf("Round: %d\n", round);
        printf("------------------------\n");
        printf("Score: %d - %d\n", score_a, score_b);
    }

    // Game over
    system("cls");
    printf("Congratulations! The winner is: ");
    if (score_a > score_b)
    {
        printf("%s!\n", team_a);
    }
    else
    {
        printf("%s!\n", team_b);
    }
    printf("Thank you for playing. Please come again next time.\n");

    return 0;
}