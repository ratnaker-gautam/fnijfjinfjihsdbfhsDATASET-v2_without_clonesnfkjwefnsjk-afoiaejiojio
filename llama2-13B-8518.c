//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STR_LEN 1024

// Define a function to knightify a string
void knightify(char *str) {
  char *ptr = str;
  while (*ptr != '\0') {
    if (*ptr == 'a') {
      *ptr = 'A';
    } else if (*ptr == 'e') {
      *ptr = 'E';
    } else if (*ptr == 'o') {
      *ptr = 'O';
    } else if (*ptr == 'i') {
      *ptr = 'I';
    } else if (*ptr == 'u') {
      *ptr = 'U';
    } else if (*ptr == 's') {
      *ptr = 'S';
    } else if (*ptr == 't') {
      *ptr = 'T';
    } else if (*ptr == 'r') {
      *ptr = 'R';
    } else if (*ptr == 'n') {
      *ptr = 'N';
    } else if (*ptr == 'd') {
      *ptr = 'D';
    } else if (*ptr == 'l') {
      *ptr = 'L';
    } else if (*ptr == 'p') {
      *ptr = 'P';
    } else if (*ptr == 'c') {
      *ptr = 'C';
    } else if (*ptr == 'b') {
      *ptr = 'B';
    } else if (*ptr == 'h') {
      *ptr = 'H';
    } else if (*ptr == 'f') {
      *ptr = 'F';
    } else if (*ptr == 'g') {
      *ptr = 'G';
    } else if (*ptr == 'y') {
      *ptr = 'Y';
    } else if (*ptr == 'j') {
      *ptr = 'J';
    } else if (*ptr == 'k') {
      *ptr = 'K';
    } else if (*ptr == 'x') {
      *ptr = 'X';
    } else if (*ptr == 'z') {
      *ptr = 'Z';
    } else if (*ptr == 'c') {
      *ptr = 'C';
    }
    ptr++;
  }
}

int main() {
  char str[] = "hello world";
  knightify(str);
  printf("%s\n", str);
  return 0;
}