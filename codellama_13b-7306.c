//Code Llama-13B DATASET v1.0 Category: Text Summarizer ; Style: protected
#include <stdio.h>
    #include <stdlib.h>
    #include <string.h>

    #define MAX_CHARS 1000
    #define MAX_SUMMARY_LENGTH 50

    int main() {
      char text[MAX_CHARS];
      char summary[MAX_SUMMARY_LENGTH];

      printf("Enter a text: ");
      fgets(text, MAX_CHARS, stdin);

      // Remove trailing newline character
      text[strcspn(text, "\n")] = '\0';

      // Get summary of text
      get_summary(text, summary, MAX_SUMMARY_LENGTH);

      printf("Summary: %s\n", summary);

      return 0;
    }

    void get_summary(char *text, char *summary, int max_length) {
      int i, j;
      int num_words = 0;
      char word[MAX_CHARS];

      // Split text into words
      for (i = 0; i < strlen(text); i++) {
        if (text[i] == ' ') {
          num_words++;
        }
      }

      // Add first word to summary
      strcpy(summary, word);
      num_words--;

      // Add remaining words to summary
      for (i = 0; i < num_words; i++) {
        // Get next word
        j = 0;
        while (text[i] != ' ' && text[i] != '\0') {
          word[j] = text[i];
          i++;
          j++;
        }
        word[j] = '\0';

        // Add word to summary
        strcat(summary, " ");
        strcat(summary, word);
      }
    }