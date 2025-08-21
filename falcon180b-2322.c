//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

char words[MAX_WORDS][MAX_WORD_LENGTH];
int num_words;

void load_words(char* filename) {
  FILE* fp = fopen(filename, "r");
  if (fp == NULL) {
    printf("Error: could not open file %s\n", filename);
    exit(1);
  }

  char line[MAX_WORD_LENGTH];
  while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
    line[strcspn(line, "\n")] = '\0';
    strcpy(words[num_words], line);
    num_words++;
  }

  fclose(fp);
}

int main() {
  srand(time(NULL));

  load_words("words.txt");

  printf("Welcome to the Typing Speed Test!\n");
  printf("You will be typing the following words:\n");

  for (int i = 0; i < num_words; i++) {
    printf("%s ", words[i]);
  }

  printf("\nPress enter to start the test:\n");
  getchar();

  long int start_time = clock();
  int correct_words = 0;

  while (1) {
    char input[MAX_WORD_LENGTH];
    printf("Type the following word: ");
    scanf("%s", input);

    if (strcmp(input, words[rand() % num_words]) == 0) {
      correct_words++;
    } else {
      printf("Incorrect!\n");
    }

    if (correct_words == num_words) {
      printf("Congratulations! You have completed the test!\n");
      break;
    }
  }

  long int end_time = clock();
  long int elapsed_time = end_time - start_time;
  double speed = (double)num_words / (elapsed_time / CLOCKS_PER_SEC);

  printf("You typed %d words correctly in %.2f seconds.\n", correct_words, elapsed_time / CLOCKS_PER_SEC);
  printf("Your typing speed is %.2f words per second.\n", speed);

  return 0;
}