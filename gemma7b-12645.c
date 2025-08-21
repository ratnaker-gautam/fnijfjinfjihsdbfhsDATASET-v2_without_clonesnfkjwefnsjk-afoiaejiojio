//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 20

void draw_board(int **board)
{
    for(int r = 0; r < MAX; r++)
    {
        for(int c = 0; c < MAX; c++)
        {
            printf("%c ", board[r][c] ? 'O' : '.');
        }
        printf("\n");
    }
}

int main()
{
    srand(time(NULL));

    int **board = (int**)malloc(MAX * sizeof(int*));
    for(int r = 0; r < MAX; r++)
    {
        board[r] = (int*)malloc(MAX * sizeof(int));
    }

    for(int r = 0; r < MAX; r++)
    {
        for(int c = 0; c < MAX; c++)
        {
            board[r][c] = rand() % 2;
        }
    }

    draw_board(board);

    int generation = 0;
    while(1)
    {
        draw_board(board);
        printf("Generation: %d\n", generation++);

        for(int r = 0; r < MAX; r++)
        {
            for(int c = 0; c < MAX; c++)
            {
                int alive = 0;
                for(int dr = -1; dr <= 1; dr++)
                {
                    for(int dc = -1; dc <= 1; dc++)
                    {
                        if(board[r][c] && board[r + dr][c + dc])
                        {
                            alive++;
                        }
                    }
                }

                if(board[r][c] && alive < 2)
                {
                    board[r][c] = 0;
                }
                else if(board[r][c] == 0 && alive == 2)
                {
                    board[r][c] = 1;
                }
            }
        }

        if(board[MAX - 1][MAX - 1] == 1)
        {
            break;
        }
    }

    draw_board(board);
    printf("Game Over!\n");

    for(int r = 0; r < MAX; r++)
    {
        free(board[r]);
    }
    free(board);

    return 0;
}