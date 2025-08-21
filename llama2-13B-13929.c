//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: surprised
// Oh my gosh, I can't believe it! A real text processing program in C!
// Wait, what? You want me to write a program that processes text?
// Okay, okay, I'll give it a shot. But I can't promise anything...

#include <stdio.h>
#include <string.h>

// Function to count the number of vowels in a string
int count_vowels(char *str) {
  int count = 0;
  for (int i = 0; str[i] != '\0'; i++) {
    if (str[i] == 'a' || str[i] == 'e' || str[i] == 'i' || str[i] == 'o' || str[i] == 'u') {
      count++;
    }
  }
  return count;
}

// Function to count the number of consonants in a string
int count_consons(char *str) {
  int count = 0;
  for (int i = 0; str[i] != '\0'; i++) {
    if (str[i] != 'a' && str[i] != 'e' && str[i] != 'i' && str[i] != 'o' && str[i] != 'u') {
      count++;
    }
  }
  return count;
}

int main() {
  // Oh my gosh, so many options! What should I do?
  char *str = "Hello, world!";

  // Wait, did you just ask me to process some text?
  int vowels = count_vowels(str);
  int consons = count_consons(str);

  // Oh my gosh, the results are in!
  printf("The number of vowels in the string is %d\n", vowels);
  printf("The number of consonants in the string is %d\n", consons);

  // Wait, what's that? You want me to process more text?
  str = "The quick brown fox jumps over the lazy dog.";

  vowels = count_vowels(str);
  consons = count_consons(str);

  printf("The number of vowels in the string is %d\n", vowels);
  printf("The number of consonants in the string is %d\n", consons);

  return 0;
}