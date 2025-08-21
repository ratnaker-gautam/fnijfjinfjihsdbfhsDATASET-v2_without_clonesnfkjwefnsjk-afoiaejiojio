//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to reverse a string
char *reverse(char *str) {
  if (!str || *str == '\0') {
    return str;
  }
  int len = strlen(str);
  char *rev = malloc(len + 1);
  int i, j;
  for (i = 0, j = len - 1; i < len; i++, j--) {
    rev[i] = str[j];
  }
  rev[len] = '\0';
  return rev;
}

// Function to check if a string is a palindrome
int is_palindrome(char *str) {
  if (!str || *str == '\0') {
    return 1;
  }
  int len = strlen(str);
  for (int i = 0, j = len - 1; i < len / 2; i++, j--) {
    if (str[i] != str[j]) {
      return 0;
    }
  }
  return 1;
}

// Function to count the number of vowels in a string
int count_vowels(char *str) {
  if (!str || *str == '\0') {
    return 0;
  }
  int len = strlen(str);
  int count = 0;
  for (int i = 0; i < len; i++) {
    char ch = str[i];
    if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
      count++;
    } else if (ch == 'A' || ch == 'E' || ch == 'I' || ch == 'O' || ch == 'U') {
      count++;
    }
  }
  return count;
}

// Function to find the longest word in a string
char *longest_word(char *str) {
  if (!str || *str == '\0') {
    return NULL;
  }
  int len = strlen(str);
  char *longest = NULL;
  int max_len = 0;
  char *word = strtok(str, " ");
  while (word) {
    int word_len = strlen(word);
    if (word_len > max_len) {
      max_len = word_len;
      longest = word;
    }
    word = strtok(NULL, " ");
  }
  return longest;
}

// Function to find the most frequent character in a string
char most_frequent_char(char *str) {
  if (!str || *str == '\0') {
    return '\0';
  }
  int len = strlen(str);
  int freq[256] = {0};
  for (int i = 0; i < len; i++) {
    char ch = str[i];
    freq[ch]++;
  }
  char max_char = '\0';
  int max_freq = 0;
  for (int i = 0; i < 256; i++) {
    if (freq[i] > max_freq) {
      max_freq = freq[i];
      max_char = (char)i;
    }
  }
  return max_char;
}

int main() {
  char str[] = "Hello World!";

  // Reverse the string
  char *rev = reverse(str);
  printf("Reversed string: %s\n", rev);

  // Check if the string is a palindrome
  int is_pal = is_palindrome(str);
  printf("Is the string a palindrome? %s\n", is_pal ? "Yes" : "No");

  // Count the number of vowels in the string
  int num_vowels = count_vowels(str);
  printf("Number of vowels in the string: %d\n", num_vowels);

  // Find the longest word in the string
  char *longest = longest_word(str);
  printf("Longest word in the string: %s\n", longest);

  // Find the most frequent character in the string
  char most_freq_char = most_frequent_char(str);
  printf("Most frequent character in the string: %c\n", most_freq_char);

  return 0;
}