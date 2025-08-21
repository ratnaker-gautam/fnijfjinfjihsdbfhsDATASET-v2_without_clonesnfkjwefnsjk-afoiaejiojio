//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_KEYS 1000
#define MAX_NUM_VALUES 10000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValue;

int num_keys = 0;
KeyValue keys[MAX_NUM_KEYS];

int main() {
    char input[MAX_VALUE_LENGTH];
    char key[MAX_KEY_LENGTH];
    int i;

    printf("Enter a string to be indexed:\n");
    fgets(input, MAX_VALUE_LENGTH, stdin);

    // Tokenize the input string
    char *token = strtok(input, " ");
    while (token!= NULL) {
        // Convert the token to lowercase
        for (i = 0; i < strlen(token); i++) {
            token[i] = tolower(token[i]);
        }

        // Check if the token is already a key
        bool is_new_key = true;
        for (i = 0; i < num_keys; i++) {
            if (strcmp(keys[i].key, token) == 0) {
                is_new_key = false;
                break;
            }
        }

        // Add the token as a new key if it is not already a key
        if (is_new_key) {
            strcpy(key, token);
            strcpy(keys[num_keys].key, key);
            strcpy(keys[num_keys].value, "");
            num_keys++;
        }

        // Add the input string as a value for the key
        if (strcmp(token, "")!= 0) {
            KeyValue *found_key = NULL;
            for (i = 0; i < num_keys; i++) {
                if (strcmp(keys[i].key, token) == 0) {
                    found_key = &keys[i];
                    break;
                }
            }

            if (found_key!= NULL) {
                if (strcmp(found_key->value, "") == 0) {
                    strcpy(found_key->value, input);
                } else {
                    char *new_value = malloc(MAX_VALUE_LENGTH);
                    strcpy(new_value, found_key->value);
                    strcat(new_value, ", ");
                    strcat(new_value, input);
                    strcpy(found_key->value, new_value);
                    free(new_value);
                }
            }
        }

        token = strtok(NULL, " ");
    }

    return 0;
}