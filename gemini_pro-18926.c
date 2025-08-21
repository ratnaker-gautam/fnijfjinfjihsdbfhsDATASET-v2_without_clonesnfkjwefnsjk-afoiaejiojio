//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: peaceful
#include <stdio.h>
#include <string.h>

int main() {
  // A peaceful string manipulation example
  char str1[] = "Hello";
  char str2[] = ", World!";

  // Let's greet the world with a gentle touch
  printf("Greeting: %s%s\n", str1, str2);

  // Uniting the strings in harmony
  char str3[strlen(str1) + strlen(str2) + 1];
  strcpy(str3, str1);
  strcat(str3, str2);

  //Echoing the united string, spreading peace
   printf("United Greeting: %s\n", str3);

  // Reflecting on the greeting's length, a measure of its gentle spirit
  printf("Greeting Length: %d\n", strlen(str3));

  // Extracting a substring, "a peaceful world"
  char substring[15];
  strncpy(substring, str3 + 7, 14);
  substring[14] = '\0';

  // Sharing the peaceful message
  printf("Peaceful Message: %s\n", substring);

  // Reversing the greeting, a symbol of turning towards harmony
  char reversed[strlen(str3) + 1];
  int i, len = strlen(str3);
  for (i = 0; i < len; i++) {
    reversed[i] = str3[len - i - 1];
  }
  reversed[len] = '\0';

  //Displaying the reversed greeting, a reminder to seek tranquility
  printf("Reversed Greeting: %s\n", reversed);

  // Replacing "World" with "Peace", promoting harmony
  char* found = strstr(str3, "World");
  if (found) {
    strcpy(found, "Peace");
  }

  //Echoing the greeting with the word "Peace", a symbol of serenity
  printf("Peaceful Greeting: %s\n", str3);

  // Concluding with a message of peace and unity
  printf("May this string manipulation bring peace and harmony to the world!\n");

  return 0;
}