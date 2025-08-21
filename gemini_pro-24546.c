//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  // Prepare to party with some text!
  char *text = "Get ready for a text-tacular ride!";

  // Announce the text with a grand entrance
  printf("Behold, the magnificent text!\n\n%s\n\n", text);

  // Let's count the vowels and consonants, shall we?
  int vowelCount = 0, consonantCount = 0;
  for (int i = 0; i < strlen(text); i++) {
    char ch = text[i];
    if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u' ||
        ch == 'A' || ch == 'E' || ch == 'I' || ch == 'O' || ch == 'U') {
      vowelCount++;
    } else if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) {
      consonantCount++;
    }
  }

  // Show off our vowel and consonant count!
  printf("Vowels: %d\nConsonants: %d\n\n", vowelCount, consonantCount);

  // Time to give this text a funky makeover! Let's alternate upper and lowercase.
  char *funkyText = malloc(strlen(text) + 1);
  for (int i = 0; i < strlen(text); i++) {
    if (i % 2 == 0) {
      funkyText[i] = text[i];
    } else {
      funkyText[i] = text[i] - 32;
    }
  }
  funkyText[strlen(text)] = '\0';

  // Reveal our funky creation!
  printf("Funky Text: %s\n\n", funkyText);
  free(funkyText);

  // Now, let's play a game of word gymnastics! Let's reverse this text.
  char *reversedText = malloc(strlen(text) + 1);
  int j = 0;
  for (int i = strlen(text) - 1; i >= 0; i--) {
    reversedText[j++] = text[i];
  }
  reversedText[j] = '\0';

  // Time to unveil our reversed masterpiece!
  printf("Reversed Text: %s\n\n", reversedText);
  free(reversedText);

  // Text processing extravaganza continues! Let's break this text into words.
  char *token = strtok(text, " ");
  while (token != NULL) {
    printf("%s\n", token);
    token = strtok(NULL, " ");
  }

  // To wrap up our text-tacular party, let's clean up our mess.
  free(text);

  return 0;
}