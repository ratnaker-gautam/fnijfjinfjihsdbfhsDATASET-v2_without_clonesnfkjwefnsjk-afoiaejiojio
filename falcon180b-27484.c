//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORD_LENGTH 20
#define MAX_SENTENCES 1000
#define MAX_WORDS 1000
#define MAX_PLAYERS 10

typedef struct {
    char name[20];
    int score;
    int num_sentences;
} Player;

Player players[MAX_PLAYERS];
int num_players;
char sentences[MAX_SENTENCES][MAX_SENTENCE_LENGTH];
int num_sentences;
char words[MAX_WORDS][MAX_WORD_LENGTH];
int num_words;

void init() {
    num_players = 0;
    num_sentences = 0;
    num_words = 0;
}

void add_player(char* name) {
    strcpy(players[num_players].name, name);
    players[num_players].score = 0;
    players[num_players].num_sentences = 0;
    num_players++;
}

void add_sentence(char* sentence) {
    int i;
    for (i = 0; i < num_sentences; i++) {
        if (strcmp(sentences[i], sentence) == 0) {
            players[0].num_sentences++;
            return;
        }
    }
    strcpy(sentences[num_sentences], sentence);
    num_sentences++;
}

void add_word(char* word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(words[i], word) == 0) {
            return;
        }
    }
    strcpy(words[num_words], word);
    num_words++;
}

int get_sentence_score(char* sentence) {
    int score = 0;
    int i;
    for (i = 0; i < num_words; i++) {
        int j;
        for (j = 0; j < strlen(sentence); j++) {
            if (tolower(sentence[j]) == tolower(words[i][0])) {
                score++;
                break;
            }
        }
    }
    return score;
}

void print_scores() {
    int i;
    for (i = 0; i < num_players; i++) {
        printf("%s: %d\n", players[i].name, players[i].score);
    }
}

int main() {
    init();
    add_player("Alice");
    add_player("Bob");
    add_player("Charlie");
    add_sentence("The quick brown fox jumps over the lazy dog.");
    add_sentence("The lazy dog jumps over the quick brown fox.");
    add_sentence("The quick brown fox jumps over the dog.");
    print_scores();
    return 0;
}