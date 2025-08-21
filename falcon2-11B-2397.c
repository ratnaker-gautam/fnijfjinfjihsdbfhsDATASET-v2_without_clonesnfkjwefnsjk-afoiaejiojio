//Falcon2-11B DATASET v1.0 Category: Text Summarizer ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

int main() {
  // Create a variable to store the original text
  char originalText[100];
  
  // Read the original text from the user
  printf("Enter the original text: ");
  fgets(originalText, sizeof(originalText), stdin);
  
  // Remove the trailing newline character
  originalText[strcspn(originalText, "\n")] = '\0';
  
  // Initialize a variable to store the summary
  char summary[100];
  
  // Create a variable to store the length of the summary
  int summaryLength = 0;
  
  // Initialize a variable to store the number of sentences
  int numSentences = 0;
  
  // Initialize a variable to store the number of words
  int numWords = 0;
  
  // Initialize a variable to store the number of characters
  int numChars = 0;
  
  // Function to get the number of sentences in the text
  int getNumSentences(char *text) {
    int sentenceStart = 0;
    int sentenceEnd = 0;
    int sentenceLength = 0;
    
    while (1) {
      sentenceStart = strcspn(text + sentenceEnd, " ");
      sentenceEnd = strcspn(text + sentenceStart, ".");
      
      if (sentenceEnd == 0) {
        break;
      }
      
      sentenceLength = sentenceEnd - sentenceStart;
      
      numSentences++;
      
      if (sentenceLength < 100) {
        summaryLength += sentenceLength + 1;
      }
    }
    
    return numSentences;
  }
  
  // Function to get the number of words in the text
  int getNumWords(char *text) {
    int wordStart = 0;
    int wordEnd = 0;
    int wordLength = 0;
    
    while (1) {
      wordStart = strcspn(text + wordEnd, " ");
      wordEnd = strcspn(text + wordStart, ".");
      
      if (wordEnd == 0) {
        break;
      }
      
      wordLength = wordEnd - wordStart;
      
      numWords++;
      
      if (wordLength < 100) {
        summaryLength += wordLength + 1;
      }
    }
    
    return numWords;
  }
  
  // Function to get the number of characters in the text
  int getNumChars(char *text) {
    int charStart = 0;
    int charEnd = 0;
    int charLength = 0;
    
    while (1) {
      charStart = strcspn(text + charEnd, " ");
      charEnd = strcspn(text + charStart, ".");
      
      if (charEnd == 0) {
        break;
      }
      
      charLength = charEnd - charStart;
      
      numChars += charLength;
      
      if (charLength < 100) {
        summaryLength += charLength + 1;
      }
    }
    
    return numChars;
  }
  
  // Calculate the summary based on the number of sentences, words, and characters
  int summaryWords = summaryLength / 100;
  int summaryWordsPercent = summaryWords * 100 / numSentences;
  int summaryWordsRemaining = numWords - summaryWords;
  int summaryWordsRemainingPercent = summaryWordsRemaining * 100 / numWords;
  int summaryChars = summaryLength / 100;
  int summaryCharsPercent = summaryChars * 100 / numChars;
  int summaryCharsRemaining = numChars - summaryChars;
  int summaryCharsRemainingPercent = summaryCharsRemaining * 100 / numChars;
  
  // Print the summary
  printf("Summary:\n");
  printf("Sentences: %d\n", numSentences);
  printf("Words: %d\n", numWords);
  printf("Characters: %d\n", numChars);
  printf("Summary Words: %.2f%% (%d words)\n", summaryWordsPercent, summaryWords);
  printf("Summary Words Remaining: %.2f%% (%d words)\n", summaryWordsRemainingPercent, summaryWordsRemaining);
  printf("Summary Characters: %.2f%% (%d characters)\n", summaryCharsPercent, summaryChars);
  printf("Summary Characters Remaining: %.2f%% (%d characters)\n", summaryCharsRemainingPercent, summaryCharsRemaining);
  
  // Print the original text
  printf("Original Text:\n");
  printf("%s", originalText);
  
  // Print the summary
  printf("Summary:\n");
  printf("%s", summary);
  
  // Print the final summary
  printf("Final Summary:\n");
  printf("%s", originalText);
}