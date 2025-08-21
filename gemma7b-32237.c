//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main() {

  char buffer[MAX_BUFFER_SIZE] = "";
  char *ptr = NULL;
  char key[256] = "";
  char value[256] = "";
  int i = 0;

  // Assuming the following text is stored in "text.txt":
  // "Key1: Value1\nKey2: Value2\n"
  FILE *fp = fopen("text.txt", "r");
  if (fp) {
    fgets(buffer, MAX_BUFFER_SIZE, fp);
    fclose(fp);
  }

  // Pointer to the beginning of the buffer
  ptr = buffer;

  // Loop until the end of the text is reached
  while (ptr && *ptr) {
    // Find the start of the key
    key[0] = '\0';
    i = 0;
    while (*ptr && *ptr != ':') {
      key[i] = *ptr;
      ptr++;
      i++;
    }

    // Find the end of the key and the start of the value
    value[0] = '\0';
    i = 0;
    ptr++;
    while (*ptr && *ptr != '\n') {
      value[i] = *ptr;
      ptr++;
      i++;
    }

    // Print the key-value pair
    printf("%s: %s\n", key, value);
  }

  return 0;
}