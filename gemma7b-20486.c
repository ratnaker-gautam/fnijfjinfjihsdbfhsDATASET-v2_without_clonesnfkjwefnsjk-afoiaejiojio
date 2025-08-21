//Gemma-7B DATASET v1.0 Category: Building a XML Parser ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  char buffer[MAX_BUFFER_SIZE];
  int offset = 0;
  int state = 0;
  char tag[256];
  char data[MAX_BUFFER_SIZE];

  FILE *fp = fopen("example.xml", "r");
  if (fp == NULL) {
    perror("Error opening file");
    return 1;
  }

  while (fgets(buffer, MAX_BUFFER_SIZE, fp) != NULL) {
    switch (state) {
      case 0:
        if (buffer[0] == '<') {
          state = 1;
          offset = 0;
          tag[0] = '\0';
        } else {
          offset = 0;
          data[offset++] = buffer[0];
        }
        break;
      case 1:
        if (buffer[0] == '>') {
          state = 0;
          tag[offset] = '\0';
          printf("Tag: %s, Data: %s\n", tag, data);
          offset = 0;
        } else {
          offset = 0;
          tag[offset++] = buffer[0];
        }
        break;
      default:
        offset = 0;
        data[offset++] = buffer[0];
        break;
    }
  }

  fclose(fp);
  return 0;
}