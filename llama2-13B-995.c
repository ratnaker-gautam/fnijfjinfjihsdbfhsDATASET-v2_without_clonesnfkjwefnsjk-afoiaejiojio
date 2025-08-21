//LLAMA2-13B DATASET v1.0 Category: Memory Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRATITUDE_MEMORY_GAME_SIZE 10

typedef struct {
    char word[50];
    int position;
} gratitude_memory_game_t;

gratitude_memory_game_t gratitude_memory_games[GRATITUDE_MEMORY_GAME_SIZE];

void init_gratitude_memory_game(void) {
    int i;
    for (i = 0; i < GRATITUDE_MEMORY_GAME_SIZE; i++) {
        gratitude_memory_games[i].word[0] = '\0';
        gratitude_memory_games[i].position = -1;
    }
}

void add_gratitude_memory_game(const char* word) {
    int i;
    for (i = 0; i < GRATITUDE_MEMORY_GAME_SIZE; i++) {
        if (strcmp(word, gratitude_memory_games[i].word) == 0) {
            gratitude_memory_games[i].position = i;
            break;
        }
    }
    if (i == GRATITUDE_MEMORY_GAME_SIZE) {
        gratitude_memory_games[i].word[0] = '\0';
        gratitude_memory_games[i].position = -1;
    }
}

void print_gratitude_memory_game(void) {
    int i;
    for (i = 0; i < GRATITUDE_MEMORY_GAME_SIZE; i++) {
        if (gratitude_memory_games[i].position != -1) {
            printf("%d. %s\n", i + 1, gratitude_memory_games[i].word);
        }
    }
}

int main(void) {
    srand(time(NULL));
    init_gratitude_memory_game();

    for (int i = 0; i < 10; i++) {
        const char* word = "Thank you for the delicious ";
        word += rand() % 100;
        add_gratitude_memory_game(word);
    }

    print_gratitude_memory_game();

    return 0;
}