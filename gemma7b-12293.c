//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void main() {
  char text[MAX_BUFFER_SIZE];
  char summary[MAX_BUFFER_SIZE];
  int text_length = 0;
  int summary_length = 0;

  // Get the text from the user
  printf("Enter text: ");
  getline(text, MAX_BUFFER_SIZE, stdin);

  // Calculate the text length
  text_length = strlen(text);

  // Summarize the text
  summarize_text(text, summary, text_length);

  // Print the summary
  printf("Summary: \n");
  printf("%s\n", summary);

  return 0;
}

void summarize_text(char *text, char *summary, int text_length) {
  // Calculate the summary length
  int summary_length = text_length / 5;

  // Allocate memory for the summary
  summary = malloc(summary_length);

  // Summarize the text
  summarize(text, summary, text_length, summary_length);

  // Return the summary
  return summary;
}

void summarize(char *text, char *summary, int text_length, int summary_length) {
  // Remove stop words from the text
  remove_stop_words(text, text_length);

  // Reduce the text to a summary
  reduce_text(text, summary, text_length, summary_length);

  // Return the summary
  return summary;
}

void remove_stop_words(char *text, int text_length) {
  // Create a list of stop words
  char *stop_words[] = {"the", "a", "an", "of", "to", "in", "at", "for", "by", "with", "from", "about", "in", "that", "which", "who", "whom", "whose"};

  // Iterate over the text and remove stop words
  for (int i = 0; i < text_length; i++) {
    for (int j = 0; j < 13; j++) {
      if (strcmp(text[i], stop_words[j]) == 0) {
        text[i] = '\0';
      }
    }
  }

  return;
}

void reduce_text(char *text, char *summary, int text_length, int summary_length) {
  // Remove unnecessary words from the text
  reduce_unnecessary_words(text, text_length);

  // Concatenate the remaining words into the summary
  concatenate_words(text, summary, text_length, summary_length);

  return;
}

void reduce_unnecessary_words(char *text, int text_length) {
  // Create a list of unnecessary words
  char *unnecessary_words[] = {"very", "much", "little", "quite", "too", "also", "further", "more", "much"};

  // Iterate over the text and remove unnecessary words
  for (int i = 0; i < text_length; i++) {
    for (int j = 0; j < 9; j++) {
      if (strcmp(text[i], unnecessary_words[j]) == 0) {
        text[i] = '\0';
      }
    }
  }

  return;
}

void concatenate_words(char *text, char *summary, int text_length, int summary_length) {
  // Concatenate the remaining words into the summary
  int i = 0;
  for (i = 0; i < text_length; i++) {
    if (text[i] != '\0') {
      summary[i] = text[i];
    }
  }

  return;
}