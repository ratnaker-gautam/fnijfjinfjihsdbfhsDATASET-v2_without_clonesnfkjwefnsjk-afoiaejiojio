//GEMINI-pro DATASET v1.0 Category: Cat Language Translator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the main characters
struct character {
  char *name;
  char *family;
  char *love;
};

// Create the main characters
struct character romeo = {"Romeo", "Montague", "Juliet"};
struct character juliet = {"Juliet", "Capulet", "Romeo"};

// Define the supporting characters
struct character friar_laurence = {"Friar Laurence", "Church", NULL};
struct character nurse = {"Nurse", "Capulet", "Juliet"};
struct character tybalt = {"Tybalt", "Capulet", "Juliet"};

// Define the play's setting
struct setting {
  char *location;
  char *time;
};

// Create the play's setting
struct setting verona = {"Verona", "16th century"};

// Define the play's plot
struct plot {
  char *summary;
  char *ending;
};

// Create the play's plot
struct plot love_and_death = {"A love story between two young people from rival families that ends in tragedy", "Both Romeo and Juliet die"};

// Print the play's title
void print_title() {
  printf("Romeo and Juliet\n");
}

// Print the play's setting
void print_setting() {
  printf("Setting: %s, %s\n", verona.location, verona.time);
}

// Print the play's plot
void print_plot() {
  printf("Plot: %s\n", love_and_death.summary);
}

// Print the play's characters
void print_characters() {
  printf("Characters:\n");
  printf("  Romeo: %s (%s)\n", romeo.name, romeo.family);
  printf("  Juliet: %s (%s)\n", juliet.name, juliet.family);
  printf("  Friar Laurence: %s (%s)\n", friar_laurence.name, friar_laurence.family);
  printf("  Nurse: %s (%s)\n", nurse.name, nurse.family);
  printf("  Tybalt: %s (%s)\n", tybalt.name, tybalt.family);
}

// Print the play's ending
void print_ending() {
  printf("Ending: %s\n", love_and_death.ending);
}

// Main function
int main() {
  // Print the play's title
  print_title();

  // Print the play's setting
  print_setting();

  // Print the play's plot
  print_plot();

  // Print the play's characters
  print_characters();

  // Print the play's ending
  print_ending();

  return 0;
}