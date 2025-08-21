//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

//Constants and defines
#define NUM_ROWS 5
#define NUM_COLS 5
#define NUM_BALLS 75
#define MAX_NUM_PER_ROW 5

//Global variables
int cards[NUM_ROWS][NUM_COLS];
int called_balls[NUM_BALLS];
int num_called_balls;
bool game_over;

//Function prototypes
void initialize_cards();
void print_cards();
void call_ball();
void check_for_winner();

int main() {
    //Seed the random number generator
    srand(time(NULL));

    //Initialize the cards
    initialize_cards();

    //Print the cards
    print_cards();

    //Start the game loop
    while (!game_over) {
        //Call a ball
        call_ball();

        //Check for a winner
        check_for_winner();

        //Print the cards
        print_cards();
    }

    //Print the winning card
    printf("The winning card is:\n");
    print_cards();

    return 0;
}

void initialize_cards() {
    //Clear the cards
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            cards[i][j] = 0;
        }
    }

    //Generate random numbers for the cards
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            int num;
            do {
                num = rand() % NUM_BALLS + 1;
            } while (cards[i][j] == num);
            cards[i][j] = num;
        }
    }
}

void print_cards() {
    //Print the header
    printf("  B  I  N  G  O\n");

    //Print the cards
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%2d ", cards[i][j]);
        }
        printf("\n");
    }

    //Print the called balls
    printf("Called balls: ");
    for (int i = 0; i < num_called_balls; i++) {
        printf("%2d ", called_balls[i]);
    }
    printf("\n");
}

void call_ball() {
    //Generate a random number for the ball
    int num;
    do {
        num = rand() % NUM_BALLS + 1;
    } while (num_called_balls > 0 && called_balls[num_called_balls - 1] == num);

    //Add the ball to the list of called balls
    called_balls[num_called_balls++] = num;
}

void check_for_winner() {
    //Check for a horizontal win
    for (int i = 0; i < NUM_ROWS; i++) {
        int count = 0;
        for (int j = 0; j < NUM_COLS; j++) {
            if (cards[i][j] == called_balls[num_called_balls - 1]) {
                count++;
            }
        }
        if (count == NUM_COLS) {
            game_over = true;
            return;
        }
    }

    //Check for a vertical win
    for (int j = 0; j < NUM_COLS; j++) {
        int count = 0;
        for (int i = 0; i < NUM_ROWS; i++) {
            if (cards[i][j] == called_balls[num_called_balls - 1]) {
                count++;
            }
        }
        if (count == NUM_ROWS) {
            game_over = true;
            return;
        }
    }

    //Check for a diagonal win
    int count = 0;
    for (int i = 0; i < NUM_ROWS; i++) {
        if (cards[i][i] == called_balls[num_called_balls - 1]) {
            count++;
        }
    }
    if (count == NUM_ROWS) {
        game_over = true;
        return;
    }

    count = 0;
    for (int i = 0; i < NUM_ROWS; i++) {
        if (cards[i][NUM_COLS - i - 1] == called_balls[num_called_balls - 1]) {
            count++;
        }
    }
    if (count == NUM_ROWS) {
        game_over = true;
        return;
    }
}