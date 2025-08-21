//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A grateful string manipulation program

// Function to print a string in reverse
void reverseString(char *str) {
  if (str == NULL) {
    return;
  }
  int length = strlen(str);
  for (int i = length - 1; i >= 0; i--) {
    printf("%c", str[i]);
  }
  printf("\n");
}

// Function to count the number of vowels in a string
int countVowels(char *str) {
  if (str == NULL) {
    return 0;
  }
  int count = 0;
  for (int i = 0; str[i] != '\0'; i++) {
    if (str[i] == 'a' || str[i] == 'e' || str[i] == 'i' || str[i] == 'o' || str[i] == 'u') {
      count++;
    }
  }
  return count;
}

// Function to find the longest word in a string
char *findLongestWord(char *str) {
  if (str == NULL) {
    return NULL;
  }
  char *longestWord = NULL;
  int longestWordLength = 0;
  char *word = strtok(str, " ");
  while (word != NULL) {
    int wordLength = strlen(word);
    if (wordLength > longestWordLength) {
      longestWord = word;
      longestWordLength = wordLength;
    }
    word = strtok(NULL, " ");
  }
  return longestWord;
}

// Function to remove all duplicate characters from a string
char *removeDuplicateCharacters(char *str) {
  if (str == NULL) {
    return NULL;
  }
  int length = strlen(str);
  char *newStr = malloc(length + 1);
  int index = 0;
  for (int i = 0; i < length; i++) {
    int found = 0;
    for (int j = 0; j < index; j++) {
      if (str[i] == newStr[j]) {
        found = 1;
        break;
      }
    }
    if (!found) {
      newStr[index++] = str[i];
    }
  }
  newStr[index] = '\0';
  return newStr;
}

// Function to test the string manipulation functions
int main() {
  char *str = "Hello, world!";

  printf("Original string: %s\n", str);
  printf("Reversed string: ");
  reverseString(str);
  printf("Number of vowels: %d\n", countVowels(str));
  printf("Longest word: %s\n", findLongestWord(str));
  printf("String with duplicate characters removed: %s\n", removeDuplicateCharacters(str));

  return 0;
}