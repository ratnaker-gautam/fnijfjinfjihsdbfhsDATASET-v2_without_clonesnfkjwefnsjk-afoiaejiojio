//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char name[50];
    char command[100];
    char response[100];

    printf("Welcome to the post-apocalyptic world!\n");
    printf("What is your name?\n");
    fgets(name, sizeof(name), stdin);
    printf("Welcome, %s!\n", name);

    while (1)
    {
        printf("What would you like to do?\n");
        fgets(command, sizeof(command), stdin);

        if (strcmp(command, "quit") == 0)
        {
            printf("Goodbye, %s!\n", name);
            break;
        }
        else if (strcmp(command, "explore") == 0)
        {
            printf("You are in a post-apocalyptic wasteland.\n");
            printf("You can see a ruined city in the distance.\n");
            printf("What would you like to do?\n");
            fgets(command, sizeof(command), stdin);
            if (strcmp(command, "go to city") == 0)
            {
                printf("You approach the city, but it is heavily fortified.\n");
                printf("You decide to explore the surrounding area instead.\n");
            }
            else if (strcmp(command, "explore area") == 0)
            {
                printf("You explore the area and find a small village.\n");
                printf("What would you like to do?\n");
                fgets(command, sizeof(command), stdin);
                if (strcmp(command, "join village") == 0)
                {
                    printf("You join the village and help them rebuild.\n");
                    printf("The end.\n");
                    break;
                }
                else if (strcmp(command, "leave village") == 0)
                {
                    printf("You leave the village and continue exploring.\n");
                }
                else if (strcmp(command, "explore area again") == 0)
                {
                    printf("You explore the area again and find a hidden bunker.\n");
                    printf("What would you like to do?\n");
                    fgets(command, sizeof(command), stdin);
                    if (strcmp(command, "enter bunker") == 0)
                    {
                        printf("You enter the bunker and discover a hidden underground laboratory.\n");
                        printf("What would you like to do?\n");
                        fgets(command, sizeof(command), stdin);
                        if (strcmp(command, "explore laboratory") == 0)
                        {
                            printf("You explore the laboratory and find a stash of weapons and supplies.\n");
                            printf("What would you like to do?\n");
                            fgets(command, sizeof(command), stdin);
                            if (strcmp(command, "take weapons") == 0)
                            {
                                printf("You take the weapons and supplies and leave the bunker.\n");
                                printf("The end.\n");
                                break;
                            }
                        }
                        else if (strcmp(command, "leave laboratory") == 0)
                        {
                            printf("You leave the laboratory and continue exploring.\n");
                        }
                    }
                    else
                    {
                        printf("Invalid command.\n");
                    }
                }
                else
                {
                    printf("Invalid command.\n");
                }
            }
            else
            {
                printf("Invalid command.\n");
            }
        }
        else
        {
            printf("Invalid command.\n");
        }
    }

    return 0;
}