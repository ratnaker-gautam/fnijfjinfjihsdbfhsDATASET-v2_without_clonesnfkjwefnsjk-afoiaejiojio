//Code Llama-13B DATASET v1.0 Category: Text to Morse code conversion ; Style: careful
#include <stdio.h>
#include <string.h>

// Function to convert text to morse code
void text_to_morse(char* text) {
  int i, j, len = strlen(text);
  char morse[len];

  // Initialize morse code array
  for (i = 0; i < len; i++) {
    morse[i] = ' ';
  }

  // Convert text to morse code
  for (i = 0; i < len; i++) {
    switch (text[i]) {
      case 'A':
        morse[i] = '.';
        break;
      case 'B':
        morse[i] = '-';
        break;
      case 'C':
        morse[i] = '-.';
        break;
      case 'D':
        morse[i] = '-..';
        break;
      case 'E':
        morse[i] = '.';
        break;
      case 'F':
        morse[i] = '..-';
        break;
      case 'G':
        morse[i] = '--.';
        break;
      case 'H':
        morse[i] = '....';
        break;
      case 'I':
        morse[i] = '..';
        break;
      case 'J':
        morse[i] = '.---';
        break;
      case 'K':
        morse[i] = '-.-';
        break;
      case 'L':
        morse[i] = '.-..';
        break;
      case 'M':
        morse[i] = '--';
        break;
      case 'N':
        morse[i] = '-.';
        break;
      case 'O':
        morse[i] = '---';
        break;
      case 'P':
        morse[i] = '.--.';
        break;
      case 'Q':
        morse[i] = '--.-';
        break;
      case 'R':
        morse[i] = '.-.';
        break;
      case 'S':
        morse[i] = '...';
        break;
      case 'T':
        morse[i] = '-';
        break;
      case 'U':
        morse[i] = '..-';
        break;
      case 'V':
        morse[i] = '...-';
        break;
      case 'W':
        morse[i] = '.--';
        break;
      case 'X':
        morse[i] = '-..-';
        break;
      case 'Y':
        morse[i] = '-.--';
        break;
      case 'Z':
        morse[i] = '--..';
        break;
      case '1':
        morse[i] = '.----';
        break;
      case '2':
        morse[i] = '..---';
        break;
      case '3':
        morse[i] = '...--';
        break;
      case '4':
        morse[i] = '....-';
        break;
      case '5':
        morse[i] = '.....';
        break;
      case '6':
        morse[i] = '-....';
        break;
      case '7':
        morse[i] = '--...';
        break;
      case '8':
        morse[i] = '---..';
        break;
      case '9':
        morse[i] = '----.';
        break;
      case '0':
        morse[i] = '-----';
        break;
      default:
        morse[i] = ' ';
        break;
    }
  }

  // Print morse code
  for (j = 0; j < len; j++) {
    printf("%c", morse[j]);
  }
}

int main() {
  char text[] = "HELLO";
  text_to_morse(text);
  return 0;
}