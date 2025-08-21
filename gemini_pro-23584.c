//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: medieval
// In the realm of bytes and bits, where strings dance,
// A medieval scribe, with quill so fine, shall trance.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The parchment, where our tale shall be inscribed.
char *parchment;

// Forge a new parchment, with ample space for royal decree.
char *CreateParchment(int length) {
  char *newParchment = (char *) malloc(length + 1);
  if (newParchment == NULL) {
    fprintf(stderr, "Alas, I lack the ink and parchment to fulfill thy request.\n");
    exit(EXIT_FAILURE);
  }
  newParchment[length] = '\0'; // Seal the parchment with a null character.
  return newParchment;
}

// Inscribe the parchment with characters, one by one.
void InscribeParchment(char c) {
  static int index = 0;
  parchment[index++] = c;
}

// Roll up the parchment, removing trailing spaces.
void TrimParchment() {
  int length = strlen(parchment);
  while (length > 0 && parchment[length - 1] == ' ') {
    length--;
  }
  parchment[length] = '\0';
}

// Count the number of words in the parchment, as a scribe would.
int CountWords() {
  int count = 0;
  int inWord = 0;
  int length = strlen(parchment);
  for (int i = 0; i < length; i++) {
    if (parchment[i] != ' ') {
      if (!inWord) {
        count++;
        inWord = 1;
      }
    } else {
      inWord = 0;
    }
  }
  return count;
}

// Replace a character in the parchment, as if with a quill dipped in new ink.
void ReplaceCharacter(char original, char replacement) {
  int length = strlen(parchment);
  for (int i = 0; i < length; i++) {
    if (parchment[i] == original) {
      parchment[i] = replacement;
    }
  }
}

// Reverse the parchment, as if written in a mirror.
void ReverseParchment() {
  int length = strlen(parchment);
  for (int i = 0; i < length / 2; i++) {
    char temp = parchment[i];
    parchment[i] = parchment[length - i - 1];
    parchment[length - i - 1] = temp;
  }
}

// Display the parchment, as if unfurled in a grand hall.
void DisplayParchment() {
  printf("%s\n", parchment);
}

// Free the parchment, as if to preserve its ancient wisdom.
void FreeParchment() {
  free(parchment);
}

// The main function, where our quill begins its journey.
int main() {
  // Prepare a fresh parchment, fit for a royal proclamation.
  parchment = CreateParchment(100);

  // Inscribe the parchment with a message of great import.
  InscribeParchment('B');
  InscribeParchment('y');
  InscribeParchment(' ');
  InscribeParchment('t');
  InscribeParchment('h');
  InscribeParchment('e');
  InscribeParchment(' ');
  InscribeParchment('q');
  InscribeParchment('u');
  InscribeParchment('i');
  InscribeParchment('l');
  InscribeParchment('l');
  InscribeParchment(' ');
  InscribeParchment('i');
  InscribeParchment('s');
  InscribeParchment(' ');
  InscribeParchment('p');
  InscribeParchment('e');
  InscribeParchment('n');
  InscribeParchment('n');
  InscribeParchment('e');
  InscribeParchment('d');
  InscribeParchment('.');

  // Remove any stray marks from the parchment.
  TrimParchment();

  // Display the parchment, its message now clear and legible.
  DisplayParchment();

  // Count the words in the parchment, a measure of its wisdom.
  int wordCount = CountWords();
  printf("Words of wisdom: %d\n", wordCount);

  // Replace a character in the parchment, as if correcting an error.
  ReplaceCharacter('i', 'e');

  // Reverse the parchment, adding a touch of mystery.
  ReverseParchment();

  // Display the parchment in its new, mirrored form.
  DisplayParchment();

  // Free the parchment, entrusting its secrets to the annals of history.
  FreeParchment();

  return 0; // May our words echo through the corridors of time.
}