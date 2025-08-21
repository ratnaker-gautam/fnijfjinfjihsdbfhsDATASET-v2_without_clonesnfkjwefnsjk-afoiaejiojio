//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Record;

int compare_keys(const void *a, const void *b) {
    const char *key1 = ((const Record *)a)->key;
    const char *key2 = ((const Record *)b)->key;
    return strcmp(key1, key2);
}

int main() {
    FILE *file;
    Record records[100];
    int num_records = 0;
    char line[MAX_VALUE_LENGTH];

    // Open the database file for reading
    file = fopen("database.txt", "r");
    if (file == NULL) {
        printf("Error opening database file.\n");
        exit(1);
    }

    // Read each line from the file and store it in the records array
    while (fgets(line, MAX_VALUE_LENGTH, file)!= NULL) {
        Record record;
        strcpy(record.key, line);
        record.value[0] = '\0';
        records[num_records++] = record;
    }

    // Sort the records array by key
    qsort(records, num_records, sizeof(Record), compare_keys);

    // Print the sorted records
    printf("Sorted records:\n");
    for (int i = 0; i < num_records; i++) {
        printf("%s: %s\n", records[i].key, records[i].value);
    }

    // Close the database file
    fclose(file);

    return 0;
}