//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  char buffer[MAX_BUFFER_SIZE];
  int i, j, length, offset = 0, state = 0;
  char current_key[MAX_BUFFER_SIZE], current_value[MAX_BUFFER_SIZE];

  printf("Enter JSON data: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  length = strlen(buffer);
  for (i = 0; i < length; i++) {
    switch (state) {
      case 0:
        if (buffer[i] == '{') {
          state = 1;
          current_key[offset] = buffer[i];
          offset++;
        }
        break;
      case 1:
        if (buffer[i] == '"') {
          state = 2;
          current_key[offset] = '"';
          offset++;
        } else if (buffer[i] == ',') {
          state = 0;
          current_key[offset] = '\0';
          offset = 0;
        } else {
          current_key[offset] = buffer[i];
          offset++;
        }
        break;
      case 2:
        if (buffer[i] == ':') {
          state = 3;
          current_value[offset] = ':';
          offset++;
        } else if (buffer[i] == '"') {
          state = 4;
          current_value[offset] = '"';
          offset++;
        } else if (buffer[i] == ',') {
          state = 0;
          current_value[offset] = '\0';
          offset = 0;
        } else {
          current_value[offset] = buffer[i];
          offset++;
        }
        break;
      case 3:
        if (buffer[i] == '"') {
          state = 4;
          current_value[offset] = '"';
          offset++;
        } else {
          current_value[offset] = buffer[i];
          offset++;
        }
        break;
      case 4:
        if (buffer[i] == '}') {
          state = 0;
          printf("JSON data parsed:\n");
          printf("Key: %s, Value: %s\n", current_key, current_value);
        } else {
          current_value[offset] = buffer[i];
          offset++;
        }
        break;
    }
  }

  return 0;
}