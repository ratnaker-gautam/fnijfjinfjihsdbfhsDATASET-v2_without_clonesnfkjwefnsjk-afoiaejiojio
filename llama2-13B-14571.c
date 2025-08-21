//LLAMA2-13B DATASET v1.0 Category: Audio processing ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024

// Define the happy sounds
#define HAPPY_SOUND1 "Happy Birthday to You"
#define HAPPY_SOUND2 "YMCA"
#define HAPPY_SOUND3 "Happy Little Tree"

// Define the happy words
#define HAPPY_WORDS "Happy, Fun, Joy, Celebration"

// Define the audio buffers
float happyBuff1[BUFFER_SIZE];
float happyBuff2[BUFFER_SIZE];
float happyBuff3[BUFFER_SIZE];

// Define the current happy sound
int currentHappySound = 0;

void initHappySounds() {
  // Initialize the happy sounds
  for (int i = 0; i < BUFFER_SIZE; i++) {
    happyBuff1[i] = (float)HAPPY_SOUND1[i % strlen(HAPPY_SOUND1)];
    happyBuff2[i] = (float)HAPPY_SOUND2[i % strlen(HAPPY_SOUND2)];
    happyBuff3[i] = (float)HAPPY_SOUND3[i % strlen(HAPPY_SOUND3)];
  }
}

void playHappySound() {
  // Play the current happy sound
  for (int i = 0; i < BUFFER_SIZE; i++) {
    printf("%f ", happyBuff1[i]);
  }
  printf("\n");
  currentHappySound++;
  if (currentHappySound >= strlen(HAPPY_SOUND1)) {
    currentHappySound = 0;
  }
  playHappySound();
}

int main() {
  // Initialize the happy sounds
  initHappySounds();

  // Play the happy sounds forever
  while (1) {
    playHappySound();
  }

  return 0;
}