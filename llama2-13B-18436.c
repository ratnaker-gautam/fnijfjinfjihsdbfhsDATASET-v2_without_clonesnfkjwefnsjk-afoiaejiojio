//LLAMA2-13B DATASET v1.0 Category: Memory Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MEMORY_SIZE 1024
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int location;
} memory_t;

memory_t memory[MEMORY_SIZE];
int current_word_location = 0;

void init_memory() {
    int i;
    for (i = 0; i < MEMORY_SIZE; i++) {
        memory[i].location = -1;
    }
}

void add_word_to_memory(char *word) {
    int i;
    for (i = 0; i < MEMORY_SIZE; i++) {
        if (memory[i].location == -1) {
            strcpy(memory[i].word, word);
            memory[i].location = current_word_location++;
            break;
        }
    }
}

int get_word_from_memory(int location) {
    if (location < 0 || location >= MEMORY_SIZE) {
        return NULL;
    }
    return memory[location].word;
}

void shuffle_memory() {
    int i, j;
    for (i = 0; i < MEMORY_SIZE; i++) {
        for (j = i + 1; j < MEMORY_SIZE; j++) {
            int temp = memory[i].location;
            memory[i].location = memory[j].location;
            memory[j].location = temp;
        }
    }
}

int main() {
    srand(time(NULL));
    init_memory();

    while (1) {
        char *word = malloc(sizeof(char) * MAX_WORD_LENGTH);
        printf("Enter a word: ");
        fgets(word, MAX_WORD_LENGTH, stdin);
        add_word_to_memory(word);

        shuffle_memory();

        char *random_word = get_word_from_memory(rand() % MEMORY_SIZE);
        if (random_word == NULL) {
            printf("Memory is empty!\n");
        } else {
            printf("Random word: %s\n", random_word);
        }
    }

    return 0;
}