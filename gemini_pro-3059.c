//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_BALLS 75
#define NUM_CARDS 100
#define NUM_ROWS 5
#define NUM_COLS 5

// Data structures
typedef struct {
    int number;
    int marked;
} Ball;

typedef struct {
    Ball grid[NUM_ROWS][NUM_COLS];
    int wins;
} Card;

// Function declarations
void initialize_balls(Ball *balls);
void initialize_cards(Card *cards);
void draw_ball(Ball *balls, int *drawn_balls, int *num_drawn);
void mark_cards(Card *cards, int ball_number);
int check_for_winner(Card *cards);
void print_winning_card(Card *card);

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the balls and cards
    Ball balls[NUM_BALLS];
    initialize_balls(balls);

    Card cards[NUM_CARDS];
    initialize_cards(cards);

    // Draw balls until there is a winner
    int drawn_balls[NUM_BALLS];
    int num_drawn = 0;
    while (check_for_winner(cards) == -1) {
        draw_ball(balls, drawn_balls, &num_drawn);
        mark_cards(cards, balls[drawn_balls[num_drawn - 1]].number);
    }

    // Print the winning card
    int winning_card_index = check_for_winner(cards);
    print_winning_card(&cards[winning_card_index]);

    return 0;
}

// Function definitions
void initialize_balls(Ball *balls) {
    for (int i = 0; i < NUM_BALLS; i++) {
        balls[i].number = i + 1;
        balls[i].marked = 0;
    }
}

void initialize_cards(Card *cards) {
    for (int i = 0; i < NUM_CARDS; i++) {
        for (int j = 0; j < NUM_ROWS; j++) {
            for (int k = 0; k < NUM_COLS; k++) {
                cards[i].grid[j][k].number = (i * NUM_ROWS + j) * NUM_COLS + k + 1;
                cards[i].grid[j][k].marked = 0;
            }
        }
        cards[i].wins = 0;
    }
}

void draw_ball(Ball *balls, int *drawn_balls, int *num_drawn) {
    int ball_index = rand() % NUM_BALLS;
    while (balls[ball_index].marked) {
        ball_index = rand() % NUM_BALLS;
    }
    balls[ball_index].marked = 1;
    drawn_balls[*num_drawn] = ball_index;
    *num_drawn += 1;
}

void mark_cards(Card *cards, int ball_number) {
    for (int i = 0; i < NUM_CARDS; i++) {
        for (int j = 0; j < NUM_ROWS; j++) {
            for (int k = 0; k < NUM_COLS; k++) {
                if (cards[i].grid[j][k].number == ball_number) {
                    cards[i].grid[j][k].marked = 1;
                }
            }
        }
    }
}

int check_for_winner(Card *cards) {
    for (int i = 0; i < NUM_CARDS; i++) {
        // Check for horizontal wins
        for (int j = 0; j < NUM_ROWS; j++) {
            int count = 0;
            for (int k = 0; k < NUM_COLS; k++) {
                if (cards[i].grid[j][k].marked) {
                    count++;
                }
            }
            if (count == NUM_COLS) {
                cards[i].wins++;
                return i;
            }
        }

        // Check for vertical wins
        for (int k = 0; k < NUM_COLS; k++) {
            int count = 0;
            for (int j = 0; j < NUM_ROWS; j++) {
                if (cards[i].grid[j][k].marked) {
                    count++;
                }
            }
            if (count == NUM_ROWS) {
                cards[i].wins++;
                return i;
            }
        }

        // Check for diagonal wins
        int count1 = 0;
        for (int j = 0; j < NUM_ROWS; j++) {
            for (int k = 0; k < NUM_COLS; k++) {
                if (j == k && cards[i].grid[j][k].marked) {
                    count1++;
                }
            }
        }
        if (count1 == NUM_ROWS) {
            cards[i].wins++;
            return i;
        }

        int count2 = 0;
        for (int j = 0; j < NUM_ROWS; j++) {
            for (int k = 0; k < NUM_COLS; k++) {
                if (j + k == NUM_ROWS - 1 && cards[i].grid[j][k].marked) {
                    count2++;
                }
            }
        }
        if (count2 == NUM_ROWS) {
            cards[i].wins++;
            return i;
        }
    }

    return -1;
}

void print_winning_card(Card *card) {
    printf("Winning card:\n");
    for (int j = 0; j < NUM_ROWS; j++) {
        for (int k = 0; k < NUM_COLS; k++) {
            printf("%2d ", card->grid[j][k].number);
        }
        printf("\n");
    }
}