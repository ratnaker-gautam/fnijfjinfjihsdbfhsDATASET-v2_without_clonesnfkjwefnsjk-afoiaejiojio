//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <limits.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define MAX_TOKENS 1000
#define MAX_WORDS 10000
#define MAX_SENTENCES 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Word words[MAX_WORDS];
    int numWords;
} Text;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int numSentences;
} Corpus;

void initCorpus(Corpus* corpus) {
    corpus->numSentences = 0;
}

void addSentence(Corpus* corpus, Sentence* sentence) {
    if (corpus->numSentences >= MAX_SENTENCES) {
        printf("Error: Too many sentences.\n");
        exit(1);
    }
    corpus->sentences[corpus->numSentences++] = *sentence;
}

void initText(Text* text) {
    text->numWords = 0;
}

void addWord(Text* text, Word* word) {
    if (text->numWords >= MAX_WORDS) {
        printf("Error: Too many words.\n");
        exit(1);
    }
    text->words[text->numWords++] = *word;
}

int compareWords(const void* a, const void* b) {
    const Word* wordA = a;
    const Word* wordB = b;
    return strcmp(wordA->word, wordB->word);
}

void printWords(const Word* words, int numWords) {
    qsort(words, numWords, sizeof(Word), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char** argv) {
    srand(time(NULL));
    Corpus corpus;
    initCorpus(&corpus);
    Text text;
    initText(&text);

    char buffer[MAX_SENTENCE_LENGTH];
    while (fgets(buffer, sizeof(buffer), stdin)!= NULL) {
        Sentence sentence;
        sentence.length = strlen(buffer);
        if (sentence.length > MAX_SENTENCE_LENGTH) {
            printf("Error: Sentence too long.\n");
            continue;
        }
        strcpy(sentence.sentence, buffer);
        addSentence(&corpus, &sentence);

        char* token = strtok(buffer, ",.?!;:");
        while (token!= NULL) {
            Word word;
            strcpy(word.word, token);
            word.count = 1;
            addWord(&text, &word);
            token = strtok(NULL, ",.?!;:");
        }
    }

    for (int i = 0; i < corpus.numSentences; i++) {
        Sentence* sentence = &corpus.sentences[i];
        for (int j = 0; j < sentence->length; j++) {
            char c = tolower(sentence->sentence[j]);
            if (c >= 'a' && c <= 'z') {
                text.words[text.numWords - 1].count++;
            }
        }
    }

    printWords(text.words, text.numWords);

    return 0;
}