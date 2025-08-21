//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000
#define WORD_SIZE 50

char *words[SIZE];
int index = 0;
char input[WORD_SIZE];
char key[WORD_SIZE];

void generate_words(void) {
    FILE *file;
    char line[1024];

    file = fopen("unusual_words.txt", "r");
    if (file == NULL) {
        printf("Could not open file\n");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        size_t len = strlen(line);
        size_t i;

        for (i = 0; i < len; i++) {
            if (line[i] == '\n') {
                line[i] = '\0';
                break;
            }
        }

        words[index++] = strdup(line);
    }

    fclose(file);
}

void print_random_word(void) {
    int i = rand() % index;
    printf("%s\n", words[i]);
    strcpy(key, words[i]);
}

int main(void) {
    int i, j;
    clock_t start, end;
    double elapsed_time;

    srand(time(NULL));

    generate_words();

    start = clock();

    for (i = 0; i < 10; i++) {
        print_random_word();
        fgets(input, sizeof(input), stdin);

        for (j = 0; j < WORD_SIZE && input[j] != '\n'; j++) {
            if (input[j] != key[j]) {
                printf("Incorrect character at position %d\n", j);
                break;
            }
        }

        if (input[j] == '\n') {
            printf("Correct!\n");
        }
    }

    end = clock();
    elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Time taken: %.6f seconds\n", elapsed_time);

    return EXIT_SUCCESS;
}