//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_VALUE_PAIRS 100

typedef struct {
    char key[MAX_LINE_LENGTH];
    char value[MAX_LINE_LENGTH];
} key_value_pair;

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    char *delimiter = "=";
    key_value_pair key_value_pairs[MAX_KEY_VALUE_PAIRS];
    int num_pairs = 0;

    if (argc!= 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");

    if (input_file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char *key = strtok(line, delimiter);
        char *value = strtok(NULL, delimiter);

        if (key == NULL || value == NULL) {
            continue;
        }

        strcpy(key_value_pairs[num_pairs].key, key);
        strcpy(key_value_pairs[num_pairs].value, value);
        num_pairs++;

        if (num_pairs >= MAX_KEY_VALUE_PAIRS) {
            break;
        }
    }

    fclose(input_file);

    printf("Metadata:\n");
    for (int i = 0; i < num_pairs; i++) {
        printf("%s: %s\n", key_value_pairs[i].key, key_value_pairs[i].value);
    }

    return 0;
}