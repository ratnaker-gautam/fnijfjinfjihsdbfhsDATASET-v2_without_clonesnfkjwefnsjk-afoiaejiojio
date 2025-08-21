//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 2048
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 2048
#define MAX_NUM_KEY_VAL_PAIRS 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValuePair;

KeyValuePair kvp_array[MAX_NUM_KEY_VAL_PAIRS];
int num_key_val_pairs = 0;

void add_key_value_pair(char* key, char* value) {
    if (num_key_val_pairs >= MAX_NUM_KEY_VAL_PAIRS) {
        printf("Error: Maximum number of key-value pairs reached.\n");
        return;
    }

    strncpy(kvp_array[num_key_val_pairs].key, key, MAX_KEY_LENGTH);
    strncpy(kvp_array[num_key_val_pairs].value, value, MAX_VALUE_LENGTH);

    num_key_val_pairs++;
}

void print_metadata() {
    printf("Metadata:\n");
    for (int i = 0; i < num_key_val_pairs; i++) {
        printf("%s: %s\n", kvp_array[i].key, kvp_array[i].value);
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
    bool inside_metadata = false;

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (strncmp(line, "METADATA", strlen("METADATA")) == 0) {
            inside_metadata = true;
            continue;
        }

        if (inside_metadata) {
            char *equal_sign = strchr(line, '=');
            if (equal_sign!= NULL) {
                strncpy(key, line, MAX_KEY_LENGTH);
                strncpy(value, equal_sign + 1, MAX_VALUE_LENGTH);
                add_key_value_pair(key, value);
            }
        }
    }

    fclose(file);

    print_metadata();

    return 0;
}