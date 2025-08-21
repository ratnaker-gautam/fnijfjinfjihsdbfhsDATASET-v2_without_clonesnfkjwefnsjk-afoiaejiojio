//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20
#define MAX_TEST_TIME 60

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int length;
} Word;

Word words[MAX_WORDS];
int numWords = 0;

void loadWords() {
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error: could not open word file.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH + 1];
    while (fgets(line, sizeof(line), file)!= NULL) {
        int length = strlen(line);
        if (length > 0 && line[length - 1] == '\n') {
            line[--length] = '\0';
        }
        if (length > MAX_WORD_LENGTH) {
            length = MAX_WORD_LENGTH;
        }
        strcpy(words[numWords].word, line);
        words[numWords].length = length;
        numWords++;
    }

    fclose(file);
}

int main() {
    srand(time(NULL));

    loadWords();

    int correctWords = 0;
    int wrongWords = 0;
    int numErrors = 0;
    int totalWords = numWords;
    int testTime = MAX_TEST_TIME;

    printf("Welcome to the Typing Speed Test!\n");
    printf("You will have %d seconds to type as many words as possible.\n", testTime);
    printf("Press ENTER to begin.\n");
    fflush(stdout);
    getchar();

    for (int i = 0; i < numWords; i++) {
        Word word = words[i];
        char input[MAX_WORD_LENGTH + 1];
        printf("%s ", word.word);
        fflush(stdout);

        int ch;
        int inputLength = 0;
        while ((ch = getchar())!= '\n' && inputLength < MAX_WORD_LENGTH) {
            if (isalpha(ch)) {
                input[inputLength++] = tolower(ch);
            }
        }
        input[inputLength] = '\0';

        if (strcmp(input, word.word) == 0) {
            correctWords++;
        } else {
            wrongWords++;
        }

        if (inputLength > 0 && input[inputLength - 1]!= '\n') {
            printf("\a");
        }
    }

    printf("\nTest complete.\n");
    printf("You typed %d words correctly and %d words incorrectly.\n", correctWords, wrongWords);
    printf("Your typing speed is %d words per minute.\n", (int) ((double) correctWords / testTime * 60));

    return 0;
}