//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// An array of possible suspects
char *suspects[] = {
  "Moriarty",
  "Irene Adler",
  "Mycroft Holmes",
  "Lestrade",
  "Mrs. Hudson",
  "Dr. Watson"
};

// An array of possible motives
char *motives[] = {
  "Revenge",
  "Money",
  "Power",
  "Jealousy",
  "Love",
  "Insanity"
};

// An array of possible methods
char *methods[] = {
  "Poison",
  "Gunshot",
  "Stabbing",
  "Strangulation",
  "Drowning",
  "Accident"
};

// A function to generate a random conspiracy theory
char *generate_conspiracy_theory() {
  // Seed the random number generator
  srand(time(NULL));

  // Get a random suspect
  char *suspect = suspects[rand() % 6];

  // Get a random motive
  char *motive = motives[rand() % 6];

  // Get a random method
  char *method = methods[rand() % 6];

  // Generate the conspiracy theory
  char *conspiracy_theory = malloc(256);
  sprintf(conspiracy_theory, "Sherlock Holmes believes that %s is the mastermind behind the recent murder of %s. The motive for the murder is %s and the method used was %s.", suspect, method, motive);

  // Return the conspiracy theory
  return conspiracy_theory;
}

// The main function
int main() {
  // Generate a random conspiracy theory
  char *conspiracy_theory = generate_conspiracy_theory();

  // Print the conspiracy theory
  printf("%s", conspiracy_theory);

  // Free the memory allocated for the conspiracy theory
  free(conspiracy_theory);

  return 0;
}