//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define TTT_SIZE             (9)
#define TTT_HUMAN_PLAYERS    (2)
#define TTT_SCORE_DRAW       (0)
#define TTT_SCORE_WIN        (10)
#define TTT_SCORE_LOSS       (-10)

typedef struct ttt_ai_state
{
    uint8_t grid[TTT_SIZE];
    uint8_t next_player;
} ttt_ai_state_t;

typedef struct ttt_ai_move
{
    uint8_t square;
    int score;
} ttt_ai_move_t;

uint8_t ttt_get_other_player(uint8_t player)
{
    return TTT_HUMAN_PLAYERS - player + 1;
}

int8_t ttt_check_winner(ttt_ai_state_t *state)
{
    // check rows
    for (uint8_t i = 0; i < 3; i++)
    {
        if (state->grid[i * 3] != 0 && state->grid[i * 3] == state->grid[i * 3 + 1] && state->grid[i * 3] == state->grid[i * 3 + 2])
        {
            return state->grid[i * 3];
        }
    }

    // check columns
    for (uint8_t i = 0; i < 3; i++)
    {
        if (state->grid[i] != 0 && state->grid[i] == state->grid[i + 3] && state->grid[i] == state->grid[i + 6])
        {
            return state->grid[i];
        }
    }

    // check diagonals
    if (state->grid[0] != 0 && state->grid[0] == state->grid[4] && state->grid[0] == state->grid[8])
    {
        return state->grid[0];
    }

    if (state->grid[2] != 0 && state->grid[2] == state->grid[4] && state->grid[2] == state->grid[6])
    {
        return state->grid[2];
    }

    // no winner
    return 0;
}

int8_t ttt_ai_minimax(ttt_ai_state_t *state, int depth, int alpha, int beta)
{
    int8_t winner = ttt_check_winner(state);
    if (winner != 0)
    {
        if (winner == state->next_player)
        {
            return TTT_SCORE_WIN;
        }
        else
        {
            return TTT_SCORE_LOSS;
        }
    }

    if (depth == 0)
    {
        return 0;
    }

    int best_score = -100;
    for (uint8_t i = 0; i < TTT_SIZE; i++)
    {
        if (state->grid[i] == 0)
        {
            state->grid[i] = state->next_player;
            int score = -ttt_ai_minimax(state, depth - 1, -beta, -alpha);
            state->grid[i] = 0;

            if (score > best_score)
            {
                best_score = score;
            }

            alpha = fmax(alpha, score);
            if (alpha >= beta)
            {
                break;
            }
        }
    }

    return best_score;
}

ttt_ai_move_t ttt_ai_get_best_move(ttt_ai_state_t *state)
{
    ttt_ai_move_t best_move;
    best_move.score = -100;

    for (uint8_t i = 0; i < TTT_SIZE; i++)
    {
        if (state->grid[i] == 0)
        {
            state->grid[i] = state->next_player;
            int score = -ttt_ai_minimax(state, 2, -100, 100);
            state->grid[i] = 0;

            if (score > best_move.score)
            {
                best_move.square = i;
                best_move.score = score;
            }
        }
    }

    return best_move;
}

void ttt_print_grid(ttt_ai_state_t *state)
{
    printf("---------------\n");
    for (uint8_t i = 0; i < 3; i++)
    {
        printf("| %c | %c | %c |\n",
               state->grid[i * 3] == 0 ? ' ' : (state->grid[i * 3] == 1 ? 'X' : 'O'),
               state->grid[i * 3 + 1] == 0 ? ' ' : (state->grid[i * 3 + 1] == 1 ? 'X' : 'O'),
               state->grid[i * 3 + 2] == 0 ? ' ' : (state->grid[i * 3 + 2] == 1 ? 'X' : 'O'));
    }
    printf("---------------\n");
}

int main(void)
{
    ttt_ai_state_t state;
    uint8_t player = 1;
    uint8_t winner = 0;
    uint8_t input;

    memset(&state, 0, sizeof(state));
    state.next_player = player;

    while (winner == 0)
    {
        ttt_print_grid(&state);

        if (player == 1)
        {
            printf("Player 1: ");
            scanf("%d", &input);

            while (state.grid[input - 1] != 0)
            {
                printf("Invalid move. Try again: ");
                scanf("%d", &input);
            }

            state.grid[input - 1] = player;
        }
        else
        {
            ttt_ai_move_t move = ttt_ai_get_best_move(&state);
            printf("AI: %d\n", move.square + 1);
            state.grid[move.square] = player;
        }

        winner = ttt_check_winner(&state);
        player = ttt_get_other_player(player);
        state.next_player = player;
    }

    ttt_print_grid(&state);

    if (winner == TTT_SCORE_DRAW)
    {
        printf("Draw!\n");
    }
    else if (winner == 1)
    {
        printf("Player 1 wins!\n");
    }
    else
    {
        printf("AI wins!\n");
    }

    return 0;
}