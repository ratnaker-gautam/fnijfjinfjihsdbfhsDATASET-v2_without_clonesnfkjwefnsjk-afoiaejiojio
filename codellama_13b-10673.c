//Code Llama-13B DATASET v1.0 Category: Building a JSON Parser ; Style: enthusiastic
// Building a JSON Parser example program in an enthusiastic style
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LEN 32
#define MAX_VAL_LEN 128

typedef struct {
  char key[MAX_KEY_LEN];
  char value[MAX_VAL_LEN];
} KeyValuePair;

void parseJSON(char* jsonString) {
  char* currChar = jsonString;
  char* key = NULL;
  char* value = NULL;
  int keyLen = 0;
  int valueLen = 0;
  int inKey = 0;
  int inValue = 0;

  while (*currChar != '\0') {
    if (*currChar == '\"') {
      if (inKey == 0) {
        inKey = 1;
        key = currChar + 1;
        keyLen = 0;
      } else if (inValue == 1) {
        inValue = 0;
        value = currChar + 1;
        valueLen = 0;
      }
    } else if (*currChar == ':') {
      if (inKey == 1) {
        inKey = 0;
        inValue = 1;
      }
    } else if (*currChar == ',') {
      if (inKey == 1) {
        inKey = 0;
      } else if (inValue == 1) {
        inValue = 0;
      }
    }

    if (inKey == 1) {
      keyLen++;
    } else if (inValue == 1) {
      valueLen++;
    }

    currChar++;
  }

  printf("Key: %s\n", key);
  printf("Value: %s\n", value);
}

int main() {
  char jsonString[] = "{\"name\": \"John\", \"age\": 30, \"city\": \"New York\"}";
  parseJSON(jsonString);
  return 0;
}