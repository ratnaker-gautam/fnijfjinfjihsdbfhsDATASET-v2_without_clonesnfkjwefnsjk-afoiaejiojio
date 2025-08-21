//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the length of a string
int str_len(char *str) {
  int len = 0;
  while (*str != '\0') {
    len++;
    str++;
  }
  return len;
}

// Function to copy a string
char *str_copy(char *dest, char *src) {
  int len = str_len(src);
  for (int i = 0; i < len; i++) {
    dest[i] = src[i];
  }
  dest[len] = '\0';
  return dest;
}

// Function to concatenate two strings
char *str_cat(char *dest, char *src) {
  int len1 = str_len(dest);
  int len2 = str_len(src);
  for (int i = 0; i < len2; i++) {
    dest[len1 + i] = src[i];
  }
  dest[len1 + len2] = '\0';
  return dest;
}

// Function to tokenize a string
char **str_tokenize(char *str, char *delim) {
  char **tokens = malloc(sizeof(char *) * 100);
  int num_tokens = 0;
  char *token = strtok(str, delim);
  while (token != NULL) {
    tokens[num_tokens] = token;
    num_tokens++;
    token = strtok(NULL, delim);
  }
  tokens[num_tokens] = NULL;
  return tokens;
}

// Function to summarize a text
char *summarize_text(char *text) {
  // Tokenize the text into sentences
  char **sentences = str_tokenize(text, ".");

  // Calculate the average length of the sentences
  int num_sentences = 0;
  int total_length = 0;
  while (*sentences) {
    num_sentences++;
    total_length += str_len(*sentences);
    sentences++;
  }
  int avg_length = total_length / num_sentences;

  // Create a summary by concatenating the sentences that are within the average length
  char *summary = malloc(sizeof(char) * 1000);
  summary[0] = '\0';
  sentences = str_tokenize(text, ".");
  while (*sentences) {
    if (str_len(*sentences) <= avg_length) {
      summary = str_cat(summary, *sentences);
      summary = str_cat(summary, ". ");
    }
    sentences++;
  }

  return summary;
}

int main() {
  char text[] = "This is a sample text. This text is about text summarization. Text summarization is a technique used to reduce the length of a text while preserving its main points. It is a useful technique for quickly getting the gist of a text without having to read the entire text.";
  char *summary = summarize_text(text);
  printf("Summary: %s\n", summary);
  return 0;
}