//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_KEY_LEN 100
#define MAX_VALUE_LEN 1000
#define MAX_NUM_KEYS 1000
#define MAX_NUM_VALUES 10000

// Structure for a key-value pair
typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
} KeyValuePair;

// Function to compare two strings (case-insensitive)
int strcasecmp(const char *s1, const char *s2) {
    char c1, c2;
    while ((c1 = *s1++) && (c2 = *s2++)) {
        if (tolower(c1)!= tolower(c2)) {
            return c1 - c2;
        }
    }
    return 0;
}

// Function to insert a key-value pair into the database
void insertKeyValue(KeyValuePair *db, int numKeys, char *key, char *value) {
    int i;
    for (i = 0; i < numKeys; i++) {
        if (strcasecmp(db[i].key, key) == 0) {
            // Key already exists, update value
            strcpy(db[i].value, value);
            return;
        }
    }
    // Key does not exist, add new key-value pair
    strcpy(db[numKeys].key, key);
    strcpy(db[numKeys].value, value);
    numKeys++;
}

// Function to search for a key in the database
int searchKey(KeyValuePair *db, int numKeys, char *key) {
    int i;
    for (i = 0; i < numKeys; i++) {
        if (strcasecmp(db[i].key, key) == 0) {
            return i;
        }
    }
    return -1; // Key not found
}

// Function to print all key-value pairs in the database
void printDatabase(KeyValuePair *db, int numKeys) {
    int i;
    for (i = 0; i < numKeys; i++) {
        printf("%s: %s\n", db[i].key, db[i].value);
    }
}

int main() {
    KeyValuePair db[MAX_NUM_KEYS];
    int numKeys = 0;

    // Initialize database with some key-value pairs
    insertKeyValue(db, numKeys, "Name", "John");
    insertKeyValue(db, numKeys, "Age", "30");
    insertKeyValue(db, numKeys, "City", "New York");

    // Print database
    printDatabase(db, numKeys);

    // Search for a key
    int keyIndex = searchKey(db, numKeys, "Name");
    if (keyIndex!= -1) {
        printf("Value for key '%s': %s\n", db[keyIndex].key, db[keyIndex].value);
    } else {
        printf("Key '%s' not found\n", "Name");
    }

    // Insert a new key-value pair
    insertKeyValue(db, numKeys, "Email", "john@example.com");

    // Print updated database
    printDatabase(db, numKeys);

    return 0;
}