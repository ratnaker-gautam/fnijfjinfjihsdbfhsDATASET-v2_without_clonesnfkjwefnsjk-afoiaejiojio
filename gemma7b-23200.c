//Gemma-7B DATASET v1.0 Category: Cat Language Translator ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

char c_translate(char c) {
  switch (c) {
    case 'a':
      return 'A';
    case 'b':
      return 'B';
    case 'c':
      return 'C';
    case 'd':
      return 'D';
    case 'e':
      return 'E';
    case 'f':
      return 'F';
    case 'g':
      return 'G';
    case 'h':
      return 'H';
    case 'i':
      return 'I';
    case 'j':
      return 'J';
    case 'k':
      return 'K';
    case 'l':
      return 'L';
    case 'm':
      return 'M';
    case 'n':
      return 'N';
    case 'o':
      return 'O';
    case 'p':
      return 'P';
    case 'q':
      return 'Q';
    case 'r':
      return 'R';
    case 's':
      return 'S';
    case 't':
      return 'T';
    case 'u':
      return 'U';
    case 'v':
      return 'V';
    case 'w':
      return 'W';
    case 'x':
      return 'X';
    case 'y':
      return 'Y';
    case 'z':
      return 'Z';
  }
  return c;
}

int main() {
  char str1[] = "Romeo and Juliet";
  char str2[] = "Montague and Capulet";

  printf("Original String:\n");
  printf("%s\n", str1);

  printf("Translated String:\n");
  for (int i = 0; str1[i] != '\0'; i++) {
    str1[i] = c_translate(str1[i]);
  }
  printf("%s\n", str1);

  printf("\n");

  printf("Original String:\n");
  printf("%s\n", str2);

  printf("Translated String:\n");
  for (int i = 0; str2[i] != '\0'; i++) {
    str2[i] = c_translate(str2[i]);
  }
  printf("%s\n", str2);

  return 0;
}