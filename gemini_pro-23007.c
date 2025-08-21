//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the average length of words in a string
float avgWordLen(char *str) {
  int numWords = 1; // Start with one word counted
  int numChars = 0; // Start with zero characters counted

  // Iterate through the string and count words and characters
  for (int i = 0; str[i] != '\0'; i++) {
    if (str[i] == ' ') {
      numWords++; // Increment the word count when a space is encountered
    } else {
      numChars++; // Increment the character count for each non-space character
    }
  }

  // Calculate and return the average word length
  return (float)numChars / numWords;
}

// Function to determine if a sentence is long or short based on average word length
char *sentenceType(char *str) {
  float avgLen = avgWordLen(str);
  if (avgLen > 10) {
    return "Long sentence!";
  } else {
    return "Short sentence.";
  }
}

// Function to summarize a given text
char *summarizeText(char *text) {
  // Split the text into sentences
  char *sentences[100]; // Assuming a maximum of 100 sentences
  int numSentences = 0; // Keep track of the number of sentences
  char *pch = strtok(text, ".?!");
  while (pch != NULL) {
    sentences[numSentences++] = pch;
    pch = strtok(NULL, ".?!");
  }

  // Determine the sentence type for each sentence
  char *sentenceTypes[100];
  for (int i = 0; i < numSentences; i++) {
    sentenceTypes[i] = sentenceType(sentences[i]);
  }

  // Build the summary by selecting long sentences only
  char summary[1000];
  strcpy(summary, ""); // Start with an empty string
  for (int i = 0; i < numSentences; i++) {
    if (strcmp(sentenceTypes[i], "Long sentence!") == 0) {
      strcat(summary, sentences[i]);
      strcat(summary, ". ");
    }
  }

  // Ensure the summary ends with a period
  if (summary[strlen(summary) - 1] != '.') {
    strcat(summary, ".");
  }

  // Return the summary
  return summary;
}

// Main function to test the text summarizer
int main() {
  // Input text to be summarized
  char text[] = "This is a sample text to be summarized. It contains sentences of varying lengths. Some sentences are long and some are short. The text summarizer will identify the long sentences and include them in the summary. The summary will be a concise representation of the original text, capturing its main points.";

  // Summarize the text
  char *summary = summarizeText(text);

  // Print the original text and its summary
  printf("Original Text:\n");
  puts(text);
  printf("\nSummary:\n");
  puts(summary);

  return 0;
}