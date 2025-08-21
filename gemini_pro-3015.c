//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MORSE_LEN 32

char *textToMorse(char *text) {
  int i, j, k;
  char *morse = malloc(strlen(text) * MORSE_LEN);

  for (i = 0, k = 0; i < strlen(text); i++) {
    switch (text[i]) {
    case 'A':
      strcpy(morse + k, ".-");
      k += 2;
      break;
    case 'B':
      strcpy(morse + k, "-...");
      k += 4;
      break;
    case 'C':
      strcpy(morse + k, "-.-.");
      k += 4;
      break;
    case 'D':
      strcpy(morse + k, "-..");
      k += 3;
      break;
    case 'E':
      strcpy(morse + k, ".");
      k += 1;
      break;
    case 'F':
      strcpy(morse + k, "..-.");
      k += 4;
      break;
    case 'G':
      strcpy(morse + k, "--.");
      k += 3;
      break;
    case 'H':
      strcpy(morse + k, "....");
      k += 4;
      break;
    case 'I':
      strcpy(morse + k, "..");
      k += 2;
      break;
    case 'J':
      strcpy(morse + k, ".---");
      k += 4;
      break;
    case 'K':
      strcpy(morse + k, "-.-");
      k += 3;
      break;
    case 'L':
      strcpy(morse + k, ".-..");
      k += 4;
      break;
    case 'M':
      strcpy(morse + k, "--");
      k += 2;
      break;
    case 'N':
      strcpy(morse + k, "-.");
      k += 2;
      break;
    case 'O':
      strcpy(morse + k, "---");
      k += 3;
      break;
    case 'P':
      strcpy(morse + k, ".--.");
      k += 4;
      break;
    case 'Q':
      strcpy(morse + k, "--.-");
      k += 4;
      break;
    case 'R':
      strcpy(morse + k, ".-.");
      k += 3;
      break;
    case 'S':
      strcpy(morse + k, "...");
      k += 3;
      break;
    case 'T':
      strcpy(morse + k, "-");
      k += 1;
      break;
    case 'U':
      strcpy(morse + k, "..-");
      k += 3;
      break;
    case 'V':
      strcpy(morse + k, "...-");
      k += 4;
      break;
    case 'W':
      strcpy(morse + k, ".--");
      k += 3;
      break;
    case 'X':
      strcpy(morse + k, "-..-");
      k += 4;
      break;
    case 'Y':
      strcpy(morse + k, "-.--");
      k += 4;
      break;
    case 'Z':
      strcpy(morse + k, "--..");
      k += 4;
      break;
    case '0':
      strcpy(morse + k, "-----");
      k += 5;
      break;
    case '1':
      strcpy(morse + k, ".----");
      k += 5;
      break;
    case '2':
      strcpy(morse + k, "..---");
      k += 5;
      break;
    case '3':
      strcpy(morse + k, "...--");
      k += 5;
      break;
    case '4':
      strcpy(morse + k, "....-");
      k += 5;
      break;
    case '5':
      strcpy(morse + k, ".....");
      k += 5;
      break;
    case '6':
      strcpy(morse + k, "-....");
      k += 5;
      break;
    case '7':
      strcpy(morse + k, "--...");
      k += 5;
      break;
    case '8':
      strcpy(morse + k, "---..");
      k += 5;
      break;
    case '9':
      strcpy(morse + k, "----.");
      k += 5;
      break;
    case ' ':
      strcpy(morse + k, " ");
      k += 1;
      break;
    default:
      strcpy(morse + k, "");
      k += 0;
      break;
    }
  }

  return morse;
}

int main(int argc, char **argv) {
  if (argc < 2) {
    printf("Usage: %s <text>\n", argv[0]);
    return 1;
  }

  char *text = argv[1];
  char *morse = textToMorse(text);

  printf("%s\n", morse);

  free(morse);
  return 0;
}