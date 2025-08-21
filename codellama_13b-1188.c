//Code Llama-13B DATASET v1.0 Category: Text Summarizer ; Style: Sherlock Holmes
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>

  #define MAX_LINE_LENGTH 100
  #define MAX_SUMMARY_LENGTH 250

  struct Word {
      char text[MAX_LINE_LENGTH];
      int frequency;
  };

  int compare_words(const void* a, const void* b) {
      const struct Word* word1 = (const struct Word*)a;
      const struct Word* word2 = (const struct Word*)b;
      return word2->frequency - word1->frequency;
  }

  int main() {
      FILE* file = fopen("text.txt", "r");
      if (file == NULL) {
          perror("Error opening file");
          return 1;
      }

      char line[MAX_LINE_LENGTH];
      struct Word words[MAX_SUMMARY_LENGTH];
      int num_words = 0;
      while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
          char* token = strtok(line, " \t\n");
          while (token != NULL) {
              if (num_words < MAX_SUMMARY_LENGTH) {
                  struct Word word;
                  strcpy(word.text, token);
                  word.frequency = 1;
                  words[num_words++] = word;
              }
              token = strtok(NULL, " \t\n");
          }
      }

      qsort(words, num_words, sizeof(struct Word), compare_words);

      int i;
      for (i = 0; i < num_words; i++) {
          if (words[i].frequency > 1) {
              printf("%s (%d times)\n", words[i].text, words[i].frequency);
          }
      }

      return 0;
  }