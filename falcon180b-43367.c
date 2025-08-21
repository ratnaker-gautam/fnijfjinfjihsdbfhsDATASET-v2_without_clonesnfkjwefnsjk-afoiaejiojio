//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_KEY_VAL_PAIRS 100

typedef struct {
    char *key;
    char *value;
} key_value_pair;

int main(int argc, char **argv) {
    FILE *input_file;
    char input_line[MAX_LINE_LENGTH];
    char *key, *value;
    key_value_pair kvp_array[MAX_NUM_KEY_VAL_PAIRS];
    int num_kvp_pairs = 0;

    input_file = fopen(argv[1], "r");

    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(input_line, MAX_LINE_LENGTH, input_file)!= NULL) {
        key = strtok(input_line, "=");
        value = strtok(NULL, "\n");

        if (key!= NULL && value!= NULL) {
            kvp_array[num_kvp_pairs].key = strdup(key);
            kvp_array[num_kvp_pairs].value = strdup(value);
            num_kvp_pairs++;
        }
    }

    fclose(input_file);

    printf("Metadata:\n");
    for (int i = 0; i < num_kvp_pairs; i++) {
        printf("%s: %s\n", kvp_array[i].key, kvp_array[i].value);
    }

    for (int i = 0; i < num_kvp_pairs; i++) {
        free(kvp_array[i].key);
        free(kvp_array[i].value);
    }

    return 0;
}