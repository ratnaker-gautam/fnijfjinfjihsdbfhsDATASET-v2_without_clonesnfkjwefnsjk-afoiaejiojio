//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: visionary
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100

typedef struct Word {
  char word[MAX_WORDS];
  int frequency;
} Word;

Word words[MAX_WORDS];

void analyze_email(char *email) {
  char *words_ptr = email;
  char word[MAX_WORDS];
  int i = 0;

  while (words_ptr && *words_ptr) {
    word[0] = '\0';
    int word_length = 0;

    while (*words_ptr && !isspace(*words_ptr) && word_length < MAX_WORDS) {
      word[word_length] = *words_ptr;
      word_length++;
      words_ptr++;
    }

    Word new_word;
    strcpy(new_word.word, word);
    new_word.frequency = 1;

    for (int j = 0; j < MAX_WORDS; j++) {
      if (strcmp(new_word.word, words[j].word) == 0) {
        words[j].frequency++;
      } else {
        words[j] = new_word;
      }
    }
  }
}

int main() {
  char email[] = "This email has many spam words, such as free, offer, and lottery.";

  analyze_email(email);

  for (int i = 0; i < MAX_WORDS; i++) {
    if (words[i].frequency > 1) {
      printf("%s: %d\n", words[i].word, words[i].frequency);
    }
  }

  return 0;
}