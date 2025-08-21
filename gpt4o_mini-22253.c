//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCES 1000
#define MAX_WORDS_PER_SENTENCE 100

typedef struct WordNode {
    char word[MAX_WORD_LENGTH];
    int count;
    struct WordNode* next;
} WordNode;

typedef struct SentenceNode {
    char sentence[512];
    int importance;
    struct SentenceNode* next;
} SentenceNode;

// Function prototypes
WordNode* addWord(WordNode* head, const char* word);
void freeWords(WordNode* head);
SentenceNode* addSentence(SentenceNode* head, const char* sentence, int importance);
void freeSentences(SentenceNode* head);
void summarizeText(const char* filename);
int getWordFrequency(WordNode* head, const char *word);
void convertToLower(char *str);
void printSummary(SentenceNode* head, int numSentences);

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: %s <text_file>\n", argv[0]);
        return 1;
    }

    summarizeText(argv[1]);
    return 0;
}

void summarizeText(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char line[512];
    WordNode* wordList = NULL;
    SentenceNode* sentenceList = NULL;
    char* sentences[MAX_SENTENCES];
    int sentenceCount = 0;

    // Read the file line by line
    while (fgets(line, sizeof(line), file)) {
        char* token = strtok(line, ".!?");
        while (token) {
            // Remove leading/trailing whitespace
            char* trimmedSentence = strtok(token, " ");
            if (trimmedSentence) {
                sentenceList = addSentence(sentenceList, trimmedSentence, 0);
                sentences[sentenceCount++] = strdup(trimmedSentence);
            }

            // Tokenize and count words
            char* word = strtok(token, " ");
            while (word) {
                if (strlen(word) > 0) {
                    convertToLower(word);
                    wordList = addWord(wordList, word);
                }
                word = strtok(NULL, " ");
            }
            token = strtok(NULL, ".!?");
        }
    }
    fclose(file);

    // Calculate sentence importance
    for (int i = 0; i < sentenceCount; i++) {
        char* sentenceWords = strtok(sentences[i], " ");
        while (sentenceWords) {
            int freq = getWordFrequency(wordList, sentenceWords);
            sentenceList = addSentence(sentenceList, sentences[i], freq);
            sentenceWords = strtok(NULL, " ");
        }
    }

    printSummary(sentenceList, sentenceCount);

    // Free allocated memory
    freeWords(wordList);
    freeSentences(sentenceList);
    for (int i = 0; i < sentenceCount; i++) {
        free(sentences[i]);
    }
}

WordNode* addWord(WordNode* head, const char* word) {
    WordNode* current = head;
    while (current) {
        if (strcmp(current->word, word) == 0) {
            current->count++;
            return head;
        }
        current = current->next;
    }
    WordNode* newNode = (WordNode*)malloc(sizeof(WordNode));
    strcpy(newNode->word, word);
    newNode->count = 1;
    newNode->next = head;
    return newNode;
}

int getWordFrequency(WordNode* head, const char *word) {
    WordNode* current = head;
    while (current) {
        if (strcmp(current->word, word) == 0)
            return current->count;
        current = current->next;
    }
    return 0;
}

SentenceNode* addSentence(SentenceNode* head, const char* sentence, int importance) {
    SentenceNode* newNode = (SentenceNode*)malloc(sizeof(SentenceNode));
    strcpy(newNode->sentence, sentence);
    newNode->importance = importance;
    newNode->next = head;
    return newNode;
}

void freeWords(WordNode* head) {
    WordNode* current;
    while (head) {
        current = head;
        head = head->next;
        free(current);
    }
}

void freeSentences(SentenceNode* head) {
    SentenceNode* current;
    while (head) {
        current = head;
        head = head->next;
        free(current);
    }
}

void convertToLower(char *str) {
    for (char *p = str; *p; ++p) *p = tolower(*p);
}

void printSummary(SentenceNode* head, int numSentences) {
    printf("Summary:\n");
    SentenceNode* current = head;
    while (current) {
        printf("Sentence: %s, Importance: %d\n", current->sentence, current->importance);
        current = current->next;
    }
}