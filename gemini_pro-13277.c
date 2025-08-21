//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Array of possible subjects
char *subjects[] = {
  "vaccines",
  "climate change",
  "9/11",
  "JFK assassination",
  "moon landing",
  "flat earth",
  "illuminati",
  "new world order",
  "lizard people",
  "chemtrails",
  "fake news",
  "deep state",
  "shadow government",
  "alien abductions",
  "Bigfoot",
  "Nessie"
};

// Array of possible verbs
char *verbs[] = {
  "are",
  "were",
  "have been",
  "are being",
  "will be",
  "have been used to",
  "are being used to",
  "will be used to"
};

// Array of possible objects
char *objects[] = {
  "control",
  "manipulate",
  "suppress",
  "hide",
  "cover up",
  "distract from",
  "create fear",
  "spread propaganda",
  "indoctrinate",
  "brainwash",
  "divide and conquer",
  "exploit",
  "profit from",
  "enslave",
  "destroy"
};

// Array of possible groups
char *groups[] = {
  "the government",
  "the elite",
  "the media",
  "the Illuminati",
  "the New World Order",
  "the lizard people",
  "the deep state",
  "the shadow government",
  "the aliens",
  "Bigfoot",
  "Nessie",
  "the devil",
  "the communists",
  "the capitalists",
  "the Zionists"
};

// Function to generate a random conspiracy theory
char *generate_conspiracy_theory() {
  // Get a random subject
  char *subject = subjects[rand() % (sizeof(subjects) / sizeof(char *))];

  // Get a random verb
  char *verb = verbs[rand() % (sizeof(verbs) / sizeof(char *))];

  // Get a random object
  char *object = objects[rand() % (sizeof(objects) / sizeof(char *))];

  // Get a random group
  char *group = groups[rand() % (sizeof(groups) / sizeof(char *))];

  // Create the conspiracy theory
  char *conspiracy_theory = malloc(256);
  sprintf(conspiracy_theory, "%s %s %s by %s to %s.", subject, verb, object, group);

  // Return the conspiracy theory
  return conspiracy_theory;
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random conspiracy theory
  char *conspiracy_theory = generate_conspiracy_theory();

  // Print the conspiracy theory
  printf("%s\n", conspiracy_theory);

  // Free the memory allocated for the conspiracy theory
  free(conspiracy_theory);

  return 0;
}