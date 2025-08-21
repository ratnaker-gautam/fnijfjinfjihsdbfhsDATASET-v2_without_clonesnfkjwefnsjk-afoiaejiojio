//MISTRAL-7B DATASET v1.0 Category: URL Sanitizer ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 101

typedef struct HashNode {
    char key;
    int value;
} HashNode;

HashNode table[TABLE_SIZE];

void init_table() {
    int i;

    for (i = 0; i < TABLE_SIZE; i++) {
        table[i].key = i;
        table[i].value = -1;
    }
}

int hash_func(int key) {
    return key % TABLE_SIZE;
}

int get_index(int key) {
    int hash = hash_func(key);
    int i = hash;

    do {
        if (table[i].key == key && table[i].value != -1) {
            return i;
        }
        i = (i + 1) % TABLE_SIZE;
    } while (i != hash);

    return -1;
}

void put_in_table(int key, int value) {
    int index = get_index(key);

    if (index == -1) {
        index = hash_func(key);

        while (table[index].key != 0) {
            index = (index + 1) % TABLE_SIZE;
        }

        table[index].key = key;
        table[index].value = value;
    }
}

void remove_from_table(int key) {
    int index = get_index(key);

    if (index != -1) {
        table[index].value = -1;
    }
}

void sanitize_url(char *url) {
    int i, len = strlen(url);
    char clean_url[len + 1];

    for (i = 0; i < len; i++) {
        char c = url[i];

        if (isalnum(c) || c == '_' || c == '-' || c == '/') {
            clean_url[i] = c;
            put_in_table((int)c, i);
        } else {
            remove_from_table((int)c);
        }
    }

    clean_url[len] = '\0';
    printf("Sanitized URL: %s\n", clean_url);
}

int main() {
    init_table();

    char url[1024];

    printf("Enter a URL to sanitize: ");
    scanf("%s", url);

    sanitize_url(url);

    return 0;
}