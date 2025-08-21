//Code Llama-13B DATASET v1.0 Category: Typing Speed Test ; Style: medieval
// Medieval Typing Speed Test Program

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define constants
#define MAX_WORD_LENGTH 15
#define MIN_WORD_LENGTH 3
#define WORDS_PER_LINE 10
#define WORDS_PER_PAGE 50

// Define structs
typedef struct {
  char word[MAX_WORD_LENGTH];
  int length;
} Word;

typedef struct {
  Word words[WORDS_PER_LINE];
  int num_words;
} Line;

typedef struct {
  Line lines[WORDS_PER_PAGE];
  int num_lines;
} Page;

// Define functions
void generate_words(Page *page);
void display_page(Page *page);
void display_results(Page *page);

int main() {
  // Initialize variables
  Page page;
  int i, j, k;

  // Generate words
  generate_words(&page);

  // Display page
  display_page(&page);

  // Display results
  display_results(&page);

  return 0;
}

void generate_words(Page *page) {
  // Initialize variables
  int i, j, k;
  char word[MAX_WORD_LENGTH];

  // Generate words
  for (i = 0; i < WORDS_PER_PAGE; i++) {
    for (j = 0; j < WORDS_PER_LINE; j++) {
      page->lines[i].words[j].length = rand() % (MAX_WORD_LENGTH - MIN_WORD_LENGTH) + MIN_WORD_LENGTH;
      for (k = 0; k < page->lines[i].words[j].length; k++) {
        word[k] = 'a' + rand() % 26;
      }
      word[k] = '\0';
      strcpy(page->lines[i].words[j].word, word);
    }
  }
}

void display_page(Page *page) {
  // Initialize variables
  int i, j;

  // Display page
  for (i = 0; i < WORDS_PER_PAGE; i++) {
    for (j = 0; j < WORDS_PER_LINE; j++) {
      printf("%s ", page->lines[i].words[j].word);
    }
    printf("\n");
  }
}

void display_results(Page *page) {
  // Initialize variables
  int i, j, k;
  int total_words = 0;
  int total_chars = 0;

  // Calculate total words and chars
  for (i = 0; i < WORDS_PER_PAGE; i++) {
    for (j = 0; j < WORDS_PER_LINE; j++) {
      total_words++;
      total_chars += page->lines[i].words[j].length;
    }
  }

  // Display results
  printf("Total Words: %d\n", total_words);
  printf("Total Chars: %d\n", total_chars);
}