//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a word
#define MAX_WORD_LEN 32

// Define the maximum number of words in a sentence
#define MAX_SENTENCE_LEN 128

// Define the maximum number of sentences in a paragraph
#define MAX_PARAGRAPH_LEN 1024

// Function to tokenize a string into an array of words
char **tokenize(char *str) {
  char **words = malloc(MAX_SENTENCE_LEN * sizeof(char *));
  int num_words = 0;

  char *word = strtok(str, " ");
  while (word != NULL) {
    words[num_words++] = word;
    word = strtok(NULL, " ");
  }

  return words;
}

// Function to parse a paragraph into an array of sentences
char ***parse_paragraph(char *paragraph) {
  char ***sentences = malloc(MAX_PARAGRAPH_LEN * sizeof(char **));
  int num_sentences = 0;

  char *sentence = strtok(paragraph, ".");
  while (sentence != NULL) {
    sentences[num_sentences++] = tokenize(sentence);
    sentence = strtok(NULL, ".");
  }

  return sentences;
}

// Function to print the result of the text processing
void print_result(char ***sentences, int num_sentences) {
  for (int i = 0; i < num_sentences; i++) {
    for (int j = 0; sentences[i][j] != NULL; j++) {
      printf("%s ", sentences[i][j]);
    }
    printf(".\n");
  }
}

int main() {
  // Define the input text
  char *text = "The world has been ravaged by nuclear war. The cities are in ruins, and the few survivors are struggling to survive. But even in the darkest of times, there is always hope. A small group of survivors has banded together to rebuild their lives. They have found a new home in the ruins of an old city, and they are determined to create a better future for themselves and their children.";

  // Tokenize the text into an array of sentences
  char ***sentences = parse_paragraph(text);

  // Print the result of the text processing
  print_result(sentences, 4);

  // Free the memory allocated for the sentences
  for (int i = 0; i < 4; i++) {
    free(sentences[i]);
  }
  free(sentences);

  return 0;
}