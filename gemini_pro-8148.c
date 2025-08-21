//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of characters in a word
#define MAX_WORD_LENGTH 20

// Define the maximum number of words in a sentence
#define MAX_SENTENCE_LENGTH 100

// Define the maximum number of sentences in a paragraph
#define MAX_PARAGRAPH_LENGTH 10

// Define the maximum number of paragraphs in a test
#define MAX_TEST_LENGTH 10

// Declare the global variables
char test_paragraph[MAX_TEST_LENGTH][MAX_PARAGRAPH_LENGTH][MAX_SENTENCE_LENGTH][MAX_WORD_LENGTH];
int test_paragraph_length;
int test_word_count;
int test_character_count;
int test_start_time;
int test_end_time;

// Declare the function prototypes
void generate_test_paragraph();
void print_test_paragraph();
void start_test();
void end_test();
void calculate_results();

// Define the main function
int main() {
  // Generate the test paragraph
  generate_test_paragraph();

  // Print the test paragraph
  print_test_paragraph();

  // Start the test
  start_test();

  // End the test
  end_test();

  // Calculate the results
  calculate_results();

  // Print the results
  printf("Your typing speed is %d words per minute.\n", test_word_count / ((test_end_time - test_start_time) / 60));

  return 0;
}

// Define the generate_test_paragraph function
void generate_test_paragraph() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate the test paragraph
  for (int i = 0; i < MAX_TEST_LENGTH; i++) {
    for (int j = 0; j < MAX_PARAGRAPH_LENGTH; j++) {
      for (int k = 0; k < MAX_SENTENCE_LENGTH; k++) {
        for (int l = 0; l < MAX_WORD_LENGTH; l++) {
          test_paragraph[i][j][k][l] = 'a' + rand() % 26;
        }
      }
    }
  }

  // Calculate the test paragraph length
  test_paragraph_length = strlen(test_paragraph);

  // Calculate the test word count
  test_word_count = 0;
  for (int i = 0; i < test_paragraph_length; i++) {
    if (test_paragraph[i] == ' ') {
      test_word_count++;
    }
  }

  // Calculate the test character count
  test_character_count = 0;
  for (int i = 0; i < test_paragraph_length; i++) {
    if (test_paragraph[i] != ' ') {
      test_character_count++;
    }
  }
}

// Define the print_test_paragraph function
void print_test_paragraph() {
  // Print the test paragraph
  for (int i = 0; i < test_paragraph_length; i++) {
    printf("%c", test_paragraph[i]);
  }
}

// Define the start_test function
void start_test() {
  // Get the current time
  test_start_time = time(NULL);
}

// Define the end_test function
void end_test() {
  // Get the current time
  test_end_time = time(NULL);
}

// Define the calculate_results function
void calculate_results() {
  // Calculate the typing speed
  int typing_speed = test_word_count / ((test_end_time - test_start_time) / 60);

  // Print the results
  printf("Your typing speed is %d words per minute.\n", typing_speed);
}