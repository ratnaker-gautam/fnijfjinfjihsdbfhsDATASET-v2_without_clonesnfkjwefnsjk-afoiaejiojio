//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a sentence
#define MAX_SENTENCE_LENGTH 100

// Define the maximum number of sentences in a text
#define MAX_SENTENCES 100

// Define the maximum number of words in a sentence
#define MAX_WORDS_PER_SENTENCE 10

// Define the maximum length of a word
#define MAX_WORD_LENGTH 20

// Define the structure of a word
typedef struct {
  char word[MAX_WORD_LENGTH];
  int frequency;
} Word;

// Define the structure of a sentence
typedef struct {
  char sentence[MAX_SENTENCE_LENGTH];
  int word_count;
  Word words[MAX_WORDS_PER_SENTENCE];
} Sentence;

// Define the structure of a text
typedef struct {
  Sentence sentences[MAX_SENTENCES];
  int sentence_count;
} Text;

// Function to read a text from a file
Text read_text(char *filename) {
  // Open the file
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("Error opening file");
    exit(1);
  }

  // Read the text
  Text text;
  text.sentence_count = 0;
  while (fgets(text.sentences[text.sentence_count].sentence, MAX_SENTENCE_LENGTH, fp) != NULL) {
    // Remove the newline character from the sentence
    text.sentences[text.sentence_count].sentence[strlen(text.sentences[text.sentence_count].sentence) - 1] = '\0';

    // Split the sentence into words
    char *word = strtok(text.sentences[text.sentence_count].sentence, " ");
    text.sentences[text.sentence_count].word_count = 0;
    while (word != NULL) {
      strcpy(text.sentences[text.sentence_count].words[text.sentences[text.sentence_count].word_count].word, word);
      text.sentences[text.sentence_count].words[text.sentences[text.sentence_count].word_count].frequency = 1;
      word = strtok(NULL, " ");
      text.sentences[text.sentence_count].word_count++;
    }

    // Increment the sentence count
    text.sentence_count++;
  }

  // Close the file
  fclose(fp);

  // Return the text
  return text;
}

// Function to summarize a text
Text summarize_text(Text text) {
  // Create a new text to store the summary
  Text summary;
  summary.sentence_count = 0;

  // Iterate over the sentences in the text
  for (int i = 0; i < text.sentence_count; i++) {
    // Iterate over the words in the sentence
    for (int j = 0; j < text.sentences[i].word_count; j++) {
      // Check if the word is already in the summary
      int found = 0;
      for (int k = 0; k < summary.sentence_count; k++) {
        for (int l = 0; l < summary.sentences[k].word_count; l++) {
          if (strcmp(text.sentences[i].words[j].word, summary.sentences[k].words[l].word) == 0) {
            // The word is already in the summary, so increment its frequency
            summary.sentences[k].words[l].frequency++;
            found = 1;
            break;
          }
        }
      }

      // If the word is not already in the summary, add it to the summary
      if (!found) {
        strcpy(summary.sentences[summary.sentence_count].words[summary.sentences[summary.sentence_count].word_count].word, text.sentences[i].words[j].word);
        summary.sentences[summary.sentence_count].words[summary.sentences[summary.sentence_count].word_count].frequency = 1;
        summary.sentences[summary.sentence_count].word_count++;
      }
    }

    // Add the sentence to the summary
    strcpy(summary.sentences[summary.sentence_count].sentence, text.sentences[i].sentence);
    summary.sentence_count++;
  }

  // Return the summary
  return summary;
}

// Function to print a text
void print_text(Text text) {
  // Iterate over the sentences in the text
  for (int i = 0; i < text.sentence_count; i++) {
    // Print the sentence
    printf("%s\n", text.sentences[i].sentence);
  }
}

// Main function
int main() {
  // Read the text from a file
  Text text = read_text("text.txt");

  // Summarize the text
  Text summary = summarize_text(text);

  // Print the summary
  print_text(summary);

  return 0;
}