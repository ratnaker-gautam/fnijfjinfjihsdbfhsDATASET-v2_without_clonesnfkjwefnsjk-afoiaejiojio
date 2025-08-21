//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_WORDS 100
#define NUM_CONSPIRACIES 10

char *words[] = {
  "aliens", "government", "illuminati", "new world order", "reptilians", "secret societies",
  "chemtrails", "fluoride", "vaccines", "climate change", "flat earth", "moon landing",
  "9/11", "JFK assassination", "Area 51", "Bigfoot", "Loch Ness Monster", "Atlantis",
  "ancient aliens", "time travel", "teleportation", "mind control", "psychic powers", "remote viewing",
  "crop circles", "pyramid power", "crystal healing", "alternative medicine", "homeopathy", "anti-vaxxers",
  "flat earthers", "moon hoaxers", "9/11 truthers", "JFK conspiracy theorists", "Area 51 believers",
  "Bigfoot hunters", "Loch Ness Monster enthusiasts", "Atlantis seekers", "ancient alien theorists",
  "time travelers", "teleporters", "mind controllers", "psychics", "remote viewers", "crop circle makers",
  "pyramid power users", "crystal healers", "alternative medicine advocates", "homeopaths", "anti-vaxxers",
  "flat earthers", "moon hoaxers", "9/11 truthers", "JFK conspiracy theorists", "Area 51 believers",
  "Bigfoot hunters", "Loch Ness Monster enthusiasts", "Atlantis seekers", "ancient alien theorists",
  "time travelers", "teleporters", "mind controllers", "psychics", "remote viewers", "crop circle makers",
  "pyramid power users", "crystal healers", "alternative medicine advocates", "homeopaths", "anti-vaxxers",
  "flat earthers", "moon hoaxers", "9/11 truthers", "JFK conspiracy theorists", "Area 51 believers",
  "Bigfoot hunters", "Loch Ness Monster enthusiasts", "Atlantis seekers", "ancient alien theorists",
  "time travelers", "teleporters", "mind controllers", "psychics", "remote viewers", "crop circle makers",
  "pyramid power users", "crystal healers", "alternative medicine advocates", "homeopaths", "anti-vaxxers",
  "flat earthers", "moon hoaxers", "9/11 truthers", "JFK conspiracy theorists", "Area 51 believers",
  "Bigfoot hunters", "Loch Ness Monster enthusiasts", "Atlantis seekers", "ancient alien theorists",
  "time travelers", "teleporters", "mind controllers", "psychics", "remote viewers", "crop circle makers",
  "pyramid power users", "crystal healers", "alternative medicine advocates", "homeopaths", "anti-vaxxers"
};

char *conspiracies[] = {
  "The government is secretly controlled by aliens.",
  "The illuminati are a secret society that controls the world.",
  "The new world order is a plan to create a one-world government.",
  "Reptilians are a race of shape-shifting aliens that control the world.",
  "Secret societies are controlling the world behind the scenes.",
  "Chemtrails are being sprayed by the government to control the population.",
  "Fluoride is being added to water to make people docile.",
  "Vaccines are causing autism.",
  "Climate change is a hoax created by the government.",
  "The earth is flat."
};

int main() {
  // Seed the random number generator.
  srand(time(NULL));

  // Generate a random conspiracy theory.
  char *conspiracy = conspiracies[rand() % NUM_CONSPIRACIES];

  // Generate a random list of words.
  char *words_list[NUM_WORDS];
  for (int i = 0; i < NUM_WORDS; i++) {
    words_list[i] = words[rand() % NUM_WORDS];
  }

  // Print the conspiracy theory.
  printf("%s", conspiracy);

  // Print the list of words.
  for (int i = 0; i < NUM_WORDS; i++) {
    printf(" %s", words_list[i]);
  }

  // Print a newline.
  printf("\n");

  return 0;
}