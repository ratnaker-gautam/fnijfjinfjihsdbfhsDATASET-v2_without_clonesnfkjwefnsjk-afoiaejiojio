//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SPAM_WORDS 100
#define MAX_SPAM_MESSAGES 1000

char *spam_words[MAX_SPAM_WORDS];
int num_spam_words = 0;

int spam_messages[MAX_SPAM_MESSAGES];
int num_spam_messages = 0;

void init_spam_words() {
  FILE *fp = fopen("spam_words.txt", "r");
  if (fp == NULL) {
    perror("Error opening spam words file");
    exit(1);
  }

  char line[100];
  while (fgets(line, sizeof(line), fp) != NULL) {
    char *word = strtok(line, "\n");
    if (word != NULL) {
      spam_words[num_spam_words++] = strdup(word);
    }
  }

  fclose(fp);
}

void init_spam_messages() {
  FILE *fp = fopen("spam_messages.txt", "r");
  if (fp == NULL) {
    perror("Error opening spam messages file");
    exit(1);
  }

  char line[1000];
  while (fgets(line, sizeof(line), fp) != NULL) {
    char *message = strtok(line, "\n");
    if (message != NULL) {
      spam_messages[num_spam_messages++] = strdup(message);
    }
  }

  fclose(fp);
}

int is_spam(char *message) {
  int i, j;

  for (i = 0; i < num_spam_words; i++) {
    if (strstr(message, spam_words[i]) != NULL) {
      return 1;
    }
  }

  for (j = 0; j < num_spam_messages; j++) {
    if (strcmp(message, spam_messages[j]) == 0) {
      return 1;
    }
  }

  return 0;
}

int main(int argc, char *argv[]) {
  init_spam_words();
  init_spam_messages();

  char *message = argv[1];

  if (is_spam(message)) {
    printf("Spam!\n");
  } else {
    printf("Not spam.\n");
  }

  return 0;
}