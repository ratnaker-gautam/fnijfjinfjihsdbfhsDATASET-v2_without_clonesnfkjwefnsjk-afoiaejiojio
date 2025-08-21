//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <string.h>

#define MAX_WORD_LENGTH 1000
#define MAX_NUM_WORDS 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

Word words[MAX_NUM_WORDS];
int num_words;

void load_words(char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error loading words file\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, sizeof(line), file)!= NULL) {
        int i = 0;
        while (isspace(line[i])) {
            i++;
        }
        int j = 0;
        while (!isspace(line[i]) && j < MAX_WORD_LENGTH - 1) {
            words[num_words].word[j++] = tolower(line[i++]);
        }
        words[num_words].word[j] = '\0';
        words[num_words].length = j;
        num_words++;
    }

    fclose(file);
}

void generate_random_word() {
    int index = rand() % num_words;
    strcpy(words[index].word, words[index].word + 1);
}

int main() {
    srand(time(NULL));
    load_words("words.txt");
    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be typing %d words.\n", num_words);

    int correct = 0;
    int incorrect = 0;
    int total = 0;
    int start_time = clock();

    for (int i = 0; i < num_words; i++) {
        printf("Word %d: ", i+1);
        fflush(stdout);
        char input[MAX_WORD_LENGTH];
        fgets(input, sizeof(input), stdin);
        int len = strlen(input);
        if (len > words[i].length) {
            len = words[i].length;
        }
        if (strncmp(input, words[i].word, len) == 0) {
            correct++;
        } else {
            incorrect++;
        }
        total++;
        generate_random_word();
    }

    int end_time = clock();
    int elapsed_time = end_time - start_time;

    printf("\nTest complete!\n");
    printf("You typed %d words correctly and %d words incorrectly.\n", correct, incorrect);
    printf("Your typing speed is %d words per minute.\n", (total * 60) / elapsed_time);

    return 0;
}