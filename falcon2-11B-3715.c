//Falcon2-11B DATASET v1.0 Category: Building a JSON Parser ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to parse a JSON string
void parseJSON(char *json) {
    char *key, *value;
    int keyLength, valueLength;

    // Get the length of the JSON string
    keyLength = strlen(json);

    // Find the first key-value pair
    key = strstr(json, "{");
    if (key!= NULL) {
        // Move the pointer to the beginning of the key
        key++;

        // Find the closing brace and the comma
        value = strchr(key, '}');
        if (value!= NULL) {
            *value = '\0'; // Null terminate the value

            // Print the key and value
            printf("%s: %s\n", key, value);

            // Move the pointer to the beginning of the next key-value pair
            key = value + 1;
        }

        // Find the closing brace and the comma
        value = strchr(key, ',');
        if (value!= NULL) {
            *value = '\0'; // Null terminate the value

            // Print the key and value
            printf("%s: %s\n", key, value);

            // Move the pointer to the beginning of the next key-value pair
            key = value + 1;
        }
    } else {
        printf("No key-value pairs found in JSON string.\n");
    }
}

int main() {
    char json[] = "{\"name\": \"John\", \"age\": 30, \"city\": \"New York\"}";
    parseJSON(json);
    return 0;
}