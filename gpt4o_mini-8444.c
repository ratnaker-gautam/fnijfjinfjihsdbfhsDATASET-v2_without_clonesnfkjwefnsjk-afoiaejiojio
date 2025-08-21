//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 30
#define MAX_QUESTIONS 10

typedef struct {
    char name[MAX_NAME_LEN];
    int health;
    int strength;
    int intelligence;
} Knight;

typedef struct {
    char question[MAX_NAME_LEN];
    char answer[MAX_NAME_LEN];
} Riddle;

typedef struct {
    int level;
    Knight *knight;
    Riddle *riddles;
} Castle;

void createKnight(Knight *k, char *name, int health, int strength, int intelligence) {
    strncpy(k->name, name, MAX_NAME_LEN);
    k->health = health;
    k->strength = strength;
    k->intelligence = intelligence;
}

void createRiddle(Riddle *r, char *question, char *answer) {
    strncpy(r->question, question, MAX_NAME_LEN);
    strncpy(r->answer, answer, MAX_NAME_LEN);
}

void printKnightStats(Knight *k) {
    printf("Knight Name: %s\n", k->name);
    printf("Health: %d\n", k->health);
    printf("Strength: %d\n", k->strength);
    printf("Intelligence: %d\n", k->intelligence);
}

void printRiddles(Riddle *riddles, int count) {
    printf("\nRiddles in the Castle:\n");
    for (int i = 0; i < count; i++) {
        printf("Riddle %d: %s\n", i + 1, riddles[i].question);
    }
}

int answerRiddle(Riddle *r, char *answer) {
    return strcmp(r->answer, answer) == 0;
}

void enterCastle(Castle *castle) {
    printf("Welcome to the Castle of Enlightenment!\n");
    printf("You are to face the riddles within.\n");

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        char playerAnswer[MAX_NAME_LEN];
        printf("\nYour strength: %d, Intelligence: %d\n", castle->knight->strength, castle->knight->intelligence);
        printf("Riddle %d awaits:\n", i + 1);
        printRiddles(castle->riddles, MAX_QUESTIONS);

        printf("Answer the riddle: ");
        fgets(playerAnswer, MAX_NAME_LEN, stdin);
        strtok(playerAnswer, "\n");  // remove the newline

        if (answerRiddle(&castle->riddles[i], playerAnswer)) {
            printf("Correct! You may proceed.\n");
        } else {
            printf("Incorrect! The castle guards will reduce your health.\n");
            castle->knight->health -= 10;
        }
        if (castle->knight->health <= 0) {
            printf("Alas! The knight has fallen!\n");
            return;
        }
    }
    printf("The knight has braved the riddles! Worthy to claim the treasure!\n");
}

int main() {
    Knight knight;
    Riddle riddles[MAX_QUESTIONS];
    Castle castle;

    createKnight(&knight, "Sir Lancelot", 100, 20, 30);
    
    createRiddle(&riddles[0], "What has keys but can't open locks?", "A piano");
    createRiddle(&riddles[1], "What has to be broken before you can use it?", "An egg");
    createRiddle(&riddles[2], "I’m tall when I’m young, and I’m short when I’m old. What am I?", "A candle");
    createRiddle(&riddles[3], "What runs around the yard without moving?", "A fence");
    createRiddle(&riddles[4], "What can travel around the world while staying in a corner?", "A stamp");
    createRiddle(&riddles[5], "What has one eye but can't see?", "A needle");
    createRiddle(&riddles[6], "What begins with T and ends with T and has T in it?", "A teapot");
    createRiddle(&riddles[7], "What gets wetter as it dries?", "A towel");
    createRiddle(&riddles[8], "What has words but never speaks?", "A book");
    createRiddle(&riddles[9], "What is full of holes but still holds water?", "A sponge");

    castle.level = 1;
    castle.knight = &knight;
    castle.riddles = riddles;

    printKnightStats(&knight);
    enterCastle(&castle);

    return 0;
}