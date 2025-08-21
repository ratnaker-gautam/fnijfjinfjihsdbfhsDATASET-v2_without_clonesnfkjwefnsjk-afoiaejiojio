//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

typedef struct {
    char *english;
    char *alien;
} translation_t;

translation_t dictionary[] = {
    {"hello", "kjhfds"},
    {"world", "poiuyt"},
    {"how", "asdfg"},
    {"are", "qwerty"},
    {"you", "zxcvb"},
    {NULL, NULL}
};

void translate_sentence(char *sentence) {
    char *word = strtok(sentence, " ");
    while (word!= NULL) {
        translation_t *translation = dictionary;
        while (translation->english!= NULL) {
            if (strcmp(word, translation->english) == 0) {
                printf("%s ", translation->alien);
                break;
            }
            translation++;
        }
        if (translation->english == NULL) {
            printf("UNKNOWN WORD: %s ", word);
        }
        word = strtok(NULL, " ");
    }
    printf("\n");
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence to translate:\n");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    translate_sentence(sentence);

    return 0;
}