//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATTERN_LENGTH 1024
#define MAX_CONFIG_LENGTH 128

// Configuration struct
typedef struct {
    char direction; // 'H' for horizontal, 'V' for vertical
    char shape; // 'L' for line, 'M' for matrix, 'S' for spiral
    int size; // Size of the pattern
} config_t;

// Function to generate the pattern
void generate_pattern(config_t *config) {
    int i, j;

    // Initialize the pattern array
    char pattern[MAX_PATTERN_LENGTH];
    memset(pattern, 0, MAX_PATTERN_LENGTH);

    // Set the pattern direction
    if (config->direction == 'H') {
        for (i = 0; i < config->size; i++) {
            for (j = 0; j < config->size; j++) {
                pattern[i * config->size + j] = 'X';
            }
        }
    } else {
        for (i = 0; i < config->size; i++) {
            for (j = 0; j < config->size; j++) {
                pattern[i * config->size + j] = 'O';
            }
        }
    }

    // Set the pattern shape
    if (config->shape == 'L') {
        for (i = 0; i < config->size; i++) {
            for (j = 0; j < config->size; j++) {
                pattern[i * config->size + j] = 'L';
            }
        }
    } else if (config->shape == 'M') {
        for (i = 0; i < config->size; i++) {
            for (j = 0; j < config->size; j++) {
                pattern[i * config->size + j] = 'M';
            }
        }
    } else if (config->shape == 'S') {
        for (i = 0; i < config->size; i++) {
            for (j = 0; j < config->size; j++) {
                pattern[i * config->size + j] = 'S';
            }
        }
    }

    // Print the pattern
    printf("Pattern: %s\n", pattern);
}

int main() {
    config_t config = {
        .direction = 'H',
        .shape = 'L',
        .size = 5
    };

    generate_pattern(&config);

    return 0;
}