//Code Llama-13B DATASET v1.0 Category: Text Summarizer ; Style: immersive
// Immersive C Text Summarizer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCES 100
#define MAX_WORD_LENGTH 100

// Structure to represent a sentence
typedef struct {
  char words[MAX_WORD_LENGTH];
  int length;
} Sentence;

// Function to summarize text
void summarize(char *text) {
  // Split text into sentences
  Sentence sentences[MAX_SENTENCES];
  int num_sentences = 0;
  char *current_sentence = strtok(text, ".");
  while (current_sentence != NULL) {
    strcpy(sentences[num_sentences].words, current_sentence);
    sentences[num_sentences].length = strlen(current_sentence);
    num_sentences++;
    current_sentence = strtok(NULL, ".");
  }

  // Calculate the frequency of each word
  int word_frequency[MAX_WORD_LENGTH];
  for (int i = 0; i < MAX_WORD_LENGTH; i++) {
    word_frequency[i] = 0;
  }
  for (int i = 0; i < num_sentences; i++) {
    for (int j = 0; j < sentences[i].length; j++) {
      char word = sentences[i].words[j];
      if (word != ' ') {
        word_frequency[word]++;
      }
    }
  }

  // Sort the sentences by frequency of the first word
  Sentence sorted_sentences[MAX_SENTENCES];
  for (int i = 0; i < num_sentences; i++) {
    int max_frequency = 0;
    int max_frequency_index = 0;
    for (int j = 0; j < num_sentences; j++) {
      if (word_frequency[sentences[j].words[0]] > max_frequency) {
        max_frequency = word_frequency[sentences[j].words[0]];
        max_frequency_index = j;
      }
    }
    sorted_sentences[i] = sentences[max_frequency_index];
    word_frequency[sentences[max_frequency_index].words[0]] = 0;
  }

  // Print the summary
  printf("Summary:\n");
  for (int i = 0; i < num_sentences; i++) {
    printf("%s\n", sorted_sentences[i].words);
  }
}

int main() {
  // Read the text from the user
  char text[1000];
  printf("Enter the text: ");
  fgets(text, 1000, stdin);

  // Summarize the text
  summarize(text);

  return 0;
}