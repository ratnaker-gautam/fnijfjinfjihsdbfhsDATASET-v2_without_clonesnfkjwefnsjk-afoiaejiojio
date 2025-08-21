//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define BUFFER_SIZE 1024
#define MAX_WORDS 100

char *words[MAX_WORDS];
int num_words;

void load_words() {
  FILE *fp = fopen("words.txt", "r");
  if (fp == NULL) {
    perror("Error opening words.txt");
    exit(EXIT_FAILURE);
  }

  char buffer[BUFFER_SIZE];
  while (fgets(buffer, BUFFER_SIZE, fp) != NULL) {
    char *word = strtok(buffer, "\n");
    if (word != NULL) {
      words[num_words++] = strdup(word);
    }
  }

  fclose(fp);
}

void unload_words() {
  for (int i = 0; i < num_words; i++) {
    free(words[i]);
  }
}

void print_words() {
  for (int i = 0; i < num_words; i++) {
    printf("%s\n", words[i]);
  }
}

void test_typing_speed() {
  time_t start_time = time(NULL);

  char input[BUFFER_SIZE];
  printf("Start typing:\n");
  fgets(input, BUFFER_SIZE, stdin);

  time_t end_time = time(NULL);

  int num_chars = strlen(input);
  int num_seconds = end_time - start_time;
  float wpm = (float)num_chars / 5 / num_seconds;

  printf("Your typing speed is %f WPM.\n", wpm);
}

int main() {
  load_words();
  print_words();
  test_typing_speed();
  unload_words();

  return 0;
}