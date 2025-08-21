//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HISTORY 10

char history[MAX_HISTORY][1024];

void history_add(char *command) {
  int i;
  for (i = MAX_HISTORY - 1; i >= 0; i--) {
    if (strlen(command) < strlen(history[i])) {
      strcpy(history[i], command);
      return;
    }
  }
  strcpy(history[0], command);
}

void history_print() {
  int i;
  for (i = 0; i < MAX_HISTORY; i++) {
    if (strlen(history[i]) > 0) {
      printf("%s\n", history[i]);
    }
  }
}

int main() {
  char command[1024];
  char *ptr;
  int history_index = 0;

  while (1) {
    printf("$ ");
    fgets(command, 1024, stdin);

    ptr = strchr(command, '\n');
    if (ptr) {
      *ptr = '\0';
    }

    history_add(command);

    system(command);

    history_print();
  }

  return 0;
}