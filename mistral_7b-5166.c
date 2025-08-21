//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Conspiracy theory keywords
const char *conspiracy_theories[] = {
  "The Moon landing was faked",
  "The Illuminati controls the world",
  "9/11 was an inside job",
  "The government is hiding extraterrestrial life",
  "The Rothschilds control the world's money",
  "The Bilderberg Group manipulates world events",
  "Vaccines cause autism",
  "The pyramids were built by aliens",
  "The Paul is Dead theory",
  "The flat Earth theory"
};

const char *evidences[] = {
  "An asteroid hit the Moon during the landing",
  "The Illuminati symbol is everywhere",
  "Building 7 collapsed before the planes hit the towers",
  "The Moon landing footage is full of inconsistencies",
  "The Rothschilds have been in power for centuries",
  "The Bilderberg Group meets in secret every year",
  "Thimerosal in vaccines is toxic",
  "The pyramids align with the stars",
  "Paul McCartney looks different in later photos",
  "The Earth is flat and the government knows it"
};

int main() {
  srand(time(NULL));
  int i, j;

  printf("Conspiracy Theory Generator v1.0\n");
  printf("-------------------------------");
  printf("\n\n");

  printf("Theory: %s\n", conspiracy_theories[rand() % 10]);
  printf("Evidence: %s\n", evidences[rand() % 10]);

  // Print additional evidence
  for (i = 0; i < 3; i++) {
    j = rand() % 10;
    printf("\n%s: %s\n", conspiracy_theories[j], evidences[j]);
  }

  return 0;
}