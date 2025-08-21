//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LEN 100
#define MAX_VALUE_LEN 1000
#define MAX_NUM_KEYS 1000

typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
} KeyValuePair;

int numKeys = 0;
KeyValuePair keys[MAX_NUM_KEYS];

void addKeyValuePair(char* key, char* value) {
    if (numKeys >= MAX_NUM_KEYS) {
        printf("Error: Maximum number of key-value pairs reached.\n");
        return;
    }
    strcpy(keys[numKeys].key, key);
    strcpy(keys[numKeys].value, value);
    numKeys++;
}

int main() {
    char* dbName = "myDatabase.db";
    FILE* dbFile;
    dbFile = fopen(dbName, "rb");
    if (dbFile == NULL) {
        printf("Error: Database file not found.\n");
        return 1;
    }

    char line[MAX_VALUE_LEN];
    while (fgets(line, MAX_VALUE_LEN, dbFile)!= NULL) {
        char* key = strtok(line, ":");
        if (key == NULL) {
            printf("Error: Invalid database format.\n");
            fclose(dbFile);
            return 2;
        }
        char* value = strtok(NULL, ":");
        if (value == NULL) {
            printf("Error: Invalid database format.\n");
            fclose(dbFile);
            return 3;
        }
        addKeyValuePair(key, value);
    }
    fclose(dbFile);

    char* searchKey;
    printf("Enter key to search: ");
    scanf("%s", searchKey);
    int index = -1;
    for (int i = 0; i < numKeys; i++) {
        if (strcmp(keys[i].key, searchKey) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Key not found.\n");
    } else {
        printf("Value: %s\n", keys[index].value);
    }

    return 0;
}