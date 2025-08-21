//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX 1000

struct WordFreq {
  char word[MAX];
  int frequency;
};

void *wordCounter(void *ptr) {
  struct WordFreq *wf = (struct WordFreq *)ptr;
  FILE *fp = fopen(wf->word, "r");
  if (fp) {
    char text[MAX];
    fscanf(fp, "%[^\n]%*c", text);
    char *words[MAX];
    int i = 0;
    words[i] = strtok(text, " ");
    while (words[i] != NULL) {
      wf->frequency++;
      i++;
      words[i] = strtok(NULL, " ");
    }
    fclose(fp);
  }
  return NULL;
}

int main() {
  pthread_t threads[MAX];
  struct WordFreq wordFreqs[MAX];

  for (int i = 0; i < MAX; i++) {
    wordFreqs[i].word[MAX - 1] = '\0';
    wordFreqs[i].frequency = 0;
  }

  FILE *fp = fopen("words.txt", "r");
  if (fp) {
    char text[MAX];
    fscanf(fp, "%[^\n]%*c", text);
    fclose(fp);

    char *words[MAX];
    int i = 0;
    words[i] = strtok(text, " ");
    while (words[i] != NULL) {
      for (int j = 0; j < MAX; j++) {
        if (strcmp(words[i], wordFreqs[j].word) == 0) {
          wordFreqs[j].frequency++;
          break;
        }
      }
      i++;
      words[i] = strtok(NULL, " ");
    }
  }

  for (int i = 0; i < MAX; i++) {
    printf("%s: %d\n", wordFreqs[i].word, wordFreqs[i].frequency);
  }

  return 0;
}