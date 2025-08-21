//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_PLAYERS 4
#define MAX_WORDS 100

typedef struct {
    char *word;
    int length;
    int index;
} Word;

typedef struct {
    char *name;
    int score;
    pthread_t thread;
} Player;

Word words[MAX_WORDS];
Player players[MAX_PLAYERS];

int num_words = 0;
int num_players = 0;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *player_thread(void *arg) {
    Player *player = (Player *)arg;

    while (1) {
        pthread_mutex_lock(&mutex);

        if (num_words == 0) {
            pthread_mutex_unlock(&mutex);
            continue;
        }

        Word *word = &words[num_words - 1];
        int length = word->length;

        int is_palindrome = 1;
        for (int i = 0; i < length / 2; i++) {
            if (word->word[i] != word->word[length - i - 1]) {
                is_palindrome = 0;
                break;
            }
        }

        if (is_palindrome) {
            player->score++;
            printf("%s wins!\n", player->name);
        }

        num_words--;

        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main() {
    FILE *fp = fopen("words.txt", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file\n");
        return EXIT_FAILURE;
    }

    char line[101];
    while (fgets(line, 100, fp) != NULL) {
        words[num_words].word = strdup(line);
        words[num_words].length = strlen(line) - 1;
        words[num_words].index = num_words;
        num_words++;
    }

    fclose(fp);

    printf("Enter the names of the players (max %d):\n", MAX_PLAYERS);
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].name = malloc(101);
        scanf("%s", players[i].name);
        players[i].score = 0;
        num_players++;
    }

    for (int i = 0; i < num_players; i++) {
        pthread_create(&players[i].thread, NULL, player_thread, &players[i]);
    }

    while (1) {
        char word[101];
        printf("Enter a word (or 'q' to quit): ");
        scanf("%s", word);

        if (strcmp(word, "q") == 0) {
            break;
        }

        pthread_mutex_lock(&mutex);

        words[num_words].word = strdup(word);
        words[num_words].length = strlen(word);
        words[num_words].index = num_words;
        num_words++;

        pthread_mutex_unlock(&mutex);
    }

    for (int i = 0; i < num_players; i++) {
        pthread_join(players[i].thread, NULL);
    }

    printf("Scores:\n");
    for (int i = 0; i < num_players; i++) {
        printf("%s: %d\n", players[i].name, players[i].score);
    }

    return EXIT_SUCCESS;
}