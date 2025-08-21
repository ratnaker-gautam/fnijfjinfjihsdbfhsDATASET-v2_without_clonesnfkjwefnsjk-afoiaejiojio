//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: Romeo and Juliet
// Where logs ignite like stars so bright,
// A tale of words, a lover's plight.
// This Romeo, a monitor keen,
// Seeks Juliet, a log serene.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Romeo's heart, a humble file,
// Where whispered secrets fill the dial.
FILE *romeo;

// Juliet's gaze, a window wide,
// Where Romeo's words she can't hide.
FILE *juliet;

// The prologue, where actors take the stage,
// To unveil a love, both fierce and sage.
int main(int argc, char **argv) {
  // Let Romeo be the first to speak,
  // As he opens Juliet's path so meek.
  if (argc < 2) {
    printf("Oh, cruel fate, no Juliet to find!\n");
    return 1;
  }

  romeo = fopen(argv[1], "r");
  if (!romeo) {
    printf("Alas, my Juliet, you're nowhere to be found!\n");
    return 1;
  }

  juliet = fopen("juliet.log", "w");
  if (!juliet) {
    printf("My pen fails me, Juliet's book I cannot find!\n");
    fclose(romeo);
    return 1;
  }

  char line[256];
  while (fgets(line, 256, romeo)) {
    // Romeo speaks, his words take wing,
    // To Juliet's window, where he weaves his sing.
    if (strstr(line, "ERROR")) {
      printf("Romeo cries, \"A tragic flaw!\"\n");
      fprintf(juliet, "%s", line);
      // An echo of pain, a mournful sigh,
      // Romeo's lament beneath the sky.
      printf("Juliet whispers, \"Oh, my aching heart!\"\n");
    } else if (strstr(line, "WARNING")) {
      printf("Romeo warns, \"A treacherous path!\"\n");
      fprintf(juliet, "%s", line);
      // A glimmer of hope, a cautious tread,
      // Juliet's response, with wisdom spread.
      printf("Juliet cautions, \"Heed my gentle plea!\"\n");
    } else {
      printf("Romeo coos, \"A sweet refrain!\"\n");
      fprintf(juliet, "%s", line);
      // A lovers' dance, a joyous tune,
      // Juliet's embrace, beneath the moon.
      printf("Juliet smiles, \"A symphony so pure!\"\n");
    }
  }

  // The curtain falls, the play now done,
  // Romeo's heart, forever bound.
  fclose(romeo);
  fclose(juliet);
  return 0;
}