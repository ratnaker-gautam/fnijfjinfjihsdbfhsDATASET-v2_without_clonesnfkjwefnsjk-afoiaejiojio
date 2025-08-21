//Falcon-180B DATASET v1.0 Category: Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100
#define MAX_LEVEL 10
#define MAX_TRIES 3
#define MAX_DIFFICULTY 5

// Game modes
#define MODE_ADD 1
#define MODE_SUB 2
#define MODE_MUL 3
#define MODE_DIV 4

// Game settings
int mode = MODE_ADD;
int difficulty = 1;
int level = 1;
int tries = MAX_TRIES;
int score = 0;
int num1, num2;

// Game functions
void init() {
    srand(time(NULL));
    num1 = rand() % MAX_NUM + 1;
    num2 = rand() % MAX_NUM + 1;
    printf("Welcome to the Math Game!\n");
    printf("Mode: %s\n", mode == MODE_ADD? "Addition" : mode == MODE_SUB? "Subtraction" : mode == MODE_MUL? "Multiplication" : "Division");
    printf("Difficulty: %d\n", difficulty);
    printf("Level: %d\n", level);
    printf("Tries: %d\n", tries);
}

void play() {
    int answer, result;
    char input[10];

    printf("Question: %d %s %d = ", num1, mode == MODE_ADD? "+" : mode == MODE_SUB? "-" : mode == MODE_MUL? "*" : "/", num2);
    fgets(input, sizeof(input), stdin);
    answer = atoi(input);

    result = (mode == MODE_ADD? num1 + num2 : mode == MODE_SUB? num1 - num2 : mode == MODE_MUL? num1 * num2 : num1 / num2);

    if (answer == result) {
        printf("Correct!\n");
        score++;
    } else {
        printf("Incorrect. The correct answer is %d.\n", result);
        tries--;
    }

    if (tries == 0) {
        printf("Game over. Your score is %d.\n", score);
        exit(0);
    }

    if (level == MAX_LEVEL) {
        printf("Congratulations! You have completed the game.\n");
        exit(0);
    } else {
        level++;
        init();
        play();
    }
}

int main() {
    init();
    play();

    return 0;
}