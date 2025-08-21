//Code Llama-13B DATASET v1.0 Category: Text to Morse code conversion ; Style: relaxed
// Text to Morse code conversion example program

#include <stdio.h>

int main() {
  char text[] = "HELLO WORLD";
  char morse[] = "...././.-../.-../---/.--/.../-../-.--/---/.-./.-../---/";

  for (int i = 0; i < sizeof(text) - 1; i++) {
    if (text[i] == 'A') {
      printf(".-");
    } else if (text[i] == 'B') {
      printf("-...");
    } else if (text[i] == 'C') {
      printf("-.-.");
    } else if (text[i] == 'D') {
      printf("-..");
    } else if (text[i] == 'E') {
      printf(".");
    } else if (text[i] == 'F') {
      printf("..-.");
    } else if (text[i] == 'G') {
      printf("--.");
    } else if (text[i] == 'H') {
      printf("....");
    } else if (text[i] == 'I') {
      printf("..");
    } else if (text[i] == 'J') {
      printf(".---");
    } else if (text[i] == 'K') {
      printf("-.-");
    } else if (text[i] == 'L') {
      printf(".-..");
    } else if (text[i] == 'M') {
      printf("--");
    } else if (text[i] == 'N') {
      printf("-.");
    } else if (text[i] == 'O') {
      printf("---");
    } else if (text[i] == 'P') {
      printf(".--.");
    } else if (text[i] == 'Q') {
      printf("--.-");
    } else if (text[i] == 'R') {
      printf(".-.");
    } else if (text[i] == 'S') {
      printf("...");
    } else if (text[i] == 'T') {
      printf("-");
    } else if (text[i] == 'U') {
      printf("..-");
    } else if (text[i] == 'V') {
      printf("...-");
    } else if (text[i] == 'W') {
      printf(".--");
    } else if (text[i] == 'X') {
      printf("-..-");
    } else if (text[i] == 'Y') {
      printf("-.--");
    } else if (text[i] == 'Z') {
      printf("--..");
    } else if (text[i] == ' ') {
      printf(" ");
    }
  }

  return 0;
}