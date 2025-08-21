//LLAMA2-13B DATASET v1.0 Category: Game ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define a magical function that turns words into clouds
void cloudify(char* str) {
  int i, j, k;
  char c;
  for (i = 0; str[i] != '\0'; i++) {
    c = str[i];
    if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
      // Add a puff of cloud to the word
      for (j = i + 1; j < strlen(str) && str[j] == c; j++) {
        for (k = 0; k < 5; k++) {
          putchar('☁️');
          fflush(stdout);
        }
      }
    } else if (c == 's' || c == 't' || c == 'r' || c == 'd') {
      // Add a wispy tail to the word
      for (j = i + 1; j < strlen(str) && str[j] == c; j++) {
        putchar('❄️');
        fflush(stdout);
      }
    } else if (c == 'l' || c == 'n') {
      // Add a sparkly highlight to the word
      for (j = i + 1; j < strlen(str) && str[j] == c; j++) {
        putchar('✨');
        fflush(stdout);
      }
    }
  }
}

int main() {
  // Set the magic spellbook to "cloudy" mode
  setvbuf(stdin, NULL, _IONBF, 0);

  // Ask the user for a word to cloudify
  printf("Enter a word to cloudify: ");
  char word[100];
  fgets(word, 100, stdin);

  // Cloudify the word
  cloudify(word);

  // Print the cloudified word
  printf("Cloudified word: %s\n", word);

  return 0;
}