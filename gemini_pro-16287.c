//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define the arrays of conspiracy theories
char *subjects[] = {"the government", "the Illuminati", "aliens", "Big Pharma",
                    "the media", "the New World Order", "the Bilderberg Group",
                    "the Trilateral Commission", "the Council on Foreign Relations",
                    "the Federal Reserve", "the CIA", "the NSA", "the FBI", "the CDC",
                    "the WHO", "the UN", "the EU", "the IMF", "the World Bank",
                    "the Bilderbergers", "the Bohemian Grove", "the Skull and Bones",
                    "the Freemasons", "the Knights Templar", "the Rosicrucians",
                    "the Priory of Sion", "the Knights of Malta", "the Order of the Golden Dawn",
                    "the Thule Society", "the Vril Society", "the Ahnenerbe", "the Black Sun"};

char *actions[] = {"is controlling", "is suppressing", "is hiding", "is manipulating",
                    "is planning", "is plotting", "is scheming", "is conspiring",
                    "is covering up", "is lying about", "is manipulating",
                    "is deceiving", "is brainwashing", "is indoctrinating",
                    "is using mind control", "is drugging", "is poisoning",
                    "is irradiating", "is mind-controlling", "is brainwashing",
                    "is hypnotizing", "is implanting microchips", "is tracking",
                    "is monitoring", "is spying on", "is surveilling", "is censoring",
                    "is suppressing", "is banning", "is outlawing", "is criminalizing",
                    "is persecuting", "is hunting", "is hunting down", "is rounding up",
                    "is locking up", "is torturing", "is killing", "is exterminating",
                    "is eliminating", "is wiping out"};

char *goals[] = {"the world", "the truth", "our freedom", "our rights", "our minds",
                    "our bodies", "our souls", "our children", "our future",
                    "the planet", "the universe", "everything"};

// Generate a random conspiracy theory
char *generate_conspiracy_theory() {
  // Get a random subject
  int subject_index = rand() % (sizeof(subjects) / sizeof(char *));
  char *subject = subjects[subject_index];

  // Get a random action
  int action_index = rand() % (sizeof(actions) / sizeof(char *));
  char *action = actions[action_index];

  // Get a random goal
  int goal_index = rand() % (sizeof(goals) / sizeof(char *));
  char *goal = goals[goal_index];

  // Combine the subject, action, and goal into a conspiracy theory
  char *conspiracy_theory = malloc(strlen(subject) + strlen(action) + strlen(goal) + 3);
  sprintf(conspiracy_theory, "%s %s %s", subject, action, goal);

  // Return the conspiracy theory
  return conspiracy_theory;
}

// Print a random conspiracy theory
void print_conspiracy_theory() {
  // Generate a random conspiracy theory
  char *conspiracy_theory = generate_conspiracy_theory();

  // Print the conspiracy theory
  printf("%s\n", conspiracy_theory);

  // Free the memory allocated for the conspiracy theory
  free(conspiracy_theory);
}

int main() {
  // Set the random seed
  srand(time(NULL));

  // Print 10 random conspiracy theories
  for (int i = 0; i < 10; i++) {
    print_conspiracy_theory();
  }

  return 0;
}