//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: brave
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAGIC_NUMBER 42

// Brave warrior, ready to slay the spelling beasts!
void spell_check(char* sentence) {
  int i, j, k, l;
  int max_length = strlen(sentence);
  char* word;
  char* correct_word;

  // Roll the dice to determine which words to check
  srand(time(NULL));
  for (i = 0; i < max_length; i++) {
    word = sentence + i;
    if (*word == 'a' || *word == 'e' || *word == 'i' || *word == 'o' || *word == 'u') {
      // These letters are the most common ones to be misspelled
      continue;
    }
    // Roll the dice to determine if the word is correct or not
    j = rand() % 2;
    if (j == 0) {
      // Correct word
      correct_word = word;
    } else {
      // Misspelled word
      correct_word = word + 1;
    }
    // Check if the word is misspelled or not
    for (k = 1; k < strlen(correct_word); k++) {
      if (correct_word[k] != sentence[i + k]) {
        // Yes, it's misspelled!
        printf("Ouch! You have been struck by a spelling beast! The correct word is %s\n", correct_word);
        return;
      }
    }
  }
  // If we reach here, all words are correct!
  printf("Well done, brave warrior! You have slain the spelling beasts and proven your word might!\n");
}

int main() {
  char sentence[100];
  printf("Enter a sentence to be spell-checked: ");
  fgets(sentence, 100, stdin);
  spell_check(sentence);
  return 0;
}