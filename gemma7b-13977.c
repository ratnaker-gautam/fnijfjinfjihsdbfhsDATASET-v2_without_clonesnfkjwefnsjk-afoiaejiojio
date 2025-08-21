//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void encrypt(char *msg) {
  int i, l = strlen(msg);
  for (i = 0; i < l; i++) {
    switch (msg[i]) {
      case 'a':
        msg[i] = 'n';
        break;
      case 'b':
        msg[i] = 'o';
        break;
      case 'c':
        msg[i] = 'p';
        break;
      case 'd':
        msg[i] = 'q';
        break;
      case 'e':
        msg[i] = 'r';
        break;
      case 'f':
        msg[i] = 's';
        break;
      case 'g':
        msg[i] = 't';
        break;
      case 'h':
        msg[i] = 'u';
        break;
      case 'i':
        msg[i] = 'v';
        break;
      case 'j':
        msg[i] = 'w';
        break;
      case 'k':
        msg[i] = 'x';
        break;
      case 'l':
        msg[i] = 'y';
        break;
      case 'm':
        msg[i] = 'z';
        break;
    }
  }
}

int main() {
  char msg[] = "Hello, World!";
  encrypt(msg);
  printf("%s", msg);
  return 0;
}