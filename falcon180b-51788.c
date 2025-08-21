//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_KEY_VALUE_PAIRS 100

struct key_value_pair {
    char key[MAX_LINE_LENGTH];
    char value[MAX_LINE_LENGTH];
};

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int line_number = 0;
    struct key_value_pair key_value_pairs[MAX_KEY_VALUE_PAIRS];
    int num_key_value_pairs = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_number++;
        if (line_number > 1) {
            // Skip the first line (header)
            char *delimiter = strchr(line, ':');
            if (delimiter == NULL) {
                printf("Error: Invalid format on line %d.\n", line_number);
            } else {
                *delimiter = '\0';
                strcpy(key_value_pairs[num_key_value_pairs].key, line);
                strcpy(key_value_pairs[num_key_value_pairs].value, delimiter + 1);
                num_key_value_pairs++;
            }
        }
    }

    fclose(file);

    printf("Filename: %s\n", argv[1]);
    printf("Number of key-value pairs: %d\n", num_key_value_pairs);
    printf("\nKey\tValue\n");
    for (int i = 0; i < num_key_value_pairs; i++) {
        printf("%s\t%s\n", key_value_pairs[i].key, key_value_pairs[i].value);
    }

    return 0;
}