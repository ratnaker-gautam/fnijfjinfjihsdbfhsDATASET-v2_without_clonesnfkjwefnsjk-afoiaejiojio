//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STRINGS 100
#define MAX_LENGTH 100

char *strings[MAX_STRINGS];
int lengths[MAX_STRINGS];

void init_strings() {
  strings[0] = "the government";
  lengths[0] = strlen(strings[0]);
  strings[1] = "the Illuminati";
  lengths[1] = strlen(strings[1]);
  strings[2] = "aliens";
  lengths[2] = strlen(strings[2]);
  strings[3] = "Big Pharma";
  lengths[3] = strlen(strings[3]);
  strings[4] = "the New World Order";
  lengths[4] = strlen(strings[4]);
  strings[5] = "the Rothschilds";
  lengths[5] = strlen(strings[5]);
  strings[6] = "the Bilderberg Group";
  lengths[6] = strlen(strings[6]);
  strings[7] = "the Trilateral Commission";
  lengths[7] = strlen(strings[7]);
  strings[8] = "the Council on Foreign Relations";
  lengths[8] = strlen(strings[8]);
  strings[9] = "the World Economic Forum";
  lengths[9] = strlen(strings[9]);
}

char *generate_conspiracy_theory() {
  int num_strings = rand() % MAX_STRINGS;
  int total_length = 0;
  for (int i = 0; i < num_strings; i++) {
    total_length += lengths[i] + 1;
  }
  char *conspiracy_theory = malloc(total_length);
  int offset = 0;
  for (int i = 0; i < num_strings; i++) {
    memcpy(conspiracy_theory + offset, strings[i], lengths[i]);
    offset += lengths[i];
    conspiracy_theory[offset++] = ' ';
  }
  conspiracy_theory[total_length - 1] = '\0';
  return conspiracy_theory;
}

int main() {
  srand(time(NULL));
  init_strings();
  char *conspiracy_theory = generate_conspiracy_theory();
  printf("%s\n", conspiracy_theory);
  free(conspiracy_theory);
  return 0;
}