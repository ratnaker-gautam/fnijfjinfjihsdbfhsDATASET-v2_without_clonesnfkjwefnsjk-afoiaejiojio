//Code Llama-13B DATASET v1.0 Category: Text to ASCII art generator ; Style: brave
// Text to ASCII Art Generator in Brave Style

#include <stdio.h>
#include <string.h>

void generate_ascii_art(char *text) {
  int i, j, len = strlen(text);
  for (i = 0; i < len; i++) {
    char c = text[i];
    if (c == ' ') {
      printf("    ");
    } else if (c == 'a' || c == 'A') {
      printf("/_\\");
    } else if (c == 'b' || c == 'B') {
      printf("()");
    } else if (c == 'c' || c == 'C') {
      printf("(((");
    } else if (c == 'd' || c == 'D') {
      printf("()()");
    } else if (c == 'e' || c == 'E') {
      printf("-()-");
    } else if (c == 'f' || c == 'F') {
      printf("()-()");
    } else if (c == 'g' || c == 'G') {
      printf("(((");
    } else if (c == 'h' || c == 'H') {
      printf("(()");
    } else if (c == 'i' || c == 'I') {
      printf("()");
    } else if (c == 'j' || c == 'J') {
      printf("_()");
    } else if (c == 'k' || c == 'K') {
      printf("()_");
    } else if (c == 'l' || c == 'L') {
      printf("(_");
    } else if (c == 'm' || c == 'M') {
      printf("()()");
    } else if (c == 'n' || c == 'N') {
      printf("()()");
    } else if (c == 'o' || c == 'O') {
      printf("()()");
    } else if (c == 'p' || c == 'P') {
      printf("(((");
    } else if (c == 'q' || c == 'Q') {
      printf("()()");
    } else if (c == 'r' || c == 'R') {
      printf("()()");
    } else if (c == 's' || c == 'S') {
      printf("()()");
    } else if (c == 't' || c == 'T') {
      printf("()()");
    } else if (c == 'u' || c == 'U') {
      printf("()()");
    } else if (c == 'v' || c == 'V') {
      printf("()()");
    } else if (c == 'w' || c == 'W') {
      printf("()()");
    } else if (c == 'x' || c == 'X') {
      printf("()()");
    } else if (c == 'y' || c == 'Y') {
      printf("()()");
    } else if (c == 'z' || c == 'Z') {
      printf("()()");
    } else {
      printf("  ");
    }
    printf("  ");
  }
}

int main() {
  char text[100];
  printf("Enter a string to generate ASCII art: ");
  fgets(text, 100, stdin);
  generate_ascii_art(text);
  return 0;
}