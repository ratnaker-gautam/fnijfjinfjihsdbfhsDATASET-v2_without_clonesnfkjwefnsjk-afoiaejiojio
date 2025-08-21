//MISTRAL-7B DATASET v1.0 Category: Ebook reader ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

// Maximum length of a line in the eBook file
#define MAX_LINE_LENGTH 1024

// Function to check if a given character is a letter or a digit
int is_alphanumeric(int c) {
  return isalpha(c) || isdigit(c);
}

// Function to capitalize the first letter of a word
void capitalize_first_letter(char *word) {
  if (strlen(word) > 0 && !isdigit(word[0])) {
    word[0] = toupper(word[0]);
  }
}

// Function to split a line into words and store them in an array
void split_line(char line[], char words[], int *num_words) {
  int i = 0, j = 0, word_length = 0;
  char current_word[MAX_LINE_LENGTH];

  while (i < strlen(line)) {
    if (isspace(line[i])) {
      if (word_length > 0) {
        words[j++] = '\0';
        strcpy(current_word, words);
        strcpy(words + j, current_word);
        j += strlen(current_word) + 1;
        *num_words += 1;
        word_length = 0;
      }
    } else if (is_alphanumeric(line[i])) {
      current_word[word_length++] = line[i];
    }
    i++;
  }

  if (word_length > 0) {
    words[j++] = '\0';
    strcpy(current_word, words);
    strcpy(words + j, current_word);
    j += strlen(current_word) + 1;
    *num_words += 1;
  }
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <ebook_file>\n", argv[0]);
    return 1;
  }

  int fd = open(argv[1], O_RDONLY);
  if (fd < 0) {
    perror("Error opening file");
    return 1;
  }

  char line[MAX_LINE_LENGTH];
  char words[MAX_LINE_LENGTH][MAX_LINE_LENGTH];
  int num_words;

  while (read(fd, line, sizeof(line)) > 0) {
    split_line(line, words, &num_words);

    for (int i = 0; i < num_words; i++) {
      capitalize_first_letter(words[i]);
      printf("%s ", words[i]);
    }

    printf("\n");
  }

  close(fd);

  return 0;
}