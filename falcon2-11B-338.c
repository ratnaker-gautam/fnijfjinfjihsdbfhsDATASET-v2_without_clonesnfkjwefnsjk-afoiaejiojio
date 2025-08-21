//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//Constants
#define SCORE_THRESHOLD 20
#define AI_WINS "AI Wins!"
#define PLAYER_WINS "Player Wins!"
#define BALL_SPEED 4
#define AI_THINKING_TIME 1000
#define MAX_SCORE 100

int score_player = 0;
int score_ai = 0;

void print_score() {
    printf("Player: %d, AI: %d\n", score_player, score_ai);
}

void game_over() {
    printf("Game Over!\n");
    if(score_player > score_ai) {
        printf("%s\n", PLAYER_WINS);
    } else if(score_ai > score_player) {
        printf("%s\n", AI_WINS);
    } else {
        printf("Tie!\n");
    }
}

void handle_keyboard_input(int key) {
    if(key == 'w') {
        printf("Player moved up.\n");
    } else if(key =='s') {
        printf("Player moved down.\n");
    }
}

void move_ball(int direction) {
    if(direction == 0) {
        printf("Ball moves up.\n");
    } else if(direction == 1) {
        printf("Ball moves down.\n");
    }
}

void ai_move() {
    printf("AI is thinking...\n");
    sleep(AI_THINKING_TIME);
    printf("AI moved down.\n");
}

int main() {
    srand(time(NULL));
    score_player = 0;
    score_ai = 0;

    printf("Welcome to Pong!\n");
    print_score();

    while(score_player < MAX_SCORE && score_ai < MAX_SCORE) {
        printf("Player: w - move up, s - move down.\n");
        printf("AI: - AI is thinking...\n");

        //Handle keyboard input
        int key = getchar();
        handle_keyboard_input(key);

        //Move ball
        int direction = rand() % 2;
        move_ball(direction);

        //AI move
        ai_move();

        sleep(BALL_SPEED);
    }

    game_over();

    return 0;
}