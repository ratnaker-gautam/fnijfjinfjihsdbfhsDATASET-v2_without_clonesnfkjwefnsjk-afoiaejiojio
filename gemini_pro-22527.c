//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: Claude Shannon
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// Constants
#define MAX_TEXT_LENGTH 1000
#define MAX_SUMMARY_LENGTH 200

// Function prototypes
void summarizeText(char *text, char *summary);
void printSummary(char *summary);

// Main function
int main() {
  // Declare variables
  char text[MAX_TEXT_LENGTH];
  char summary[MAX_SUMMARY_LENGTH];

  // Get the text from the user
  printf("Enter the text to be summarized: ");
  fgets(text, MAX_TEXT_LENGTH, stdin);

  // Summarize the text
  summarizeText(text, summary);

  // Print the summary
  printSummary(summary);

  return 0;
}

// Function to summarize the text
void summarizeText(char *text, char *summary) {
  // Declare variables
  int textLength = strlen(text);
  int summaryLength = 0;
  int i, j;

  // Iterate over the text
  for (i = 0; i < textLength; i++) {
    // Check if the current character is a period
    if (text[i] == '.') {
      // Get the sentence starting from the next character
      char sentence[MAX_TEXT_LENGTH];
      int sentenceLength = 0;
      for (j = i + 1; j < textLength; j++) {
        sentence[sentenceLength++] = text[j];
      }

      // Summarize the sentence
      char sentenceSummary[MAX_SUMMARY_LENGTH];
      summarizeSentence(sentence, sentenceSummary);

      // Add the sentence summary to the overall summary
      strcat(summary, sentenceSummary);
      summaryLength += strlen(sentenceSummary);

      // Check if the summary is long enough
      if (summaryLength >= MAX_SUMMARY_LENGTH) {
        break;
      }
    }
  }
}

// Function to summarize a sentence
void summarizeSentence(char *sentence, char *summary) {
  // Declare variables
  int sentenceLength = strlen(sentence);
  int summaryLength = 0;
  int i, j;

  // Iterate over the sentence
  for (i = 0; i < sentenceLength; i++) {
    // Check if the current character is a noun
    if (sentence[i] == 'n') {
      // Get the noun starting from the next character
      char noun[MAX_SUMMARY_LENGTH];
      int nounLength = 0;
      for (j = i + 1; j < sentenceLength; j++) {
        noun[nounLength++] = sentence[j];
      }

      // Add the noun to the summary
      strcat(summary, noun);
      summaryLength += strlen(noun);

      // Check if the summary is long enough
      if (summaryLength >= MAX_SUMMARY_LENGTH) {
        break;
      }
    }
  }
}

// Function to print the summary
void printSummary(char *summary) {
  // Declare variables
  int summaryLength = strlen(summary);
  int i;

  // Iterate over the summary
  for (i = 0; i < summaryLength; i++) {
    // Print the current character
    printf("%c", summary[i]);
  }

  // Print a newline
  printf("\n");
}