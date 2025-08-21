//Code Llama-13B DATASET v1.0 Category: Building a JSON Parser ; Style: accurate
/*
 * A JSON Parser Example Program
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * A structure to hold a JSON object
 */
typedef struct {
    char *key;
    char *value;
} JSONObject;

/*
 * A function to parse a JSON string into a JSON object
 */
JSONObject parseJSON(char *jsonString) {
    // Create a JSON object to hold the parsed data
    JSONObject jsonObject;

    // Initialize the JSON object's key and value
    jsonObject.key = NULL;
    jsonObject.value = NULL;

    // Parse the JSON string
    char *token;
    while ((token = strtok(jsonString, " \t\n"))) {
        // Check if the token is a key
        if (token[0] == '"') {
            // Allocate memory for the key
            jsonObject.key = malloc(strlen(token) + 1);

            // Copy the key into the JSON object
            strcpy(jsonObject.key, token);

            // Get the value of the key
            token = strtok(NULL, " \t\n");

            // Check if the token is a value
            if (token[0] == '"') {
                // Allocate memory for the value
                jsonObject.value = malloc(strlen(token) + 1);

                // Copy the value into the JSON object
                strcpy(jsonObject.value, token);
            }
        }
    }

    // Return the JSON object
    return jsonObject;
}

/*
 * A function to print a JSON object
 */
void printJSON(JSONObject jsonObject) {
    // Check if the JSON object has a key and value
    if (jsonObject.key && jsonObject.value) {
        // Print the key and value
        printf("Key: %s, Value: %s\n", jsonObject.key, jsonObject.value);
    }
}

/*
 * A main function to test the JSON parser
 */
int main() {
    // A JSON string to parse
    char *jsonString = "{\"key\": \"value\"}";

    // Parse the JSON string into a JSON object
    JSONObject jsonObject = parseJSON(jsonString);

    // Print the JSON object
    printJSON(jsonObject);

    // Free the memory allocated for the JSON object
    free(jsonObject.key);
    free(jsonObject.value);

    return 0;
}