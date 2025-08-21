//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char **argv) {
  // Let's rock and roll! Get ready for the typing speed challenge!
  printf("Welcome to the Typing Speed Test! Prepare your fingers for a wild ride!\n");
  printf("Instructions: Type the words that appear on the screen as fast and accurately as you can.\n");
  printf("Press any key to start the test. Buckle up, typing maestro!\n");
  getchar(); // Wait for the user to start

  // Time to unleash the typing fury!
  int words_per_minute;
  int total_words = 0;
  int correct_words = 0;
  int elapsed_seconds = 0;
  time_t start_time = time(NULL); // Mark the start of the test

  // Let's generate some thrilling words for you to type!
  char words[1000][50];
  srand(time(NULL)); // Initialize the random seed for extra excitement
  for (int i = 0; i < 1000; i++) {
    int word_length = rand() % 10 + 1; // Words with varying lengths for a touch of challenge
    for (int j = 0; j < word_length; j++) {
      words[i][j] = (rand() % 26) + 'a'; // Random lowercase letters
    }
    words[i][word_length] = '\0'; // Null-terminate the word
  }

  // Ready, set, type!
  int word_index = 0;
  while (elapsed_seconds < 60) { // Give you a minute to show off your typing skills
    printf("%s", words[word_index]); // Display the next word
    char typed_word[50];
    scanf("%s", typed_word); // Read the user's input
    if (strcmp(typed_word, words[word_index]) == 0) { // Check if the typed word is correct
      correct_words++; // You got it right!
    }
    total_words++; // Count every word you type, right or wrong
    word_index++; // Move on to the next word

    elapsed_seconds = time(NULL) - start_time; // Keep track of the elapsed time
  }

  // The test is over! Time to calculate your typing speed.
  words_per_minute = (correct_words * 60) / elapsed_seconds;
  printf("\nYour typing speed: %d words per minute\n", words_per_minute);
  printf("Total words typed: %d\n", total_words);
  printf("Correct words: %d\n", correct_words);
  printf("Accuracy: %.2f%%\n", (float)correct_words / total_words * 100);

  // Let's wrap it up with some enthusiasm!
  if (words_per_minute >= 100) {
    printf("Wow! You're a typing ninja! Keep up the awesome work!\n");
  } else if (words_per_minute >= 50) {
    printf("Not bad! You type like lightning! With a little practice, you'll be even faster.\n");
  } else {
    printf("Hey, don't give up! Practice makes perfect. You'll get there.\n");
  }

  return 0;
}