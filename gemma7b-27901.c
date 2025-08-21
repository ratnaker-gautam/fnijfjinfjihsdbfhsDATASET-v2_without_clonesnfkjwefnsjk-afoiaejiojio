//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: Alan Turing
#include <stdio.h>
#include <string.h>

int main() {
  char str[1000];
  int i = 0;
  int sentiment = 0;

  printf("Enter a sentence: ");
  fgets(str, 1000, stdin);

  while (str[i] != '\0') {
    switch (str[i]) {
      case 'a':
      case 'e':
      case 'i':
      case 'o':
      case 'u':
      case 'A':
      case 'E':
      case 'I':
      case 'O':
      case 'U':
        sentiment++;
        break;
      case 'h':
      case 'n':
      case 'r':
      case 't':
      case 'H':
      case 'N':
      case 'R':
      case 'T':
        sentiment--;
        break;
      default:
        break;
    }
    i++;
  }

  if (sentiment > 0) {
    printf("The sentence has a positive sentiment.\n");
  } else if (sentiment < 0) {
    printf("The sentence has a negative sentiment.\n");
  } else {
    printf("The sentence has a neutral sentiment.\n");
  }

  return 0;
}