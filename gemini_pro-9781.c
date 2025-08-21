//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

// Global variables
char *words[] = {"the", "quick", "brown", "fox", "jumps", "over", "the", "lazy", "dog"};
const int num_words = sizeof(words) / sizeof(char *);
const int word_len = 4;

// Player struct
typedef struct {
  char name[20];
  int score;
  int accuracy;
  int num_errors;
  time_t start_time;
} player;

// Thread function
void *player_thread(void *arg) {
  // Get player pointer
  player *p = (player *)arg;

  // Initialize variables
  int num_correct = 0;
  int num_incorrect = 0;
  char input[word_len + 1];

  // Start timer
  p->start_time = time(NULL);

  // Loop until game is over
  while (1) {
    // Get a random word
    int word_idx = rand() % num_words;
    char *word = words[word_idx];

    // Display the word
    printf("%s\n", word);

    // Get user input
    scanf("%s", input);

    // Check if input is correct
    if (strcmp(input, word) == 0) {
      num_correct++;
    } else {
      num_incorrect++;
    }

    // Check if game is over
    if (time(NULL) - p->start_time >= 60) {
      break;
    }
  }

  // Calculate score and accuracy
  p->score = num_correct * 100;
  p->accuracy = (num_correct * 100) / (num_correct + num_incorrect);
  p->num_errors = num_incorrect;

  // Exit thread
  pthread_exit(NULL);
}

// Main function
int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Create players
  player players[2];
  strcpy(players[0].name, "Player 1");
  strcpy(players[1].name, "Player 2");

  // Create threads
  pthread_t threads[2];
  pthread_create(&threads[0], NULL, player_thread, &players[0]);
  pthread_create(&threads[1], NULL, player_thread, &players[1]);

  // Wait for threads to finish
  pthread_join(threads[0], NULL);
  pthread_join(threads[1], NULL);

  // Display results
  printf("Player 1:\n");
  printf("  Score: %d\n", players[0].score);
  printf("  Accuracy: %d%%\n", players[0].accuracy);
  printf("  Errors: %d\n", players[0].num_errors);

  printf("Player 2:\n");
  printf("  Score: %d\n", players[1].score);
  printf("  Accuracy: %d%%\n", players[1].accuracy);
  printf("  Errors: %d\n", players[1].num_errors);

  return 0;
}