//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct {
 char word[WORD_LENGTH];
 int count;
} Word;

int main() {
 printf("\n*********************************\n");
 printf("* Welcome to the Word Frequency *\n");
 printf("* Counter, where happiness abounds!*\n");
 printf("*********************************\n\n");

 Word words[MAX_WORDS];
 int num_words = 0;

 char line[100];

 while (fgets(line, sizeof(line), stdin) != NULL) {
 char word[WORD_LENGTH];
 int i;

 for (i = 0; i < strlen(line) && isspace(line[i]); i++); // skip whitespace

 strncpy(word, &line[i], WORD_LENGTH); // copy word to local array
 word[WORD_LENGTH - 1] = '\0'; // null terminate

 // binary search for word in array
 int left = 0;
 int right = num_words - 1;
 int mid;

 while (left <= right) {
 mid = (left + right) / 2;
 if (strcmp(words[mid].word, word) < 0)
 left = mid + 1;
 else if (strcmp(words[mid].word, word) > 0)
 right = mid - 1;
 else { // word found, increment count and exit loop
 words[mid].count++;
 break;
 }
 }

 // word not found, add new entry
 if (left > right) {
 if (num_words >= MAX_WORDS) {
 printf("\nMaximum number of words reached!\n");
 return 1;
 }
 strcpy(words[num_words].word, word);
 words[num_words].count = 1;
 num_words++;
 }
 }

 // print out results
 printf("\nWord frequencies:\n");
 for (int i = 0; i < num_words; i++) {
 printf("%s : %d\n", words[i].word, words[i].count);
 }

 return 0;
}