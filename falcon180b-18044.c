//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>

#define MAX_LINE_LENGTH 4096
#define MAX_KEY_LENGTH 256
#define MAX_VALUE_LENGTH 4096
#define MAX_NUM_KEY_VALUE_PAIRS 1000

typedef struct {
    char *key;
    char *value;
} key_value_pair;

typedef struct {
    key_value_pair pairs[MAX_NUM_KEY_VALUE_PAIRS];
    int num_pairs;
} metadata;

void add_pair(metadata *md, const char *key, const char *value) {
    if (md->num_pairs >= MAX_NUM_KEY_VALUE_PAIRS) {
        printf("Error: maximum number of key-value pairs reached.\n");
        return;
    }

    key_value_pair pair = {
       .key = strdup(key),
       .value = strdup(value)
    };

    md->pairs[md->num_pairs++] = pair;
}

void print_metadata(const metadata *md) {
    printf("Metadata:\n");
    for (int i = 0; i < md->num_pairs; i++) {
        printf("  %s: %s\n", md->pairs[i].key, md->pairs[i].value);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    metadata md = { 0 };

    printf("Enter metadata (type 'done' when finished):\n");

    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        char *key_start = strchr(line, ':');
        if (key_start == NULL) {
            printf("Invalid metadata format.\n");
            continue;
        }

        *key_start = '\0';
        char *key = line;
        char *value = key_start + 1;

        while (isspace(*value)) {
            value++;
        }

        add_pair(&md, key, value);
    }

    print_metadata(&md);

    return 0;
}