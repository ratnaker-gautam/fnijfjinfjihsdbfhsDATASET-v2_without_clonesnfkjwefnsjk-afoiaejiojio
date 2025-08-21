//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct Word {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

struct Player {
    char name[20];
    int score;
    struct Word vocabulary[MAX_WORDS];
};

void initializePlayer(struct Player *player) {
    strcpy(player->name, "Player");
    player->score = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        player->vocabulary[i].word[0] = '\0';
        player->vocabulary[i].frequency = 0;
    }
}

void addWordToVocabulary(struct Player *player, char *word) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (player->vocabulary[i].word[0] == '\0') {
            strcpy(player->vocabulary[i].word, word);
            player->vocabulary[i].frequency = 1;
            break;
        }
    }
}

void updateScore(struct Player *player) {
    int i;
    int totalWords = 0;
    for (i = 0; i < MAX_WORDS; i++) {
        if (player->vocabulary[i].word[0]!= '\0') {
            totalWords++;
        }
    }
    player->score = totalWords;
}

int main() {
    srand(time(NULL));
    char word[MAX_WORD_LENGTH];
    int players;
    printf("Enter number of players: ");
    scanf("%d", &players);
    struct Player playersArray[players];
    for (int i = 0; i < players; i++) {
        initializePlayer(&playersArray[i]);
    }
    int round = 1;
    while (true) {
        char message[200];
        sprintf(message, "Round %d: Enter a word (Player %d): ", round, rand() % players);
        printf(message);
        scanf("%s", word);
        for (int i = 0; i < players; i++) {
            if (strcmp(word, playersArray[i].name) == 0) {
                printf("You cannot guess your own name!\n");
                continue;
            }
            int found = false;
            for (int j = 0; j < MAX_WORDS; j++) {
                if (strcmp(word, playersArray[i].vocabulary[j].word) == 0) {
                    playersArray[i].vocabulary[j].frequency++;
                    found = true;
                    break;
                }
            }
            if (!found) {
                addWordToVocabulary(&playersArray[i], word);
            }
        }
        updateScore(&playersArray[0]);
        for (int i = 1; i < players; i++) {
            if (playersArray[i].score > playersArray[0].score) {
                struct Player temp = playersArray[0];
                playersArray[0] = playersArray[i];
                playersArray[i] = temp;
            }
        }
        printf("Scores:\n");
        for (int i = 0; i < players; i++) {
            printf("%s: %d\n", playersArray[i].name, playersArray[i].score);
        }
        printf("\n");
        round++;
    }
    return 0;
}