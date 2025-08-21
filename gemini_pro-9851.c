//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: surprised
#include <stdio.h>
#include <string.h>

int main() {
  // Behold, the string manipulation extravaganza!

  // Let's juggle some characters like a circus performer!
  char str1[] = "Abracadabra";
  char str2[] = "Hocus Pocus";
  printf("Before the magic: %s, %s\n", str1, str2);

  // Swapping characters like a magician's illusion!
  char temp;
  for (int i = 0; str1[i] != '\0'; i++) {
    temp = str1[i];
    str1[i] = str2[i];
    str2[i] = temp;
  }
  printf("After the swap: %s, %s\n", str1, str2);

  // Palindrome party time!
  char palindrome[] = "Racecar";
  int len = strlen(palindrome);
  int isPalindrome = 1;
  for (int i = 0; i < len / 2; i++) {
    if (palindrome[i] != palindrome[len - i - 1]) {
      isPalindrome = 0;
      break;
    }
  }
  printf("Is '%s' a palindrome? %s\n", palindrome, isPalindrome ? "Yes, it's a mirror image!" : "Nope, it's not symmetrical.");

  // Let's play with anagrams!
  char anagram1[] = "Silent";
  char anagram2[] = "Listen";
  int charCount[256] = {0};
  for (int i = 0; anagram1[i] != '\0'; i++) {
    charCount[anagram1[i]]++;
  }
  for (int i = 0; anagram2[i] != '\0'; i++) {
    charCount[anagram2[i]]--;
  }
  int isAnagram = 1;
  for (int i = 0; i < 256; i++) {
    if (charCount[i] != 0) {
      isAnagram = 0;
      break;
    }
  }
  printf("Are '%s' and '%s' anagrams? %s\n", anagram1, anagram2, isAnagram ? "They're like twins!" : "Not even close.");

  // Time for some substring shenanigans!
  char sentence[] = "The quick brown fox jumps over the lazy dog";
  char substring[] = "fox";
  char *result = strstr(sentence, substring);
  printf("Substring '%s' found at index %ld in '%s'\n", substring, result - sentence, sentence);

  // String tokenization, let's break it down!
  char delim[] = " ";
  char *token = strtok(sentence, delim);
  while (token != NULL) {
    printf("Token: %s\n", token);
    token = strtok(NULL, delim);
  }

  // Reverse the order of words, a linguistic twist!
  char reversedSentence[] = "The quick brown fox jumps over the lazy dog";
  char *words[50];
  int numWords = 0;
  token = strtok(reversedSentence, delim);
  while (token != NULL) {
    words[numWords++] = token;
    token = strtok(NULL, delim);
  }
  for (int i = numWords - 1; i >= 0; i--) {
    printf("%s ", words[i]);
  }
  printf("\n");

  // String comparison, let the battle begin!
  char str3[] = "Apple";
  char str4[] = "Apple";
  printf("Are '%s' and '%s' equal? %d\n", str3, str4, strcmp(str3, str4));
  char str5[] = "Banana";
  printf("Are '%s' and '%s' equal? %d\n", str3, str5, strcmp(str3, str5));

  // String concatenation, let's merge them!
  char greeting[] = "Hello, ";
  char name[] = "World";
  char completeGreeting[20];
  strcpy(completeGreeting, greeting);
  strcat(completeGreeting, name);
  printf("Say it out loud: %s\n", completeGreeting);

  // String copying, let's duplicate!
  char source[] = "Copy this";
  char copy[20];
  strcpy(copy, source);
  printf("The copied string: %s\n", copy);

  // String length, counting characters!
  char countMe[] = "1234567890";
  int length = strlen(countMe);
  printf("The length of '%s': %d\n", countMe, length);

  // String conversion, let's change the game!
  int number = 12345;
  char numStr[20];
  sprintf(numStr, "%d", number);
  printf("Number as a string: %s\n", numStr);
  
  return 0;
}