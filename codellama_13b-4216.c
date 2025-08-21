//Code Llama-13B DATASET v1.0 Category: Text to Morse code conversion ; Style: beginner-friendly
#include <stdio.h>

int main() {
  char text[80];
  char morse[80];

  printf("Enter text to convert to Morse code: ");
  scanf("%79[^\n]", text);

  int i = 0;
  while (text[i] != '\0') {
    switch (text[i]) {
      case 'A':
        strcat(morse, ".- ");
        break;
      case 'B':
        strcat(morse, "-... ");
        break;
      case 'C':
        strcat(morse, "-.-. ");
        break;
      case 'D':
        strcat(morse, "-.. ");
        break;
      case 'E':
        strcat(morse, ". ");
        break;
      case 'F':
        strcat(morse, "..-. ");
        break;
      case 'G':
        strcat(morse, "--. ");
        break;
      case 'H':
        strcat(morse, ".... ");
        break;
      case 'I':
        strcat(morse, ".. ");
        break;
      case 'J':
        strcat(morse, ".--- ");
        break;
      case 'K':
        strcat(morse, "-.- ");
        break;
      case 'L':
        strcat(morse, ".-.. ");
        break;
      case 'M':
        strcat(morse, "-- ");
        break;
      case 'N':
        strcat(morse, "-. ");
        break;
      case 'O':
        strcat(morse, "--- ");
        break;
      case 'P':
        strcat(morse, ".--. ");
        break;
      case 'Q':
        strcat(morse, "--.- ");
        break;
      case 'R':
        strcat(morse, ".-. ");
        break;
      case 'S':
        strcat(morse, "... ");
        break;
      case 'T':
        strcat(morse, "- ");
        break;
      case 'U':
        strcat(morse, "..- ");
        break;
      case 'V':
        strcat(morse, "...- ");
        break;
      case 'W':
        strcat(morse, ".-- ");
        break;
      case 'X':
        strcat(morse, "-..- ");
        break;
      case 'Y':
        strcat(morse, "-.-- ");
        break;
      case 'Z':
        strcat(morse, "--.. ");
        break;
      case '0':
        strcat(morse, "----- ");
        break;
      case '1':
        strcat(morse, ".---- ");
        break;
      case '2':
        strcat(morse, "..--- ");
        break;
      case '3':
        strcat(morse, "...-- ");
        break;
      case '4':
        strcat(morse, "....- ");
        break;
      case '5':
        strcat(morse, "..... ");
        break;
      case '6':
        strcat(morse, "-.... ");
        break;
      case '7':
        strcat(morse, "--... ");
        break;
      case '8':
        strcat(morse, "---.. ");
        break;
      case '9':
        strcat(morse, "----. ");
        break;
      default:
        strcat(morse, " ");
        break;
    }
    i++;
  }

  printf("Morse code: %s\n", morse);

  return 0;
}