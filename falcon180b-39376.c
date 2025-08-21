//Falcon-180B DATASET v1.0 Category: Data mining ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
   char word[MAX_WORD_LENGTH];
   int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
   const WordFrequency *wordA = a;
   const WordFrequency *wordB = b;
   return strcmp(wordA->word, wordB->word);
}

int main() {
   char inputText[1000000];
   char word[MAX_WORD_LENGTH];
   char *token;
   int wordCount = 0;
   WordFrequency wordFrequencies[MAX_WORDS];
   int i;

   // Read input text
   printf("Enter the text to analyze: ");
   fgets(inputText, sizeof(inputText), stdin);
   inputText[strcspn(inputText, "\n")] = '\0';

   // Tokenize input text
   token = strtok(inputText, ",.?!;:");
   while (token!= NULL) {
      strcpy(word, token);
      if (wordCount >= MAX_WORDS) {
         printf("Error: too many unique words.\n");
         exit(1);
      }
      for (i = 0; i < wordCount; i++) {
         if (strcmp(wordFrequencies[i].word, word) == 0) {
            // Word already exists, increment frequency count
            wordFrequencies[i].count++;
            break;
         }
      }
      if (i == wordCount) {
         // New word, add to array
         strcpy(wordFrequencies[wordCount].word, word);
         wordFrequencies[wordCount].count = 1;
         wordCount++;
      }
      token = strtok(NULL, ",.?!;:");
   }

   // Sort words by frequency count
   qsort(wordFrequencies, wordCount, sizeof(WordFrequency), compareWords);

   // Print word frequencies
   printf("Word frequencies:\n");
   for (i = 0; i < wordCount; i++) {
      printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
   }

   return 0;
}