//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 256

void extract_metadata(char **buffer)
{
  char *ptr = *buffer;
  char *start = NULL;
  char *end = NULL;
  char key[MAX_BUFFER_SIZE] = "";
  char value[MAX_BUFFER_SIZE] = "";

  // Iterate over the buffer to find the start of the metadata
  while (ptr && *ptr)
  {
    if (strncmp(ptr, "Metadata:", MAX_BUFFER_SIZE) == 0)
    {
      start = ptr + strlen("Metadata:");
      break;
    }
    ptr++;
  }

  // If the metadata start is not found, return
  if (start == NULL)
  {
    return;
  }

  // Find the end of the metadata
  end = strstr(start, "End");

  // Extract the key-value pairs from the metadata
  while (start && end)
  {
    // Extract the key
    strncpy(key, start, end - start);

    // Extract the value
    strncpy(value, end + 1, MAX_BUFFER_SIZE - 1);

    // Print the key-value pair
    printf("%s: %s\n", key, value);

    // Move to the next key-value pair
    start = end + 1;
  }
}

int main()
{
  char buffer[] = "This is a sample text with some metadata:\n\nMetadata: name=John Doe\nMetadata: age=30\nEnd";

  extract_metadata(&buffer);

  return 0;
}