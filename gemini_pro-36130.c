//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
  char word[MAX_WORD_LENGTH + 1];
  int count;
} Word;

Word dictionary[MAX_WORDS];
int num_words = 0;

void load_dictionary() {
  FILE *file = fopen("dictionary.txt", "r");
  if (file == NULL) {
    perror("Error opening dictionary file");
    exit(1);
  }

  char line[MAX_WORD_LENGTH + 1];
  while (fgets(line, sizeof(line), file)) {
    line[strcspn(line, "\r\n")] = 0;  // Remove newline character

    if (num_words < MAX_WORDS) {
      strcpy(dictionary[num_words].word, line);
      dictionary[num_words].count = 0;
      num_words++;
    }
  }

  fclose(file);
}

int compare_words(const void *a, const void *b) {
  Word *word1 = (Word *)a;
  Word *word2 = (Word *)b;

  return strcmp(word1->word, word2->word);
}

int binary_search(char *word) {
  int low = 0;
  int high = num_words - 1;

  while (low <= high) {
    int mid = (low + high) / 2;
    int comparison = strcmp(word, dictionary[mid].word);

    if (comparison == 0) {
      return mid;
    } else if (comparison < 0) {
      high = mid - 1;
    } else {
      low = mid + 1;
    }
  }

  return -1;
}

int main() {
  load_dictionary();

  char input[MAX_WORD_LENGTH + 1];
  int misspelled_words = 0;

  printf("Enter a sentence or paragraph to check for spelling errors:\n");
  scanf("%[^\n]%*c", input);

  char *word = strtok(input, " ,.-!?");
  while (word) {
    for (int i = 0; i < strlen(word); i++) {
      word[i] = tolower(word[i]);
    }

    int index = binary_search(word);
    if (index == -1) {
      printf("The word \"%s\" is not in the dictionary.\n", word);
      misspelled_words++;
    } else {
      dictionary[index].count++;
    }

    word = strtok(NULL, " ,.-!?");
  }

  if (misspelled_words == 0) {
    printf("No spelling errors found. Thank you for your kind words!\n");
  } else {
    printf("Found %d misspelled words. Please review and correct them.\n", misspelled_words);
  }

  return 0;
}