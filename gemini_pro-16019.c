//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100

typedef struct {
    char word[21];
    int length;
} Word;

Word words[MAX_WORDS];

int main() {
    srand(time(NULL));

    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        int length = rand() % 20 + 1;
        int j;
        for (j = 0; j < length; j++) {
            words[i].word[j] = 'a' + rand() % 26;
        }
        words[i].word[length] = '\0';
        words[i].length = length;
    }

    int start = time(NULL);
    int words_typed = 0;
    int characters_typed = 0;
    char buffer[1024];

    while (1) {
        printf("Type the following word: %s\n", words[words_typed].word);
        scanf("%s", buffer);

        if (strcmp(buffer, words[words_typed].word) == 0) {
            words_typed++;
            characters_typed += words[words_typed].length;
            printf("Correct! You have typed %d words and %d characters so far.\n", words_typed, characters_typed);
        } else {
            printf("Incorrect! You have typed %d words and %d characters so far.\n", words_typed, characters_typed);
        }

        if (words_typed == MAX_WORDS) {
            break;
        }
    }

    int end = time(NULL);
    int time_taken = end - start;

    printf("You have typed %d words and %d characters in %d seconds.\n", words_typed, characters_typed, time_taken);
    printf("Your typing speed is %.2f words per minute.\n", (float)words_typed / time_taken * 60);

    return 0;
}