//Falcon2-11B DATASET v1.0 Category: Building a JSON Parser ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char* key;
    char* value;
} JsonPair;

void print_pairs(JsonPair pairs[], int num_pairs) {
    for (int i = 0; i < num_pairs; i++) {
        printf("%s: %s\n", pairs[i].key, pairs[i].value);
    }
}

int main() {
    char json_buffer[1024];
    FILE* json_file = fopen("json_file.json", "r");

    if (json_file == NULL) {
        perror("Error opening file");
        return 1;
    }

    JsonPair pairs[100];
    int num_pairs = 0;

    while (fgets(json_buffer, sizeof(json_buffer), json_file)) {
        char* key = strtok(json_buffer, ":");
        char* value = strtok(NULL, ":");

        if (key == NULL || value == NULL) {
            continue;
        }

        pairs[num_pairs].key = key;
        pairs[num_pairs].value = value;
        num_pairs++;

        if (num_pairs >= 100) {
            break;
        }
    }

    fclose(json_file);

    print_pairs(pairs, num_pairs);

    return 0;
}