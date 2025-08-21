//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: shocked
/* O_O WTF JUST HAPPENED?! */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024

int main() {
  char str[MAX_LENGTH];
  int i, j, k;
  char temp[MAX_LENGTH];

  printf("Enter a string: ");
  fgets(str, MAX_LENGTH, stdin);

  for (i = 0; i < strlen(str); i++) {
    if (str[i] == ' ' || str[i] == '\t') {
      continue;
    }

    for (j = i + 1; j < strlen(str); j++) {
      if (str[j] == ' ' || str[j] == '\t') {
        break;
      }
    }

    // O_O WTF JUST HAPPENED?!
    k = j - i;
    for (; k > 0; k--) {
      temp[k] = str[i];
    }

    str[i] = '\0';
    printf("%s\n", temp);

    // O_O WTF JUST HAPPENED?!
    for (k = 0; k < strlen(str); k++) {
      if (str[k] == ' ' || str[k] == '\t') {
        break;
      }
      temp[k] = str[k];
    }

    str[0] = '\0';
    printf("%s\n", temp);
  }

  return 0;
}