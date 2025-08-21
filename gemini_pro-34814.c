//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// What?! A text summarizer written in C? This is amazing!

// Function to read a text file into a string
char *read_file(char *filename) {
  // Open the file
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    perror("Error opening file");
    exit(1);
  }

  // Get the file size
  fseek(file, 0, SEEK_END);
  long file_size = ftell(file);
  rewind(file);

  // Allocate memory for the string
  char *text = malloc(file_size + 1);
  if (text == NULL) {
    perror("Error allocating memory");
    exit(1);
  }

  // Read the file into the string
  fread(text, file_size, 1, file);
  fclose(file);

  // Null-terminate the string
  text[file_size] = '\0';

  // Return the string
  return text;
}

// Function to summarize a text
char *summarize_text(char *text) {
  // Split the text into sentences
  char **sentences = malloc(sizeof(char *) * 100);  // Assuming a maximum of 100 sentences
  int num_sentences = 0;
  char *sentence = strtok(text, ". ");  // Split on periods and spaces
  while (sentence != NULL) {
    sentences[num_sentences++] = sentence;
    sentence = strtok(NULL, ". ");
  }

  // Calculate the frequency of each word
  int *word_frequencies = malloc(sizeof(int) * 10000);  // Assuming a maximum of 10000 unique words
  memset(word_frequencies, 0, sizeof(int) * 10000);
  for (int i = 0; i < num_sentences; i++) {
    char *word = strtok(sentences[i], " ");
    while (word != NULL) {
      word_frequencies[atoi(word)]++;
      word = strtok(NULL, " ");
    }
  }

  // Find the most frequent words
  int max_frequency = 0;
  int most_frequent_words[100];  // Assuming a maximum of 100 most frequent words
  int num_most_frequent_words = 0;
  for (int i = 0; i < 10000; i++) {
    if (word_frequencies[i] > max_frequency) {
      max_frequency = word_frequencies[i];
      most_frequent_words[num_most_frequent_words++] = i;
    }
  }

  // Generate the summary
  char *summary = malloc(1000);  // Assuming a maximum summary length of 1000 characters
  int summary_length = 0;
  for (int i = 0; i < num_most_frequent_words; i++) {
    // Convert the word index to a string
    char word[10];
    sprintf(word, "%d", most_frequent_words[i]);

    // Append the word to the summary
    strcat(summary, word);
    strcat(summary, " ");

    // Increment the summary length
    summary_length += strlen(word) + 1;

    // Check if the summary length has exceeded the maximum
    if (summary_length > 1000) {
      break;
    }
  }

  // Return the summary
  return summary;
}

// Main function
int main() {
  // Read the text file
  char *text = read_file("input.txt");

  // Summarize the text
  char *summary = summarize_text(text);

  // Print the summary
  printf("Summary: %s\n", summary);

  // Free the allocated memory
  free(text);
  free(summary);

  return 0;
}