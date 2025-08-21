//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CONSPIRACY_LEN 256
#define MAX_WORDS 100

char *words[] = {
  "aliens", "government", "illuminati", "reptilians", "freemasons",
  "cia", "fbi", "nsa", "skull and bones", "bilderberg group",
  "new world order", "one world government", "false flag", "psyop", "mind control",
  "chemtrails", "haarp", "flat earth", "moon landing hoax", "9/11",
  "sandy hook", "las vegas", "parkland", "pearl harbor", "jfk assassination",
  "mlk assassination", "rfk assassination", "jfk jr assassination", "kurt cobain assassination",
  "princess diana assassination", "michael jackson assassination", "heath ledger assassination", "robin williams assassination", "chester bennington assassination",
  "avicii assassination", "victims", "survivors", "witnesses", "cover-up", "conspiracy",
  "hoax", "fraud", "lie", "trick", "psyop", "mind control",
  "brainwashing", "sheeple", "mindless drones", "obedient slaves", "matrix",
  "simulation", "truman show", "gaslighting", "false reality", "fake news",
  "alternative facts", "deep state", "shadow government", "cabal", "elites",
  "globalists", "banksters", "war profiteers", "drug cartels", "human trafficking",
  "organ harvesting", "child sex slaves", "adrenochrome", "blood libel", "satanism",
  "luciferianism", "devil worship", "black magic", "voodoo", "necromancy",
  "occultism", "alchemy", "witchcraft", "sorcery", "paganism",
  "new age", "atlantis", "lemuria", "mu", "ancient aliens", "lost civilizations",
  "forbidden knowledge", "secret history", "hidden truths", "suppressed information",
  "disinformation", "misinformation", "fact checking", "debunking", "truthers",
  "conspiracy theorists", "dissidents", "heretics", "outcasts", "the enlightened",
  "the awakened", "the truth seekers", "the chosen ones", "the special ones",
  "the ones who know", "the ones who see", "the ones who understand", "the ones who believe",
  "the ones who are right", "the ones who are wrong", "the ones who are lost",
  "the ones who are found", "the ones who are saved", "the ones who are damned",
  "the ones who are living", "the ones who are dead", "the ones who are in between"
};

int main() {
  srand(time(NULL));

  int num_words = rand() % MAX_WORDS + 1;
  char conspiracy[MAX_CONSPIRACY_LEN];
  conspiracy[0] = '\0';

  for (int i = 0; i < num_words; i++) {
    int index = rand() % MAX_WORDS;
    strcat(conspiracy, words[index]);
    strcat(conspiracy, " ");
  }

  printf("%s\n", conspiracy);

  return 0;
}