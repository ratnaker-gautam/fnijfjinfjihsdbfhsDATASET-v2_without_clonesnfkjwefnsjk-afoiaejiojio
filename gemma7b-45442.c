//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

int main() {

  // Define a JSON string
  char json_string[] = "{ 'name': 'John Doe', 'age': 30, 'interests': [ 'reading', 'music', 'coding' ] }";

  // Allocate memory for the JSON parser
  char *json_parser = malloc(MAX_BUFFER_SIZE);

  // Copy the JSON string into the parser
  strcpy(json_parser, json_string);

  // Parse the JSON string
  parse_json(json_parser);

  // Free the JSON parser memory
  free(json_parser);

  return 0;
}

void parse_json(char *json_parser) {
  // Identify the root object
  char *root = strstr(json_parser, "{");

  // Iterate over the root object keys
  char *key = strtok(root, ",");
  while (key) {
    // Extract the key-value pair
    char *value = strstr(root, ":") + 1;

    // Print the key-value pair
    printf("%s: %s\n", key, value);

    // Move to the next key
    key = strtok(NULL, ",");
  }

  // Identify the interests array
  char *interests = strstr(json_parser, "[");

  // Iterate over the interests array
  char *interest = strtok(interests, ",");
  while (interest) {
    // Extract the interest
    printf("%s\n", interest);

    // Move to the next interest
    interest = strtok(NULL, ",");
  }
}