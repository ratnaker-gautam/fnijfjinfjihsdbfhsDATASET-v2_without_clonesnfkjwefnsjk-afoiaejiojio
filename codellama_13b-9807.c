//Code Llama-13B DATASET v1.0 Category: Text to Morse code conversion ; Style: relaxed
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>

  #define MAX_MORSE_CODE_LEN 100

  // Function to convert a character to Morse code
  void char_to_morse(char c, char* morse_code) {
    switch (c) {
      case 'A':
        strcpy(morse_code, ".-");
        break;
      case 'B':
        strcpy(morse_code, "-...");
        break;
      case 'C':
        strcpy(morse_code, "-.-.");
        break;
      case 'D':
        strcpy(morse_code, "-..");
        break;
      case 'E':
        strcpy(morse_code, ".");
        break;
      case 'F':
        strcpy(morse_code, "..-.");
        break;
      case 'G':
        strcpy(morse_code, "--.");
        break;
      case 'H':
        strcpy(morse_code, "....");
        break;
      case 'I':
        strcpy(morse_code, "..");
        break;
      case 'J':
        strcpy(morse_code, ".---");
        break;
      case 'K':
        strcpy(morse_code, "-.-");
        break;
      case 'L':
        strcpy(morse_code, ".-..");
        break;
      case 'M':
        strcpy(morse_code, "--");
        break;
      case 'N':
        strcpy(morse_code, "-.");
        break;
      case 'O':
        strcpy(morse_code, "---");
        break;
      case 'P':
        strcpy(morse_code, ".--.");
        break;
      case 'Q':
        strcpy(morse_code, "--.-");
        break;
      case 'R':
        strcpy(morse_code, ".-.");
        break;
      case 'S':
        strcpy(morse_code, "...");
        break;
      case 'T':
        strcpy(morse_code, "-");
        break;
      case 'U':
        strcpy(morse_code, "..-");
        break;
      case 'V':
        strcpy(morse_code, "...-");
        break;
      case 'W':
        strcpy(morse_code, ".--");
        break;
      case 'X':
        strcpy(morse_code, "-..-");
        break;
      case 'Y':
        strcpy(morse_code, "-.--");
        break;
      case 'Z':
        strcpy(morse_code, "--..");
        break;
      default:
        strcpy(morse_code, "");
    }
  }

  // Function to convert a string to Morse code
  void str_to_morse(char* str, char* morse_code) {
    int i;
    char c;
    for (i = 0; i < strlen(str); i++) {
      c = str[i];
      char_to_morse(c, morse_code);
      strcat(morse_code, " ");
    }
    // Remove the last space
    morse_code[strlen(morse_code) - 1] = '\0';
  }

  int main() {
    char str[MAX_MORSE_CODE_LEN] = "HELLO WORLD";
    char morse_code[MAX_MORSE_CODE_LEN];
    str_to_morse(str, morse_code);
    printf("%s\n", morse_code);
    return 0;
  }