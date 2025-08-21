//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

struct word {
    char text[MAX_WORD_LEN];
    int len;
};

void init_words(struct word *words) {
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error: could not open words.txt\n");
        exit(1);
    }

    char line[MAX_WORD_LEN];
    int num_words = 0;
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, " ");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: too many words in words.txt\n");
                exit(1);
            }
            strncpy(words[num_words].text, word, MAX_WORD_LEN);
            words[num_words].len = strlen(word);
            num_words++;
            word = strtok(NULL, " ");
        }
    }
    fclose(file);
}

int main() {
    struct word words[MAX_WORDS];
    init_words(words);

    int num_words = rand() % MAX_WORDS;
    for (int i = 0; i < num_words; i++) {
        int index = rand() % MAX_WORDS;
        printf("%s ", words[index].text);
    }
    printf("\n");

    clock_t start = clock();
    char input[MAX_WORD_LEN];
    int len = 0;
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        if (input[0] == '\n') {
            break;
        }
        int correct = 0;
        for (int i = 0; i < num_words; i++) {
            if (strcmp(input, words[i].text) == 0) {
                correct++;
                break;
            }
        }
        if (correct == 0) {
            printf("Incorrect\n");
        } else {
            printf("Correct\n");
        }
        len += strlen(input);
    }
    clock_t end = clock();
    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;

    printf("You typed %d characters in %.2f seconds.\n", len, elapsed);

    return 0;
}