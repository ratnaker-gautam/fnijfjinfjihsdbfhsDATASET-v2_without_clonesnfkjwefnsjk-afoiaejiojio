//LLAMA2-13B DATASET v1.0 Category: Memory Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MEMORY_SIZE 10
#define STORY_SIZE 100

typedef struct {
    char *word;
    int index;
} memory_t;

void init_memory(memory_t *mem, int size) {
    int i;
    for (i = 0; i < size; i++) {
        mem[i].word = (char *)malloc(10);
        mem[i].index = i;
    }
}

void generate_story(memory_t *mem, int size) {
    int i, j;
    char word[10];
    srand(time(NULL));
    for (i = 0; i < size; i++) {
        word[0] = (char)('A' + rand() % 26);
        for (j = 1; j < 10; j++) {
            word[j] = (char)('A' + rand() % 26);
        }
        mem[i].word = word;
    }
}

int match_word(memory_t *mem, int index) {
    int i;
    for (i = 0; i < MEMORY_SIZE; i++) {
        if (mem[i].word[0] == mem[index].word[0]) {
            if (strcmp(mem[i].word, mem[index].word) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    memory_t mem[MEMORY_SIZE];
    int size = MEMORY_SIZE;
    init_memory(mem, size);
    generate_story(mem, size);
    int match = 0;
    for (int i = 0; i < size; i++) {
        if (match_word(mem, i)) {
            match++;
        }
    }
    printf("Matched %d words\n", match);
    return 0;
}