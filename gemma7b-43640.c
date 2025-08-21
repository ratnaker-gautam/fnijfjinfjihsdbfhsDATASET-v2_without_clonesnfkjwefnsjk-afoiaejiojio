//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main() {
    char buffer[MAX_BUFFER_SIZE];
    int i = 0;
    int j = 0;
    char key[MAX_BUFFER_SIZE];
    char value[MAX_BUFFER_SIZE];

    printf("Enter JSON data: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Parse JSON data
    while (buffer[i] != '\0') {
        // Check for key-value pair
        if (buffer[i] == '"') {
            j = 0;
            while (buffer[i + 1] != '"' && buffer[i + 1] != '}') {
                key[j] = buffer[i + 1];
                j++;
                i++;
            }
            key[j] = '\0';

            // Check for colon
            if (buffer[i] == ':') {
                i++;

                // Check for value
                j = 0;
                while (buffer[i] != ',' && buffer[i] != '}') {
                    value[j] = buffer[i];
                    j++;
                    i++;
                }
                value[j] = '\0';

                // Add key-value pair to dictionary
                printf("Key: %s, Value: %s\n", key, value);
            }
        }

        i++;
    }

    return 0;
}