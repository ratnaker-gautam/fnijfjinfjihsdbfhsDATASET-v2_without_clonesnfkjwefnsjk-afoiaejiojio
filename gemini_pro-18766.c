//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 256

int main() {
  char *text, *morse, *p, *q;
  int i, j, k;
  text = malloc(N);
  morse = malloc(N);
  printf("Enter text: ");
  gets(text);
  p = text;
  q = morse;
  while (*p) {
    switch (*p) {
      case 'a':
      case 'A':
        *q++ = '.';
        *q++ = '-';
        break;
      case 'b':
      case 'B':
        *q++ = '-';
        *q++ = '...';
        break;
      case 'c':
      case 'C':
        *q++ = '-';
        *q++ = '.-.';
        break;
      case 'd':
      case 'D':
        *q++ = '-';
        *q++ = '..';
        break;
      case 'e':
      case 'E':
        *q++ = '.';
        break;
      case 'f':
      case 'F':
        *q++ = '..-.';
        break;
      case 'g':
      case 'G':
        *q++ = '--.';
        break;
      case 'h':
      case 'H':
        *q++ = '....';
        break;
      case 'i':
      case 'I':
        *q++ = '..';
        break;
      case 'j':
      case 'J':
        *q++ = '.---';
        break;
      case 'k':
      case 'K':
        *q++ = '-.-';
        break;
      case 'l':
      case 'L':
        *q++ = '.-..';
        break;
      case 'm':
      case 'M':
        *q++ = '--';
        break;
      case 'n':
      case 'N':
        *q++ = '-.';
        break;
      case 'o':
      case 'O':
        *q++ = '---';
        break;
      case 'p':
      case 'P':
        *q++ = '.--.';
        break;
      case 'q':
      case 'Q':
        *q++ = '--.-';
        break;
      case 'r':
      case 'R':
        *q++ = '.-.';
        break;
      case 's':
      case 'S':
        *q++ = '...';
        break;
      case 't':
      case 'T':
        *q++ = '-';
        break;
      case 'u':
      case 'U':
        *q++ = '..-';
        break;
      case 'v':
      case 'V':
        *q++ = '...-';
        break;
      case 'w':
      case 'W':
        *q++ = '.--';
        break;
      case 'x':
      case 'X':
        *q++ = '-..-';
        break;
      case 'y':
      case 'Y':
        *q++ = '-.--';
        break;
      case 'z':
      case 'Z':
        *q++ = '--..';
        break;
      case '0':
        *q++ = '-----';
        break;
      case '1':
        *q++ = '.----';
        break;
      case '2':
        *q++ = '..---';
        break;
      case '3':
        *q++ = '...--';
        break;
      case '4':
        *q++ = '....-';
        break;
      case '5':
        *q++ = '.....';
        break;
      case '6':
        *q++ = '-....';
        break;
      case '7':
        *q++ = '--...';
        break;
      case '8':
        *q++ = '---..';
        break;
      case '9':
        *q++ = '----.';
        break;
      case ' ':
        *q++ = ' ';
        break;
      default:
        *q++ = '·';
        break;
    }
    p++;
  }
  *q = '\0';
  printf("Morse code: %s\n", morse);
  free(text);
  free(morse);
  return 0;
}