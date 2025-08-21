//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LEN 100

typedef struct {
    char key[MAX_ENTRY_LEN];
    int value;
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

int binary_search(char *key) {
    int left = 0;
    int right = num_entries - 1;

    while (left <= right) {
        int mid = (left + right) / 2;

        if (strcmp(entries[mid].key, key) == 0) {
            return mid;
        } else if (strcmp(entries[mid].key, key) < 0) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1;
}

void add_entry(char *key, int value) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Index is full.\n");
        return;
    }

    int index = binary_search(key);

    if (index == -1) {
        strcpy(entries[num_entries].key, key);
        entries[num_entries].value = value;
        num_entries++;
    } else {
        entries[index].value = value;
    }
}

int get_value(char *key) {
    int index = binary_search(key);

    if (index == -1) {
        printf("Error: Key not found.\n");
        return -1;
    }

    return entries[index].value;
}

int main() {
    add_entry("apple", 1);
    add_entry("banana", 2);
    add_entry("cherry", 3);

    int value = get_value("banana");
    printf("Value for banana: %d\n", value);

    value = get_value("orange");
    printf("Value for orange: %d\n", value);

    return 0;
}