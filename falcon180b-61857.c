//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

int is_word_char(char c)
{
    return (isalnum(c) || c == '\'' || c == '-');
}

int count_words(char* sentence)
{
    int count = 0;
    char* word = strtok(sentence, ",.?!;:");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, ",.?!;:");
    }
    return count;
}

int count_sentences(char* text)
{
    int count = 0;
    char* sentence = strtok(text, ".?!;");
    while (sentence!= NULL) {
        count++;
        sentence = strtok(NULL, ".?!;");
    }
    return count;
}

int main()
{
    setlocale(LC_ALL, "en_US.UTF-8");

    printf("Enter a post-apocalyptic text:\n");
    char text[MAX_SENTENCE_LENGTH];
    fgets(text, MAX_SENTENCE_LENGTH, stdin);

    int word_count = 0;
    int sentence_count = 0;
    char* sentence = strtok(text, ".?!;");
    while (sentence!= NULL) {
        int word_count_in_sentence = count_words(sentence);
        word_count += word_count_in_sentence;
        sentence_count++;
        sentence = strtok(NULL, ".?!;");
    }

    printf("Total words: %d\n", word_count);
    printf("Total sentences: %d\n", sentence_count);

    return 0;
}