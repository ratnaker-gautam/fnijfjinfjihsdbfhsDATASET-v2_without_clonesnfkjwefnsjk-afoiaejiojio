//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  char buffer[MAX_BUFFER_SIZE];
  int i = 0;
  int offset = 0;
  char current_key[MAX_BUFFER_SIZE];
  char current_value[MAX_BUFFER_SIZE];
  int in_quotes = 0;
  int in_object = 0;
  int in_array = 0;

  printf("Enter JSON data: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  while (buffer[i] != '\0') {
    switch (buffer[i]) {
      case '"':
        in_quotes = 1;
        break;
      case '{':
        in_object = 1;
        break;
      case '[':
        in_array = 1;
        break;
      case '}':
        in_object = 0;
        break;
      case ']':
        in_array = 0;
        break;
      case ':':
        current_key[offset] = buffer[i];
        offset++;
        break;
      case ',':
        current_value[offset] = '\0';
        offset = 0;
        break;
      default:
        current_value[offset] = buffer[i];
        offset++;
        break;
    }

    i++;
  }

  printf("JSON data parsed:\n");
  printf("Key: %s, Value: %s\n", current_key, current_value);

  return 0;
}