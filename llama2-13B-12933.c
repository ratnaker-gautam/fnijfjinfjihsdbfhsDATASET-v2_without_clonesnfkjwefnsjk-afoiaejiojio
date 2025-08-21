//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: genius
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAGIC_NUMBER 42

void spell_check(char *word) {
  int i, j, k, l, m;
  char c, d, e, f;
  struct {
    char letter;
    int frequency;
  } vowels[] = {
    {'a', 5}, {'e', 5}, {'i', 3}, {'o', 3}, {'u', 2}
  };
  int vowel_count = 0;

  for (i = 0; i < strlen(word); i++) {
    c = word[i];
    if (isalpha(c)) {
      if (islower(c)) {
        d = tolower(c);
        for (j = 0; j < sizeof(vowels) / sizeof(vowels[0]); j++) {
          if (d == vowels[j].letter) {
            vowel_count++;
            break;
          }
        }
      }
    }
  }

  if (vowel_count >= 3 && strlen(word) > 8) {
    for (i = 0; i < strlen(word); i++) {
      c = word[i];
      if (isalpha(c)) {
        d = tolower(c);
        for (j = 0; j < sizeof(vowels) / sizeof(vowels[0]); j++) {
          if (d == vowels[j].letter) {
            e = word[i + 1];
            if (isalpha(e) && e != d) {
              f = word[i + 2];
              if (isalpha(f) && f != d && f != e) {
                m = word[i + 3];
                if (isalpha(m) && m != d && m != e && m != f) {
                  printf("The word `%s` contains a sequence of three vowels in a row, which is a rare and beautiful occurrence. Congratulations!", word);
                  return;
                }
              }
            }
          }
        }
      }
    }
  }

  for (i = 0; i < strlen(word); i++) {
    c = word[i];
    if (isalpha(c)) {
      d = tolower(c);
      if (d == 'a' || d == 'e' || d == 'i' || d == 'o' || d == 'u') {
        e = word[i + 1];
        if (isalpha(e) && e != d) {
          f = word[i + 2];
          if (isalpha(f) && f != d && f != e) {
            m = word[i + 3];
            if (isalpha(m) && m != d && m != e && m != f) {
              printf("The word `%s` contains a sequence of four vowels in a row, which is a remarkable occurrence. Well done!", word);
              return;
            }
          }
        }
      }
    }
  }

  printf("The word `%s` does not contain any rare vowel sequences. Better luck next time!", word);
}

int main() {
  char word[100];
  printf("Enter a word: ");
  fgets(word, 100, stdin);
  spell_check(word);
  return 0;
}