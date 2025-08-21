//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CLUES 5
#define MAX_NAME_LEN 50

typedef struct {
    char clue[100];
    char answer[50];
} Riddle;

typedef struct {
    char name[MAX_NAME_LEN];
    int score;
} Player;

void initializeRiddles(Riddle riddles[]) {
    strcpy(riddles[0].clue, "I speak without a mouth and hear without ears. I have no body, but I come alive with wind. What am I?");
    strcpy(riddles[0].answer, "echo");

    strcpy(riddles[1].clue, "I can fly without wings. I can cry without eyes. Wherever I go, darkness flies. What am I?");
    strcpy(riddles[1].answer, "cloud");

    strcpy(riddles[2].clue, "The more you take, the more you leave behind. What am I?");
    strcpy(riddles[2].answer, "footsteps");

    strcpy(riddles[3].clue, "I’m not alive, but I can grow. I don’t have lungs, but I need air. What am I?");
    strcpy(riddles[3].answer, "fire");

    strcpy(riddles[4].clue, "What has keys but can’t open locks?");
    strcpy(riddles[4].answer, "piano");
}

void displayIntro(Player *player) {
    printf("Welcome to the Treasure Hunt Game!\n");
    printf("Please enter your name: ");
    fgets(player->name, MAX_NAME_LEN, stdin);
    strtok(player->name, "\n"); // Remove the newline character
    player->score = 0;
}

void playGame(Riddle riddles[], Player *player) {
    int index, correct;
    char userAnswer[50];

    printf("You have %d riddles to solve to uncover the treasure!\n", MAX_CLUES);
    for (index = 0; index < MAX_CLUES; index++) {
        printf("\nRiddle %d: %s\n", index + 1, riddles[index].clue);
        printf("Your answer: ");
        fgets(userAnswer, sizeof(userAnswer), stdin);
        strtok(userAnswer, "\n"); // Remove the newline character
        
        if (strcasecmp(userAnswer, riddles[index].answer) == 0) {
            printf("Correct!\n");
            player->score += 10;
        } else {
            printf("Wrong! The correct answer was: %s\n", riddles[index].answer);
        }
    }
}

void displayResult(Player *player) {
    printf("\nGame Over! Your total score is: %d\n", player->score);
    if (player->score == 50) {
        printf("Congratulations %s! You've unlocked the hidden treasure!\n", player->name);
    } else {
        printf("Better luck next time, %s!\n", player->name);
    }
}

int main() {
    Player player;
    Riddle riddles[MAX_CLUES];

    initializeRiddles(riddles);
    
    displayIntro(&player);
    playGame(riddles, &player);
    displayResult(&player);

    return 0;
}