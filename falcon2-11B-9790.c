//Falcon2-11B DATASET v1.0 Category: Database Indexing System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLUMNS 5
#define MAX_KEY_LENGTH 50

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_COLUMNS][MAX_KEY_LENGTH];
} DatabaseRecord;

DatabaseRecord database[MAX_ROWS];

int main() {
    char key[MAX_KEY_LENGTH];
    char value[MAX_COLUMNS][MAX_KEY_LENGTH];

    // Initialize database
    for(int i=0; i<MAX_ROWS; i++) {
        database[i].key[0] = '\0';
        strcpy(database[i].value[0], "value");
        strcpy(database[i].value[1], "value");
        strcpy(database[i].value[2], "value");
        strcpy(database[i].value[3], "value");
        strcpy(database[i].value[4], "value");
    }

    printf("Enter key to search: ");
    fgets(key, MAX_KEY_LENGTH, stdin);
    key[strcspn(key, "\n")] = '\0';

    int index = -1;
    for(int i=0; i<MAX_ROWS; i++) {
        if(strcmp(database[i].key, key) == 0) {
            index = i;
            break;
        }
    }

    if(index == -1) {
        printf("Key not found\n");
    } else {
        printf("Key found at index %d\n", index);
        printf("Key: %s\n", database[index].key);
        printf("Values: ");
        for(int j=0; j<MAX_COLUMNS; j++) {
            printf("%s ", database[index].value[j]);
        }
        printf("\n");
    }

    return 0;
}