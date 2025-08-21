//MISTRAL-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <ctype.h>

#define MAX_LINE 256
#define MAX_WORDS 10
#define RANDOM_SEED 1337

typedef struct {
    char word[MAX_WORDS][MAX_LINE];
    int count;
} word_list;

void generate_random_number(int *num) {
    long seed = RANDOM_SEED;
    *num = rand() % 10 + 1;
    srand(seed + *num);
}

void read_input(word_list *list) {
    char line[MAX_LINE];
    char *token;
    int i = 0;

    while (fgets(line, MAX_LINE, stdin)) {
        token = strtok(line, " ,.\t\n");
        while (token != NULL) {
            strcpy(list->word[i], token);
            i++;
            if (i == MAX_WORDS) break;
            token = strtok(NULL, " ,.\t\n");
        }
        list->count = i;
        i = 0;
    }
}

void print_poem(word_list list) {
    int i, j, k;
    int num1, num2;

    generate_random_number(&num1);
    generate_random_number(&num2);

    printf("\nPoem #%d:\n", getpid());
    for (i = 0; i < list.count; i++) {
        printf("%s ", list.word[num1 % list.count][i]);
        if ((i + 1) % 5 == 0) {
            printf("\n");
            for (j = 0; j < list.count; j++) {
                if (strstr(list.word[j], list.word[num2 % list.count]) != NULL) {
                    printf("%s ", list.word[j][i]);
                    break;
                }
            }
            printf("\n");
        }
    }
    printf("\n");
}

int main() {
    word_list list;

    read_input(&list);
    print_poem(list);

    return 0;
}