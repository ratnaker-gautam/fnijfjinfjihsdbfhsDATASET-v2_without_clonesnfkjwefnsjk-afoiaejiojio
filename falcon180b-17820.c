//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 100
#define WORD_LENGTH_MIN 4
#define WORD_LENGTH_MAX 12

char *words[MAX_WORDS];
int num_words;

void generate_words(void) {
    FILE *file;
    char line[100];
    int i = 0;

    file = fopen("romeo_and_juliet.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        int len = strlen(line);
        if (len >= WORD_LENGTH_MIN && len <= WORD_LENGTH_MAX) {
            words[i] = strdup(line);
            i++;
            if (i >= MAX_WORDS) {
                break;
            }
        }
    }

    fclose(file);
    num_words = i;
}

void type_test(void) {
    int i, j, k, correct = 0;
    char input[100];
    int input_len;
    int word_len;
    int start_time, end_time;

    srand(time(NULL));
    for (i = 0; i < num_words; i++) {
        word_len = strlen(words[i]);
        input_len = rand() % (word_len + 1) + 1;
        strncpy(input, words[i], input_len);
        input[input_len] = '\0';

        start_time = clock();
        printf("Type the following word:\n%s\n", input);
        fflush(stdout);

        fgets(input, sizeof(input), stdin);
        input_len = strlen(input);

        end_time = clock();

        if (input_len == word_len) {
            for (j = 0; j < word_len; j++) {
                if (tolower(input[j])!= tolower(words[i][j])) {
                    break;
                }
            }

            if (j == word_len) {
                correct++;
            }
        }
    }

    printf("You typed %d out of %d words correctly.\n", correct, num_words);
    printf("Your typing speed is %d words per minute.\n", (int)((double)correct / (double)(end_time - start_time) * CLOCKS_PER_SEC / 60));
}

int main(void) {
    generate_words();
    type_test();

    return 0;
}