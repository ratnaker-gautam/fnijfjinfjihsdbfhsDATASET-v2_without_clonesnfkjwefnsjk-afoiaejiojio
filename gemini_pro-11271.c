//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert a string to uppercase
void toUpper(char *str) {
  for (int i = 0; str[i]; i++) {
    str[i] = toupper(str[i]);
  }
}

// Function to convert a string to lowercase
void toLower(char *str) {
  for (int i = 0; str[i]; i++) {
    str[i] = tolower(str[i]);
  }
}

// Function to reverse a string
void reverse(char *str) {
  int len = strlen(str);
  for (int i = 0; i < len / 2; i++) {
    char temp = str[i];
    str[i] = str[len - i - 1];
    str[len - i - 1] = temp;
  }
}

// Function to count the number of vowels in a string
int countVowels(char *str) {
  int count = 0;
  for (int i = 0; str[i]; i++) {
    if (str[i] == 'a' || str[i] == 'e' || str[i] == 'i' ||
        str[i] == 'o' || str[i] == 'u' || str[i] == 'A' ||
        str[i] == 'E' || str[i] == 'I' || str[i] == 'O' ||
        str[i] == 'U') {
      count++;
    }
  }
  return count;
}

// Function to count the number of consonants in a string
int countConsonants(char *str) {
  int count = 0;
  for (int i = 0; str[i]; i++) {
    if (str[i] >= 'a' && str[i] <= 'z' || str[i] >= 'A' && str[i] <= 'Z') {
      if (!(str[i] == 'a' || str[i] == 'e' || str[i] == 'i' ||
            str[i] == 'o' || str[i] == 'u' || str[i] == 'A' ||
            str[i] == 'E' || str[i] == 'I' || str[i] == 'O' ||
            str[i] == 'U')) {
        count++;
      }
    }
  }
  return count;
}

// Function to count the number of words in a string
int countWords(char *str) {
  int count = 0;
  for (int i = 0; str[i]; i++) {
    if (str[i] == ' ') {
      count++;
    }
  }
  return count + 1;
}

// Function to find the longest word in a string
char *longestWord(char *str) {
  char *longest = NULL;
  int len = 0;
  char *word = strtok(str, " ");
  while (word != NULL) {
    int wordLen = strlen(word);
    if (wordLen > len) {
      len = wordLen;
      longest = word;
    }
    word = strtok(NULL, " ");
  }
  return longest;
}

int main() {
  char str[] = "The quick brown fox jumps over the lazy dog";

  printf("Original string: %s\n", str);

  printf("Uppercase: ");
  toUpper(str);
  printf("%s\n", str);

  printf("Lowercase: ");
  toLower(str);
  printf("%s\n", str);

  printf("Reversed: ");
  reverse(str);
  printf("%s\n", str);

  printf("Number of vowels: %d\n", countVowels(str));
  printf("Number of consonants: %d\n", countConsonants(str));
  printf("Number of words: %d\n", countWords(str));
  printf("Longest word: %s\n", longestWord(str));

  return 0;
}