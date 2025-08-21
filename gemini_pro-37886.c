//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of words in a sentence
#define MAX_WORDS 100

// Define the maximum number of characters in a word
#define MAX_WORD_LENGTH 20

// Get the number of words in a sentence
int getNumberOfWords(char *sentence) {
  int count = 0;
  int i = 0;
  while (sentence[i] != '\0') {
    if (sentence[i] == ' ') {
      count++;
    }
    i++;
  }
  return count + 1;
}

// Get the length of a word
int getWordLength(char *word) {
  int length = 0;
  while (word[length] != '\0') {
    length++;
  }
  return length;
}

// Get the words in a sentence
char **getWords(char *sentence) {
  int numWords = getNumberOfWords(sentence);
  char **words = malloc(sizeof(char *) * numWords);
  int i = 0;
  int j = 0;
  char *word = malloc(sizeof(char) * MAX_WORD_LENGTH);
  while (sentence[i] != '\0') {
    if (sentence[i] != ' ') {
      word[j] = sentence[i];
      j++;
    } else {
      word[j] = '\0';
      words[i] = malloc(sizeof(char) * strlen(word));
      strcpy(words[i], word);
      i++;
      j = 0;
    }
    i++;
  }
  words[i] = malloc(sizeof(char) * strlen(word));
  strcpy(words[i], word);
  return words;
}

// Summarize a sentence
char *summarizeSentence(char *sentence) {
  int numWords = getNumberOfWords(sentence);
  if (numWords <= 5) {
    return sentence;
  }
  char **words = getWords(sentence);
  char *summary = malloc(sizeof(char) * MAX_WORD_LENGTH * 5);
  strcpy(summary, words[0]);
  strcat(summary, " ");
  strcat(summary, words[1]);
  strcat(summary, " ");
  strcat(summary, words[numWords / 2]);
  strcat(summary, " ");
  strcat(summary, words[numWords - 1]);
  return summary;
}

int main() {
  char *sentence = "This is a sentence that I want to summarize.";
  char *summary = summarizeSentence(sentence);
  printf("%s\n", summary);
  return 0;
}