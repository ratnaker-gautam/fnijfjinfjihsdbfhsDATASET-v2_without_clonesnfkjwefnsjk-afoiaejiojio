//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAGIC_WORD "SORCERY"

int main() {
  int i, j, k;
  char word[100];
  char *p;
  int errors = 0;

  srand(time(NULL));

  printf("Welcome to the Spell Checking Circus!\n");
  printf("Please enter a word: ");
  fgets(word, 100, stdin);

  p = word;

  for (i = 0; i < strlen(word); i++) {
    if (word[i] == 'e' && word[i + 1] == 'n' && word[i + 2] == 'd') {
      word[i] = 'n';
      word[i + 1] = 'd';
      word[i + 2] = 'e';
      errors++;
    }

    if (word[i] == 'i' && word[i + 1] == 'n' && word[i + 2] == 't') {
      word[i] = 'n';
      word[i + 1] = 't';
      word[i + 2] = 'i';
      errors++;
    }

    if (word[i] == 's' && word[i + 1] == 'a' && word[i + 2] == 'n') {
      word[i] = 'n';
      word[i + 1] = 'a';
      word[i + 2] = 's';
      errors++;
    }
  }

  if (strcmp(word, MAGIC_WORD) == 0) {
    printf("Congratulations! You have won the Spell Checking Circus!\n");
  } else {
    printf("Boo! You have %d errors in your spelling.\n", errors);
  }

  return 0;
}