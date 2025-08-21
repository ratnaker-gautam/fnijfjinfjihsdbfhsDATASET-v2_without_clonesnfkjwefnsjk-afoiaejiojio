//Code Llama-13B DATASET v1.0 Category: Text to Morse code conversion ; Style: surprised
// C Text to Morse code conversion example program
#include <stdio.h>
#include <string.h>

// Function to convert text to morse code
void text_to_morse(char *text, char *morse) {
  int i, j, k;
  char code[200];
  for (i = 0; i < strlen(text); i++) {
    switch (text[i]) {
      case 'a': strcpy(code, ".-"); break;
      case 'b': strcpy(code, "-..."); break;
      case 'c': strcpy(code, "-.-."); break;
      case 'd': strcpy(code, "-.."); break;
      case 'e': strcpy(code, "."); break;
      case 'f': strcpy(code, "..-."); break;
      case 'g': strcpy(code, "--."); break;
      case 'h': strcpy(code, "...."); break;
      case 'i': strcpy(code, ".."); break;
      case 'j': strcpy(code, ".---"); break;
      case 'k': strcpy(code, "-.-"); break;
      case 'l': strcpy(code, ".-.."); break;
      case 'm': strcpy(code, "--"); break;
      case 'n': strcpy(code, "-."); break;
      case 'o': strcpy(code, "---"); break;
      case 'p': strcpy(code, ".--."); break;
      case 'q': strcpy(code, "--.-"); break;
      case 'r': strcpy(code, ".-."); break;
      case 's': strcpy(code, "..."); break;
      case 't': strcpy(code, "-"); break;
      case 'u': strcpy(code, "..-"); break;
      case 'v': strcpy(code, "...-"); break;
      case 'w': strcpy(code, ".--"); break;
      case 'x': strcpy(code, "-..-"); break;
      case 'y': strcpy(code, "-.--"); break;
      case 'z': strcpy(code, "--.."); break;
      default: strcpy(code, " "); break;
    }
    strcat(morse, code);
    strcat(morse, " ");
  }
}

// Function to print the morse code
void print_morse(char *morse) {
  int i, j, k;
  for (i = 0; i < strlen(morse); i++) {
    if (morse[i] != ' ') {
      printf("%c", morse[i]);
    } else {
      printf(" ");
    }
  }
}

// Main function
int main() {
  char text[100];
  char morse[100];
  printf("Enter a text: ");
  scanf("%s", text);
  text_to_morse(text, morse);
  printf("Morse code: ");
  print_morse(morse);
  return 0;
}