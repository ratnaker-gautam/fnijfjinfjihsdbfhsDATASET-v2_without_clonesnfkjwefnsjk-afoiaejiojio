//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX_WORDS 10000
#define WORD_LENGTH 50
#define FILENAME_LENGTH 100
#define BUFFER_SIZE 1024

typedef struct Word {
 char word[WORD_LENGTH];
 int count;
} Word;

int main(int argc, char *argv[]) {
 if (argc != 3) {
 printf("Usage: %s <word> <filename>\n", argv[0]);
 return 1;
 }

 Word words[MAX_WORDS];
 int num_words = 0;
 char buffer[BUFFER_SIZE];
 FILE *file;
 char *word;
 int position, length;

 if ((file = fopen(argv[2], "r")) == NULL) {
 perror("Error opening file");
 return 1;
 }

 while (fgets(buffer, BUFFER_SIZE, file) != NULL) {
 for (word = strtok(buffer, " .,\n"); word != NULL; word = strtok(NULL, " .,\n")) {
 for (position = 0; position < num_words; position++) {
 if (strcasecmp(words[position].word, word) == 0) {
 words[position].count++;
 goto next_word;
 }
 }

 length = strlen(word);
 if (num_words >= MAX_WORDS) {
 printf("Error: too many words in file\n");
 fclose(file);
 return 1;
 }

 word[length] = '\0';
 strcpy(words[num_words].word, word);
 words[num_words++].count = 1;
 }
 }

 fclose(file);

 printf("Word '%s' occurs %d times in the file '%s'\n", argv[1], words[0].count, argv[2]);
 for (int i = 1; i < num_words; i++) {
 if (strcmp(words[i].word, argv[1]) == 0) {
 printf("Your word was also found %d times\n", words[i].count);
 }
 }

 return 0;

next_word:;
}