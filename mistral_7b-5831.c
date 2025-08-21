//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LINE_LENGTH 51
#define WORDS_PER_LINE 7
#define MAX_KEYWORDS 10
#define MIN_SYLLABLES 5
#define MAX_SYLLABLES 17
#define HAIKU_LINES 3

const char *keywords[MAX_KEYWORDS] = {
    "cherry blossoms",
    "moonlight",
    "autumn leaves",
    "butterflies",
    "raindrops",
    "mountains",
    "sunset",
    "ocean waves",
    "butterfly dance",
    "starry night"
};

int getRandomNumber(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int countSyllables(const char *word) {
    int syllables = 0;
    int lastWasVowel = 0;

    for (int i = 0; word[i] != '\0'; i++) {
        if (word[i] == 'a' || word[i] == 'e' || word[i] == 'i' || word[i] == 'o' || word[i] == 'u') {
            syllables++;
            lastWasVowel = 1;
        } else {
            if (lastWasVowel) {
                syllables++;
                lastWasVowel = 0;
            }
        }
    }

    return syllables;
}

int main() {
    srand(time(NULL));

    printf("Generating a graceful Haiku poem...\n");

    for (int lineNumber = 0; lineNumber < HAIKU_LINES; lineNumber++) {
        int lineSize = (lineNumber == 0) ? LINE_LENGTH : LINE_LENGTH - 2;
        int wordsInLine = (lineNumber == 0) ? WORDS_PER_LINE : (LINE_LENGTH - 2) / (3 * 2 + 1);

        printf("Line %d:\n", lineNumber + 1);

        for (int i = 0; i < wordsInLine; i++) {
            int wordLength = getRandomNumber(MIN_SYLLABLES, MAX_SYLLABLES);
            int keywordIndex = getRandomNumber(0, MAX_KEYWORDS - 1);
            const char *word = keywords[keywordIndex];

            while (countSyllables(word) > wordLength) {
                keywordIndex = getRandomNumber(0, MAX_KEYWORDS - 1);
                word = keywords[keywordIndex];
            }

            printf("%s ", word);
        }

        printf("\n");
    }

    printf("Your graceful Haiku poem is generated!\n");

    return 0;
}