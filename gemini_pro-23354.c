//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

// Custom hash function for strings
unsigned long hash(const char *str) {
    unsigned long h = 5381;
    int c;
    while ((c = *str++)) {
        h = ((h << 5) + h) ^ c;
    }
    return h;
}

// Custom hash table to store Levenshtein distances
typedef struct {
    char *key;
    int value;
    struct le_hash *next;
} le_hash;

le_hash *le_hash_table[1000];

le_hash *le_hash_insert(const char *key, int value) {
    unsigned long h = hash(key) % 1000;
    le_hash *new = malloc(sizeof(le_hash));
    new->key = strdup(key);
    new->value = value;
    new->next = le_hash_table[h];
    le_hash_table[h] = new;
    return new;
}

int le_hash_lookup(const char *key) {
    unsigned long h = hash(key) % 1000;
    le_hash *entry = le_hash_table[h];
    while (entry != NULL) {
        if (strcmp(entry->key, key) == 0) {
            return entry->value;
        }
        entry = entry->next;
    }
    return -1;
}

// Levenshtein distance function
int le_distance(const char *str1, const char *str2) {
    // Check for empty strings
    if (*str1 == '\0') {
        return strlen(str2);
    }
    if (*str2 == '\0') {
        return strlen(str1);
    }

    // Get the Levenshtein distance from the hash table
    char key[strlen(str1) + strlen(str2) + 1];
    sprintf(key, "%s,%s", str1, str2);
    int distance = le_hash_lookup(key);
    if (distance != -1) {
        return distance;
    }

    // Calculate the Levenshtein distance recursively
    int cost = (*str1 == *str2) ? 0 : 1;
    int min1 = le_distance(str1 + 1, str2) + 1;
    int min2 = le_distance(str1, str2 + 1) + 1;
    int min3 = le_distance(str1 + 1, str2 + 1) + cost;
    distance = fmin(fmin(min1, min2), min3);

    // Insert the Levenshtein distance into the hash table
    le_hash_insert(key, distance);

    return distance;
}

int main() {
    char str1[] = "kitten";
    char str2[] = "sitting";

    int distance = le_distance(str1, str2);

    printf("Levenshtein distance between '%s' and '%s': %d\n", str1, str2, distance);

    return 0;
}