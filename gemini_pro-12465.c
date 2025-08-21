//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// list of conspiracy theories
char *conspiracy_theories[] = {
  "The moon landing was faked.",
  "JFK was assassinated by the CIA.",
  "9/11 was an inside job.",
  "The Earth is flat.",
  "Aliens are real.",
  "The government is spying on us.",
  "Bigfoot exists.",
  "The Loch Ness Monster is real.",
  "The Illuminati are controlling the world.",
  "The New World Order is coming.",
  "The end of the world is near."
};

// list of evidence
char *evidence[] = {
  "There are no stars in the moon landing photos.",
  "JFK's head was blown off from the front.",
  "The Twin Towers collapsed too quickly.",
  "The Earth's shadow on the moon is round.",
  "Crop circles are made by aliens.",
  "The NSA has been caught spying on Americans.",
  "There are footprints in the snow that don't belong to any known animal.",
  "The Loch Ness Monster has been seen by multiple witnesses.",
  "The Illuminati symbol is hidden in the dollar bill.",
  "The New World Order is mentioned in the Bible.",
  "The Mayan calendar predicted the end of the world in 2012."
};

// list of sources
char *sources[] = {
  "David Icke",
  "Alex Jones",
  "Zecharia Sitchin",
  "The X-Files",
  "The History Channel",
  "The Daily Mail",
  "The National Enquirer",
  "The Weekly World News",
  "Coast to Coast AM",
  "rense.com",
  "abovetopsecret.com"
};

// main function
int main(void) {
  // seed the random number generator
  srand(time(NULL));

  // generate a random conspiracy theory
  char *conspiracy_theory = conspiracy_theories[rand() % 11];

  // generate a random piece of evidence
  char *evidence_item = evidence[rand() % 11];

  // generate a random source
  char *source = sources[rand() % 11];

  // print the conspiracy theory
  printf("CONSPIRACY THEORY: %s\n", conspiracy_theory);

  // print the evidence
  printf("EVIDENCE: %s\n", evidence_item);

  // print the source
  printf("SOURCE: %s\n", source);

  return 0;
}