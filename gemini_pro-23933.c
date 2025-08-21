//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: Romeo and Juliet
// Where hearts entwined, like stars in summer's bloom,
// A tale of love and math, where numbers lead the doom.

#include <stdio.h>

// Romeo, the fair, with numbers in his rhyme,
// His love for Juliet, a concept so sublime.
void Romeo(int x, int y) {
  // Their love's a sine wave, a gentle rise and fall,
  printf("Their love's a sine: %lf\n", sin(x + y));
  // A cosine dance, as if their hearts do call.
  printf("Their hearts in cosine: %lf\n", cos(x - y));
}

// Juliet, the wise, with logic in her gaze,
// Her love for Romeo, a flame that brightly blaze.
void Juliet(int x, int y) {
  // Their bond a union, a set where love resides,
  printf("Their love's a union: %d\n", x | y);
  // A difference, a void where sorrow hides.
  printf("Their love's a void: %d\n", x & y);
}

// Friar Laurence, wise in math and love's decree,
// His counsel guides the star-crossed lovers' plea.
void FriarLaurence(int x, int y) {
  // The mean of their years, a symbol of their bond,
  printf("Mean of their years: %lf\n", (double)(x + y) / 2);
  // Their ages' diff'rence, a tale that love can't fond.
  printf("Diff'rence in years: %d\n", x - y);
}

// The Montagues and Capulets, their feud so old,
// Like complex numbers, a story to be told.
void MontaguesCapulets(int x, int y) {
  // Their rivalry's a fight, with complex's mighty power,
  printf("Their fight's a complex: %lf + %lfi\n", (double)x, (double)y);
  // A conjugate, a mirror, in the darkest hour.
  printf("Their conjugate: %lf - %lfi\n", (double)x, (double)y);
}

int main() {
  int RomeoYears = 16;
  int JulietYears = 14;

  Romeo(RomeoYears, JulietYears);
  Juliet(RomeoYears, JulietYears);
  FriarLaurence(RomeoYears, JulietYears);

  int MontaguesPower = 100;
  int CapuletsPower = 120;

  MontaguesCapulets(MontaguesPower, CapuletsPower);

  return 0;
}