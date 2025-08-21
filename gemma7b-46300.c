//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int board[10][10] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 1, 1, 0, 0, 0, 0, 0},
                           {0, 0, 0, 1, 1, 0, 0, 0, 0, 0},
                           {0, 0, 0, 1, 1, 0, 0, 0, 0, 0},
                           {0, 0, 0, 1, 1, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 1, 1, 0, 0, 0},
                           {0, 0, 0, 0, 0, 1, 1, 0, 0, 0},
                           {0, 0, 0, 0, 0, 1, 1, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    int gen_next(int **board)
    {
        int i, j, live_cells = 0;

        for (i = 0; i < 10; i++)
        {
            for (j = 0; j < 10; j++)
            {
                int neighbors = 0;

                if (i > 0) neighbors++;
                if (i < 9) neighbors++;
                if (j > 0) neighbors++;
                if (j < 9) neighbors++;

                if (board[i][j] == 1 && neighbors >= 2) live_cells++;
                else if (board[i][j] == 0 && neighbors == 3) live_cells++;
            }
        }

        return live_cells;
    }

    int main_game(int **board)
    {
        int live_cells = gen_next(board);

        if (live_cells > 30)
        {
            printf("Game Over! The population exceeds the limit.\n");
            return 1;
        }

        printf("The number of live cells in the next generation is: %d\n", live_cells);

        return 0;
    }

    main_game(board);

    return 0;
}