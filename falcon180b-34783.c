//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_KEYS 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValue;

int numKeys;
KeyValue keys[MAX_NUM_KEYS];

void loadKeys(FILE* file) {
    char line[MAX_VALUE_LENGTH];
    while (fgets(line, MAX_VALUE_LENGTH, file)!= NULL) {
        int keyLength = strlen(line);
        if (keyLength > MAX_KEY_LENGTH) {
            printf("Error: Key length exceeds maximum limit.\n");
            exit(1);
        }
        strcpy(keys[numKeys].key, line);
        numKeys++;
    }
}

int binarySearch(char* target, int start, int end) {
    while (start <= end) {
        int mid = start + (end - start) / 2;
        int cmp = strcmp(target, keys[mid].key);
        if (cmp == 0) {
            return mid;
        } else if (cmp < 0) {
            end = mid - 1;
        } else {
            start = mid + 1;
        }
    }
    return -1;
}

int main() {
    FILE* file = fopen("keys.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open keys file.\n");
        exit(1);
    }
    loadKeys(file);
    fclose(file);

    char searchKey[MAX_KEY_LENGTH];
    printf("Enter search key: ");
    scanf("%s", searchKey);

    int index = binarySearch(searchKey, 0, numKeys - 1);
    if (index == -1) {
        printf("Key not found.\n");
    } else {
        printf("Value: %s\n", keys[index].value);
    }

    return 0;
}