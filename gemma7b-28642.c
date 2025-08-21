//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

void main()
{
    system("clear");
    printf("Welcome to the Morphing Maze!\n");

    int x = 0, y = 0;
    char direction = ' ';

    // Map of the maze
    char **maze = (char **)malloc(5 * sizeof(char *));
    for (int i = 0; i < 5; i++)
    {
        maze[i] = (char *)malloc(5 * sizeof(char));
        for (int j = 0; j < 5; j++)
        {
            maze[i][j] = ' ';
        }
    }

    // Create the morphing character
    char character = 'Z';

    // Game loop
    while (character != 'Q')
    {
        // Draw the maze
        for (int i = 0; i < 5; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                printf("%c ", maze[i][j]);
            }
            printf("\n");
        }

        // Get the user's input
        printf("Enter your direction (N, S, E, W, Q): ");
        scanf("%c", &direction);

        // Move the character
        switch (direction)
        {
            case 'N':
                y--;
                break;
            case 'S':
                y++;
                break;
            case 'E':
                x++;
                break;
            case 'W':
                x--;
                break;
            case 'Q':
                character = 'Q';
                break;
            default:
                printf("Invalid direction.\n");
                break;
        }

        // Check if the character has reached the end of the maze
        if (maze[y][x] == 'E')
        {
            printf("Congratulations! You have completed the morphing maze!\n");
            character = 'Q';
        }

        // Place the character in the maze
        maze[y][x] = character;
    }

    // Free the memory allocated for the maze
    for (int i = 0; i < 5; i++)
    {
        free(maze[i]);
    }
    free(maze);

    return 0;
}