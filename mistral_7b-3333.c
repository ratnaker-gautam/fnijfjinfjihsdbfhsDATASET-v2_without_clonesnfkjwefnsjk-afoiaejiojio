//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CHAR 256
#define MAX_WORDS 100
#define MAX_LENGTH 50

typedef struct {
    char word[MAX_LENGTH];
    int length;
} Word;

Word words[MAX_WORDS];

void generate_words() {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        words[i].length = rand() % MAX_LENGTH + 1;
        int j;

        for (j = 0; j < words[i].length; j++) {
            words[i].word[j] = 'a' + (rand() % 26);
        }

        words[i].word[words[i].length] = '\0';
    }
}

void print_words() {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        printf("%s\n", words[i].word);
    }
}

void test(Word* words, int num_words) {
    int i, j;
    char input[MAX_LENGTH];
    clock_t start, end;

    start = clock();

    for (i = 0; i < num_words; i++) {
        scanf("%s", input);

        for (j = 0; j < num_words && strcmp(input, words[j].word) != 0; j++);

        if (j == num_words) {
            printf("Incorrect: %s\n", input);
            break;
        }
    }

    end = clock();

    printf("Correct typing speed: %f words per minute\n", (num_words * 60) / (end - start));
}

int main() {
    int num_words;
    srand(time(NULL));

    generate_words();

    printf("Press enter to start the test. Type each word exactly as it is shown.\n");
    getchar();

    printf("Ready? Type 'quit' to exit.\n");

    scanf("%d", &num_words);

    if (num_words > MAX_WORDS) {
        printf("Error: maximum number of words exceeded.\n");
        return 1;
    }

    test(words, num_words);

    return 0;
}