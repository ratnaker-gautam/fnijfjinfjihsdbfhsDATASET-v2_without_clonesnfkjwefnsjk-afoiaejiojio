//Falcon-180B DATASET v1.0 Category: Text processing ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

// Struct to store a single word
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

// Function to compare two words
int compareWords(const void* a, const void* b) {
    const Word* wordA = (const Word*)a;
    const Word* wordB = (const Word*)b;
    return strcmp(wordA->word, wordB->word);
}

// Function to read a file and store its words in an array of structs
int readFile(const char* filename, Word words[]) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error reading file %s\n", filename);
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int index = 0;
            // Check if the word already exists in the array
            while (index < MAX_WORDS && words[index].word[0]!= '\0') {
                if (strcmp(word, words[index].word) == 0) {
                    // Word already exists, increment its count
                    words[index].count++;
                    break;
                }
                index++;
            }
            // Word does not exist, add it to the array
            if (index == MAX_WORDS || strcmp(word, words[index].word)!= 0) {
                strncpy(words[index].word, word, MAX_WORD_LENGTH - 1);
                words[index].word[MAX_WORD_LENGTH - 1] = '\0';
                words[index].count = 1;
                index++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
    return 0;
}

// Function to print the word count in descending order
void printWordCount(Word words[], int numWords) {
    qsort(words, numWords, sizeof(Word), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    Word words[MAX_WORDS];
    int numWords = 0;

    // Read the file and store its words in an array of structs
    if (readFile("input.txt", words)!= 0) {
        return 1;
    }

    // Print the word count in descending order
    printWordCount(words, numWords);

    return 0;
}