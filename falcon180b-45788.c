//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 10
#define MAX_LINE_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
    WordCount words[MAX_WORD_COUNT];
} Sentence;

int read_sentence(Sentence *sentence)
{
    char ch;
    int length = 0;
    int word_count = 0;
    int i;

    while ((ch = fgetc(stdin))!= EOF) {
        if (isspace(ch)) {
            if (length > 0) {
                sentence->words[word_count].word[length] = '\0';
                sentence->words[word_count].count = length;
                length = 0;
                word_count++;
            }
        } else if (length >= MAX_WORD_LENGTH) {
            fprintf(stderr, "Error: Word is too long.\n");
            exit(1);
        } else {
            sentence->sentence[length++] = ch;
        }
    }

    if (length > 0) {
        sentence->words[word_count].word[length] = '\0';
        sentence->words[word_count].count = length;
        word_count++;
    }

    sentence->length = length;
    return word_count;
}

int main()
{
    Sentence sentence;
    int word_count;

    printf("Enter a sentence: ");
    word_count = read_sentence(&sentence);

    printf("The sentence has %d words:\n", word_count);
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", sentence.words[i].word, sentence.words[i].count);
    }

    return 0;
}