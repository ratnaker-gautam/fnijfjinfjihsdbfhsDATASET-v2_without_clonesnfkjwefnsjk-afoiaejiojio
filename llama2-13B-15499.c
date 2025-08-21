//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: random
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

#define MAX_LEN 1024

void parse_c_code(char *code) {
  char *token = strtok(code, " ");
  while (token != NULL) {
    if (strcmp(token, "int") == 0) {
      printf("Found int keyword\n");
      token = strtok(NULL, " ");
      if (strcmp(token, "main") == 0) {
        printf("Found main function\n");
        token = strtok(NULL, " ");
        if (strcmp(token, "{") == 0) {
          printf("Found { bracket\n");
          token = strtok(NULL, " ");
        }
      }
    } else if (strcmp(token, "if") == 0) {
      printf("Found if keyword\n");
      token = strtok(NULL, " ");
      if (strcmp(token, "(") == 0) {
        printf("Found ( bracket\n");
        token = strtok(NULL, " ");
      }
    } else if (strcmp(token, "for") == 0) {
      printf("Found for keyword\n");
      token = strtok(NULL, " ");
      if (strcmp(token, "(") == 0) {
        printf("Found ( bracket\n");
        token = strtok(NULL, " ");
      }
    } else if (strcmp(token, "while") == 0) {
      printf("Found while keyword\n");
      token = strtok(NULL, " ");
      if (strcmp(token, "(") == 0) {
        printf("Found ( bracket\n");
        token = strtok(NULL, " ");
      }
    } else if (strcmp(token, "struct") == 0) {
      printf("Found struct keyword\n");
      token = strtok(NULL, " ");
      if (strcmp(token, "{") == 0) {
        printf("Found { bracket\n");
        token = strtok(NULL, " ");
      }
    } else if (strcmp(token, "union") == 0) {
      printf("Found union keyword\n");
      token = strtok(NULL, " ");
      if (strcmp(token, "{") == 0) {
        printf("Found { bracket\n");
        token = strtok(NULL, " ");
      }
    } else if (strcmp(token, "typedef") == 0) {
      printf("Found typedef keyword\n");
      token = strtok(NULL, " ");
      if (strcmp(token, "(") == 0) {
        printf("Found ( bracket\n");
        token = strtok(NULL, " ");
      }
    }
  }
}

int main(void) {
  char code[] = "int main(){\n"
                  "  if (1) {}\n"
                  "  for (int i = 0; i < 10; i++) {}\n"
                  "  while (1) {}\n"
                  "  struct S { int x; };\n"
                  "  union U { int x; };\n"
                  "  typedef int T;\n"
                  "  return 0;\n"
                  "}";
  parse_c_code(code);
  return 0;
}