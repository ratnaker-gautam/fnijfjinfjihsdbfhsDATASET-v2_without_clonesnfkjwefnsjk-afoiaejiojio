//GEMINI-pro DATASET v1.0 Category: Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 4
#define WINNING_SCORE 2048

int board[BOARD_SIZE][BOARD_SIZE];
int score;

void initialize_board()
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            board[i][j] = 0;
        }
    }
}

void print_board()
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            printf("%4d", board[i][j]);
        }
        printf("\n");
    }
}

int get_empty_cell()
{
    int num_empty_cells = 0;
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (board[i][j] == 0)
            {
                num_empty_cells++;
            }
        }
    }
    if (num_empty_cells == 0)
    {
        return -1;
    }
    int random_empty_cell = rand() % num_empty_cells;
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (board[i][j] == 0)
            {
                random_empty_cell--;
                if (random_empty_cell == 0)
                {
                    return i * BOARD_SIZE + j;
                }
            }
        }
    }
    return -1;
}

void add_new_tile()
{
    int empty_cell = get_empty_cell();
    if (empty_cell == -1)
    {
        return;
    }
    int new_tile_value = rand() % 10 == 0 ? 4 : 2;
    int row = empty_cell / BOARD_SIZE;
    int col = empty_cell % BOARD_SIZE;
    board[row][col] = new_tile_value;
}

void shift_left()
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 1; j < BOARD_SIZE; j++)
        {
            if (board[i][j] != 0)
            {
                int k = j - 1;
                while (k >= 0 && board[i][k] == 0)
                {
                    board[i][k + 1] = board[i][k];
                    board[i][k] = 0;
                    k--;
                }
                if (board[i][k + 1] == board[i][k])
                {
                    board[i][k + 1] *= 2;
                    score += board[i][k + 1];
                    board[i][k] = 0;
                }
            }
        }
    }
}

void shift_right()
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = BOARD_SIZE - 2; j >= 0; j--)
        {
            if (board[i][j] != 0)
            {
                int k = j + 1;
                while (k < BOARD_SIZE && board[i][k] == 0)
                {
                    board[i][k - 1] = board[i][k];
                    board[i][k] = 0;
                    k++;
                }
                if (board[i][k - 1] == board[i][k])
                {
                    board[i][k - 1] *= 2;
                    score += board[i][k - 1];
                    board[i][k] = 0;
                }
            }
        }
    }
}

void shift_up()
{
    for (int j = 0; j < BOARD_SIZE; j++)
    {
        for (int i = 1; i < BOARD_SIZE; i++)
        {
            if (board[i][j] != 0)
            {
                int k = i - 1;
                while (k >= 0 && board[k][j] == 0)
                {
                    board[k + 1][j] = board[k][j];
                    board[k][j] = 0;
                    k--;
                }
                if (board[k + 1][j] == board[k][j])
                {
                    board[k + 1][j] *= 2;
                    score += board[k + 1][j];
                    board[k][j] = 0;
                }
            }
        }
    }
}

void shift_down()
{
    for (int j = 0; j < BOARD_SIZE; j++)
    {
        for (int i = BOARD_SIZE - 2; i >= 0; i--)
        {
            if (board[i][j] != 0)
            {
                int k = i + 1;
                while (k < BOARD_SIZE && board[k][j] == 0)
                {
                    board[k - 1][j] = board[k][j];
                    board[k][j] = 0;
                    k++;
                }
                if (board[k - 1][j] == board[k][j])
                {
                    board[k - 1][j] *= 2;
                    score += board[k - 1][j];
                    board[k][j] = 0;
                }
            }
        }
    }
}

int game_over()
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (board[i][j] == 0)
            {
                return 0;
            }
        }
    }
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE - 1; j++)
        {
            if (board[i][j] == board[i][j + 1])
            {
                return 0;
            }
        }
    }
    for (int j = 0; j < BOARD_SIZE; j++)
    {
        for (int i = 0; i < BOARD_SIZE - 1; i++)
        {
            if (board[i][j] == board[i + 1][j])
            {
                return 0;
            }
        }
    }
    return 1;
}

int main()
{
    srand(time(NULL));
    initialize_board();
    add_new_tile();
    add_new_tile();
    while (!game_over())
    {
        print_board();
        printf("Score: %d\n", score);
        char c = getchar();
        switch (c)
        {
        case 'w':
            shift_up();
            break;
        case 'a':
            shift_left();
            break;
        case 's':
            shift_down();
            break;
        case 'd':
            shift_right();
            break;
        default:
            break;
        }
        add_new_tile();
    }
    print_board();
    printf("Game Over\n");
    printf("Final Score: %d\n", score);
}