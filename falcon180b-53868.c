//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RECORDS 100
#define MAX_FIELD_SIZE 50
#define MAX_QUERY_LENGTH 100

struct Record {
    char *key;
    char *value;
};

int numRecords = 0;
struct Record records[MAX_RECORDS];

void init() {
    numRecords = 0;
}

int addRecord(char *key, char *value) {
    if (numRecords >= MAX_RECORDS) {
        printf("Error: Maximum number of records reached.\n");
        return -1;
    }
    records[numRecords].key = strdup(key);
    records[numRecords].value = strdup(value);
    numRecords++;
    return 0;
}

int searchRecord(char *query) {
    int i;
    for (i = 0; i < numRecords; i++) {
        if (strcasecmp(records[i].key, query) == 0) {
            printf("%s = %s\n", records[i].key, records[i].value);
            return 0;
        }
    }
    printf("Record not found.\n");
    return -1;
}

int deleteRecord(char *query) {
    int i;
    for (i = 0; i < numRecords; i++) {
        if (strcasecmp(records[i].key, query) == 0) {
            free(records[i].key);
            free(records[i].value);
            memmove(&records[i], &records[i+1], sizeof(records[0]) * (numRecords - i - 1));
            numRecords--;
            return 0;
        }
    }
    printf("Record not found.\n");
    return -1;
}

int main() {
    char input[MAX_QUERY_LENGTH];
    int result;

    init();

    while (1) {
        printf("> ");
        fgets(input, MAX_QUERY_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        result = searchRecord(input);
        if (result!= 0) {
            continue;
        }

        result = addRecord(input, "");
        if (result!= 0) {
            continue;
        }

        result = deleteRecord(input);
        if (result!= 0) {
            continue;
        }
    }

    return 0;
}