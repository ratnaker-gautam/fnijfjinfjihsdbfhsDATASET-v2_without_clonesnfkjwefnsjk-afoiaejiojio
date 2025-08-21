//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: brave
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024

void brave_text_processing(char *text) {
  char *word, *new_text;
  int i, j, k, l;
  size_t len = strlen(text);

  // 1. Boldify the text
  for (i = 0; i < len; i++) {
    if (text[i] == ' ' || text[i] == '\t') {
      text[i] = '_';
    }
  }

  // 2. Add a random font size
  for (i = 0; i < len; i++) {
    j = rand() % 10 + 1;
    text[i] = (j >= 5) ? text[i] : '*';
  }

  // 3. Add some random color
  for (i = 0; i < len; i++) {
    k = rand() % 3 + 1;
    if (k == 1) {
      text[i] = '\0';
    } else if (k == 2) {
      text[i] = text[i] == ' ' ? '!' : '~';
    }
  }

  // 4. Add some random emojis
  for (i = 0; i < len; i++) {
    l = rand() % 5 + 1;
    if (l == 1) {
      text[i] = '😂';
    } else if (l == 2) {
      text[i] = '👍';
    } else if (l == 3) {
      text[i] = '💥';
    } else if (l == 4) {
      text[i] = '🤔';
    } else {
      text[i] = '👻';
    }
  }

  // 5. Add some random line breaks
  for (i = 0; i < len; i++) {
    if (i % 2 == 0) {
      text[i] = '\n';
    }
  }

  new_text = malloc(len + 1);
  strcpy(new_text, text);
  printf("%s\n", new_text);
  free(new_text);
}

int main() {
  char text[MAX_LENGTH];
  gets(text);
  brave_text_processing(text);
  return 0;
}