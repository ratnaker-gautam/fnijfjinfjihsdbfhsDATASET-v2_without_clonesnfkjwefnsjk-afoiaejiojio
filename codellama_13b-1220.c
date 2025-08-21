//Code Llama-13B DATASET v1.0 Category: Spam Detection System ; Style: beginner-friendly
// Spam Detection System in C
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

// Function to check if the input string is a palindrome
int is_palindrome(char *str) {
  int len = strlen(str);
  for (int i = 0; i < len / 2; i++) {
    if (str[i] != str[len - i - 1]) {
      return 0;
    }
  }
  return 1;
}

// Function to check if the input string contains any vowels
int contains_vowel(char *str) {
  int len = strlen(str);
  for (int i = 0; i < len; i++) {
    if (tolower(str[i]) == 'a' || tolower(str[i]) == 'e' || tolower(str[i]) == 'i' || tolower(str[i]) == 'o' || tolower(str[i]) == 'u') {
      return 1;
    }
  }
  return 0;
}

// Function to check if the input string contains any numbers
int contains_number(char *str) {
  int len = strlen(str);
  for (int i = 0; i < len; i++) {
    if (isdigit(str[i])) {
      return 1;
    }
  }
  return 0;
}

// Main function to test the spam detection system
int main() {
  // Test strings
  char *str1 = "racecar"; // palindrome
  char *str2 = "hello world"; // no vowels
  char *str3 = "123456"; // no letters
  char *str4 = "hi there"; // contains vowels
  char *str5 = "goodbye"; // contains numbers

  // Check if the strings are palindromes
  printf("Is %s a palindrome? %d\n", str1, is_palindrome(str1));
  printf("Is %s a palindrome? %d\n", str2, is_palindrome(str2));
  printf("Is %s a palindrome? %d\n", str3, is_palindrome(str3));
  printf("Is %s a palindrome? %d\n", str4, is_palindrome(str4));
  printf("Is %s a palindrome? %d\n", str5, is_palindrome(str5));

  // Check if the strings contain vowels
  printf("Does %s contain vowels? %d\n", str1, contains_vowel(str1));
  printf("Does %s contain vowels? %d\n", str2, contains_vowel(str2));
  printf("Does %s contain vowels? %d\n", str3, contains_vowel(str3));
  printf("Does %s contain vowels? %d\n", str4, contains_vowel(str4));
  printf("Does %s contain vowels? %d\n", str5, contains_vowel(str5));

  // Check if the strings contain numbers
  printf("Does %s contain numbers? %d\n", str1, contains_number(str1));
  printf("Does %s contain numbers? %d\n", str2, contains_number(str2));
  printf("Does %s contain numbers? %d\n", str3, contains_number(str3));
  printf("Does %s contain numbers? %d\n", str4, contains_number(str4));
  printf("Does %s contain numbers? %d\n", str5, contains_number(str5));

  return 0;
}