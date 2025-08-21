//Code Llama-13B DATASET v1.0 Category: Text to Morse code conversion ; Style: relaxed
#include <stdio.h>
    #include <stdlib.h>
    #include <string.h>

    int main() {
      char text[100];
      char morse[100];
      char *ptr;
      int i, j;

      printf("Enter text: ");
      fgets(text, 100, stdin);

      ptr = text;
      i = 0;
      while (*ptr != '\0') {
        if (*ptr == 'a' || *ptr == 'A') {
          morse[i++] = '.-';
        } else if (*ptr == 'b' || *ptr == 'B') {
          morse[i++] = '-...';
        } else if (*ptr == 'c' || *ptr == 'C') {
          morse[i++] = '-.-.';
        } else if (*ptr == 'd' || *ptr == 'D') {
          morse[i++] = '-..';
        } else if (*ptr == 'e' || *ptr == 'E') {
          morse[i++] = '.';
        } else if (*ptr == 'f' || *ptr == 'F') {
          morse[i++] = '..-';
        } else if (*ptr == 'g' || *ptr == 'G') {
          morse[i++] = '--.';
        } else if (*ptr == 'h' || *ptr == 'H') {
          morse[i++] = '....';
        } else if (*ptr == 'i' || *ptr == 'I') {
          morse[i++] = '..';
        } else if (*ptr == 'j' || *ptr == 'J') {
          morse[i++] = '.---';
        } else if (*ptr == 'k' || *ptr == 'K') {
          morse[i++] = '-.-';
        } else if (*ptr == 'l' || *ptr == 'L') {
          morse[i++] = '.-..';
        } else if (*ptr == 'm' || *ptr == 'M') {
          morse[i++] = '--';
        } else if (*ptr == 'n' || *ptr == 'N') {
          morse[i++] = '-.';
        } else if (*ptr == 'o' || *ptr == 'O') {
          morse[i++] = '---';
        } else if (*ptr == 'p' || *ptr == 'P') {
          morse[i++] = '.--.';
        } else if (*ptr == 'q' || *ptr == 'Q') {
          morse[i++] = '--.-';
        } else if (*ptr == 'r' || *ptr == 'R') {
          morse[i++] = '.-.';
        } else if (*ptr == 's' || *ptr == 'S') {
          morse[i++] = '...';
        } else if (*ptr == 't' || *ptr == 'T') {
          morse[i++] = '-';
        } else if (*ptr == 'u' || *ptr == 'U') {
          morse[i++] = '..-';
        } else if (*ptr == 'v' || *ptr == 'V') {
          morse[i++] = '...-';
        } else if (*ptr == 'w' || *ptr == 'W') {
          morse[i++] = '.--';
        } else if (*ptr == 'x' || *ptr == 'X') {
          morse[i++] = '-..-';
        } else if (*ptr == 'y' || *ptr == 'Y') {
          morse[i++] = '-.--';
        } else if (*ptr == 'z' || *ptr == 'Z') {
          morse[i++] = '--..';
        } else if (*ptr == ' ') {
          morse[i++] = ' ';
        } else if (*ptr == '\n') {
          morse[i++] = '\n';
        }
        ptr++;
      }

      printf("Morse code: ");
      for (j = 0; j < i; j++) {
        printf("%c", morse[j]);
      }
      printf("\n");

      return 0;
    }