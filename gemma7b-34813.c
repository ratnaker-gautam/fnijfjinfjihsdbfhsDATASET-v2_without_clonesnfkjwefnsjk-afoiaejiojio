//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#define BUFFER_SIZE 256

void json_parser(char *buffer)
{
  int i = 0;
  int state = 0; // 0 - normal, 1 - key, 2 - value
  int quote_depth = 0;
  char key[BUFFER_SIZE];
  char value[BUFFER_SIZE];

  for (i = 0; buffer[i] != '\0'; i++)
  {
    switch (state)
    {
      case 0:
        if (buffer[i] == '"')
        {
          state = 1;
          quote_depth++;
        }
        else if (buffer[i] == '{' || buffer[i] == '[')
        {
          state = 2;
        }
        break;

      case 1:
        if (buffer[i] == '"')
        {
          quote_depth++;
        }
        else if (buffer[i] == ':')
        {
          state = 2;
        }
        else
        {
          key[i] = buffer[i];
        }
        break;

      case 2:
        if (quote_depth == 0)
        {
          value[i] = buffer[i];
          state = 0;
        }
        else if (buffer[i] == '"')
        {
          quote_depth--;
        }
        else
        {
          value[i] = buffer[i];
        }
        break;
    }
  }

  // Process the parsed JSON data
  printf("Key: %s, Value: %s\n", key, value);
}

int main()
{
  char buffer[BUFFER_SIZE] = "{'name': 'John Doe', 'age': 30}";
  json_parser(buffer);

  return 0;
}