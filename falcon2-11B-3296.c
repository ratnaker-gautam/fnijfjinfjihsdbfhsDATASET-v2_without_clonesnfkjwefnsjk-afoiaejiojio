//Falcon2-11B DATASET v1.0 Category: Building a JSON Parser ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to parse JSON string
char *parse_json(char *json) {
    // Check if JSON string is NULL or empty
    if (strlen(json) == 0) {
        return NULL;
    }

    // Initialize variables
    int i = 0, j = 0, k = 0, l = 0;
    int num_of_brackets = 0;

    // Start parsing JSON string
    while (i < strlen(json)) {
        // Check for opening bracket
        if (json[i] == '[') {
            // Increment bracket counter
            num_of_brackets++;
            // Move to next character
            i++;
        }
        // Check for closing bracket
        else if (json[i] == ']') {
            // Decrement bracket counter
            num_of_brackets--;
            // Move to next character
            i++;
        }
        // Check for comma
        else if (json[i] == ',') {
            // Move to next character
            i++;
        }
        // Check for string
        else if (isprint(json[i])) {
            // Move to next character
            i++;
        }
        // Check for number
        else if (isdigit(json[i])) {
            // Move to next character
            i++;
        }
        // Check for unrecognized character
        else {
            // Break out of loop
            break;
        }
    }

    // Check if JSON string is well-formed
    if (num_of_brackets == 0 && i < strlen(json)) {
        // JSON string is well-formed
        return json;
    }
    else {
        // JSON string is not well-formed
        return NULL;
    }
}

int main() {
    // Test JSON string
    char *json = "{\"name\":\"John\",\"age\":30,\"city\":\"New York\"}";

    // Parse JSON string
    char *parsed_json = parse_json(json);

    // Check if JSON string was parsed successfully
    if (parsed_json!= NULL) {
        // Print parsed JSON string
        printf("%s\n", parsed_json);
    }

    // Free allocated memory
    free(parsed_json);

    return 0;
}