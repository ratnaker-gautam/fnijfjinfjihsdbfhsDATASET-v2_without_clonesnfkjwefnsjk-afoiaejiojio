//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct word {
  char *str;
  int freq;
} word_t;

typedef struct spam {
  char *msg;
  int score;
} spam_t;

int cmp_word(const void *a, const void *b) {
  word_t *wa = (word_t *)a;
  word_t *wb = (word_t *)b;
  return wa->freq - wb->freq;
}

int get_spam_score(char *msg) {
  int i, j, score = 0;
  char **words = malloc(1024 * sizeof(char *));
  word_t *freq = malloc(1024 * sizeof(word_t));
  int word_count = 0;

  char *token = strtok(msg, " ");
  while (token != NULL) {
    words[word_count++] = strdup(token);
    token = strtok(NULL, " ");
  }

  for (i = 0; i < word_count; i++) {
    int found = 0;
    for (j = 0; j < word_count; j++) {
      if (strcmp(words[i], freq[j].str) == 0) {
        freq[j].freq++;
        found = 1;
        break;
      }
    }
    if (!found) {
      freq[word_count].str = strdup(words[i]);
      freq[word_count++].freq = 1;
    }
  }

  qsort(freq, word_count, sizeof(word_t), cmp_word);

  for (i = 0; i < word_count; i++) {
    for (j = 0; j < word_count; j++) {
      if (freq[i].freq > freq[j].freq) {
        score += (freq[i].freq - freq[j].freq) * strlen(freq[i].str);
      }
    }
  }

  for (i = 0; i < word_count; i++) {
    free(words[i]);
    free(freq[i].str);
  }
  free(words);
  free(freq);

  return score;
}

int main() {
  spam_t spams[] = {
    {"This is a spam message.", 100},
    {"This is not a spam message.", 0},
    {"This is a spam message with some random words.", 50},
    {"This is not a spam message with some random words.", 10},
  };
  int i;

  for (i = 0; i < 4; i++) {
    printf("%s: %d\n", spams[i].msg, get_spam_score(spams[i].msg));
  }

  return 0;
}