//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100

typedef struct {
    char word[50];
    int length;
} Word;

Word words[MAX_WORDS];

void generateWords() {
    FILE *file;
    char line[100];
    int count = 0;
    file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }
    while (fgets(line, sizeof(line), file)!= NULL) {
        strcpy(words[count].word, line);
        words[count].length = strlen(line);
        count++;
    }
    fclose(file);
}

void printWords() {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        printf("%s (%d)\n", words[i].word, words[i].length);
    }
}

int main() {
    int i, j, k, c, correct = 0, incorrect = 0, total = 0, score = 0;
    char input[50];
    time_t start, end;
    double time_taken;
    srand(time(NULL));

    generateWords();
    printWords();

    printf("\nEnter the number of words to type:\n");
    scanf("%d", &k);

    start = clock();
    for (i = 0; i < k; i++) {
        j = rand() % MAX_WORDS;
        printf("Type '%s': ", words[j].word);
        c = getchar();
        while (c!= '\n') {
            input[total++] = c;
            c = getchar();
        }
        input[total] = '\0';
        total = 0;
        if (strcmp(input, words[j].word) == 0) {
            correct++;
        } else {
            incorrect++;
        }
        total = 0;
    }
    end = clock();
    time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\nTotal words typed: %d\n", k);
    printf("Correct words: %d\n", correct);
    printf("Incorrect words: %d\n", incorrect);
    printf("Score: %.2f\n", (correct * 100.0 / k));
    printf("Time taken: %.2f seconds\n", time_taken);

    return 0;
}