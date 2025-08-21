//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_CHAR 256

typedef struct char_freq {
    char ch;
    int count;
} char_freq_t;

typedef struct char_freq_map {
    char_freq_t data[MAX_CHAR];
    int size;
} char_freq_map_t;

void initialize_char_freq_map(char_freq_map_t *map) {
    for (int i = 0; i < MAX_CHAR; ++i) {
        map->data[i].ch = (char)i;
        map->data[i].count = 0;
    }
    map->size = MAX_CHAR;
}

int find_char_index(char_freq_map_t *map, char c) {
    for (int i = 0; i < map->size; ++i) {
        if (map->data[i].ch == c) {
            return i;
        }
    }
    return -1;
}

void increment_char_freq(char_freq_map_t *map, char c) {
    int index = find_char_index(map, c);
    if (index != -1) {
        ++map->data[index].count;
    }
}

void print_char_freq(char_freq_map_t *map) {
    printf("\nCharacter frequency map:\n");
    for (int i = 0; i < map->size; ++i) {
        printf("%c : %d\n", map->data[i].ch, map->data[i].count);
    }
}

void process_string(char *str, char_freq_map_t *map) {
    for (int i = 0; i < strlen(str); ++i) {
        increment_char_freq(map, str[i]);
    }
}

int main() {
    char_freq_map_t map;
    initialize_char_freq_map(&map);

    char str[] = "The quick brown fox jumps over the lazy dog";
    process_string(str, &map);
    print_char_freq(&map);

    return 0;
}