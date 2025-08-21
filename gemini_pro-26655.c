//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the possible conspiracy theories
char *theories[] = {"The government is controlling the weather",
                    "Aliens are living among us",
                    "The moon landing was faked",
                    "The world is flat",
                    "Time travel is possible",
                    "We are living in a simulation",
                    "The Illuminati is controlling the world",
                    "The CIA is behind the JFK assassination",
                    "Princess Diana was murdered by the royal family",
                    "9/11 was an inside job"};

// Define the possible evidence
char *evidence[] = {"Secret documents",
                    "Eyewitness accounts",
                    "Unexplained phenomena",
                    "Coincidences that are too strange to be true",
                    "Logic and reason",
                    "The Bible",
                    "The internet",
                    "Your gut feeling",
                    "A dream you had",
                    "A message from outer space"};

// Define the possible conclusions
char *conclusions[] = {"It's all true!",
                    "It's all a lie!",
                    "The truth is somewhere in between",
                    "I don't know what to believe",
                    "I need more evidence",
                    "This is all just too confusing",
                    "I'm not sure if I want to know the truth",
                    "I'm going to go back to sleep now",
                    "I'm going to watch some TV",
                    "I'm going to read a book"};

// Generate a random conspiracy theory
char *generate_theory() {
  return theories[rand() % 10];
}

// Generate a random piece of evidence
char *generate_evidence() {
  return evidence[rand() % 10];
}

// Generate a random conclusion
char *generate_conclusion() {
  return conclusions[rand() % 10];
}

// Print the conspiracy theory
void print_theory(char *theory, char *evidence, char *conclusion) {
  printf("Conspiracy Theory: %s\n", theory);
  printf("Evidence: %s\n", evidence);
  printf("Conclusion: %s\n", conclusion);
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random conspiracy theory
  char *theory = generate_theory();

  // Generate a random piece of evidence
  char *evidence = generate_evidence();

  // Generate a random conclusion
  char *conclusion = generate_conclusion();

  // Print the conspiracy theory
  print_theory(theory, evidence, conclusion);

  return 0;
}