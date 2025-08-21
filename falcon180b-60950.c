//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

void loadWords(Word words[], int numWords) {
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open words.txt\n");
        exit(1);
    }

    int i = 0;
    while (fscanf(file, "%s", words[i].word)!= EOF) {
        words[i].length = strlen(words[i].word);
        i++;
        if (i >= numWords) {
            break;
        }
    }

    fclose(file);
}

int main() {
    int numWords;
    printf("How many words do you want to type? ");
    scanf("%d", &numWords);

    Word words[numWords];
    loadWords(words, numWords);

    int correctWords = 0;
    int totalWords = 0;
    int totalChars = 0;

    time_t startTime, endTime;
    time(&startTime);

    for (int i = 0; i < numWords; i++) {
        printf("Type the word '%s': ", words[i].word);
        char input[MAX_WORD_LENGTH];
        fgets(input, MAX_WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove newline character

        if (strcmp(input, words[i].word) == 0) {
            correctWords++;
        }

        totalWords++;
        totalChars += strlen(input);
    }

    time(&endTime);
    double elapsedTime = difftime(endTime, startTime);

    printf("You typed %d words correctly out of %d words.\n", correctWords, totalWords);
    printf("Your typing speed is %.2f words per minute.\n", (totalWords / (elapsedTime / 60)));
    printf("Your accuracy is %.2f%%\n", ((float)correctWords / totalWords) * 100);
    printf("Your typing speed is %.2f characters per minute.\n", (totalChars / (elapsedTime / 60)));

    return 0;
}