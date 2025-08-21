//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main() {

  char buffer[MAX_BUFFER_SIZE] = "";
  int i = 0;
  int state = 0; // 0 - start, 1 - key, 2 - value

  printf("Enter JSON data: ");
  getline(buffer, MAX_BUFFER_SIZE, stdin);

  for (i = 0; buffer[i] != '\0'; i++) {
    switch (state) {
      case 0:
        if (buffer[i] == '"') {
          state = 1;
        } else if (buffer[i] == '{') {
          state = 2;
        }
        break;
      case 1:
        if (buffer[i] == '"') {
          state = 0;
        } else if (buffer[i] == ':') {
          state = 3;
        }
        break;
      case 2:
        if (buffer[i] == '}') {
          state = 0;
        } else if (buffer[i] == ',') {
          state = 1;
        }
        break;
      case 3:
        if (buffer[i] == '"') {
          state = 1;
        } else if (buffer[i] == ':') {
          state = 4;
        }
        break;
      case 4:
        if (buffer[i] == '"') {
          state = 0;
        } else if (buffer[i] == ',') {
          state = 1;
        }
        break;
    }
  }

  printf("JSON data parsed: \n");
  printf("%s\n", buffer);

  return 0;
}