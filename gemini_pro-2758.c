//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4

typedef struct {
  char *conspiracy_theory;
  int length;
} conspiracy_theory_t;

conspiracy_theory_t conspiracy_theories[] = {
  { "The moon landing was faked.", 24 },
  { "The Earth is flat.", 15 },
  { "Aliens are among us.", 19 },
  { "The government is hiding the truth about UFOs.", 40 },
  { "The Illuminati controls the world.", 30 },
  { "Chemtrails are being used to control the population.", 42 },
  { "The Bilderberg Group is a secret society that runs the world.", 50 },
  { "The New World Order is coming.", 25 },
  { "The Rothschilds are the richest family in the world and control the global economy.", 70 },
  { "The Federal Reserve is a private bank that controls the American economy.", 60 },
  { "The CIA is involved in drug trafficking.", 33 },
  { "The NSA is spying on American citizens.", 30 },
  { "The FBI is corrupt.", 15 },
  { "The police are racist.", 17 },
  { "The media is biased.", 15 },
  { "The pharmaceutical industry is hiding the truth about the dangers of vaccines.", 60 },
  { "The food industry is poisoning us.", 28 },
  { "The water supply is contaminated.", 25 },
  { "The air we breathe is toxic.", 25 }
};

void *generate_conspiracy_theory(void *args) {
  conspiracy_theory_t *conspiracy_theory = (conspiracy_theory_t *)args;

  // Get a random number between 0 and the length of the conspiracy theory
  int random_number = rand() % conspiracy_theory->length;

  // Print the random conspiracy theory
  printf("%s\n", conspiracy_theory->conspiracy_theory + random_number);

  return NULL;
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create a thread pool
  pthread_t threads[NUM_THREADS];

  // Create the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, generate_conspiracy_theory, &conspiracy_theories[i]);
  }

  // Join the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  return 0;
}