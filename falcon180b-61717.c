//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 500
#define NUM_BUCKETS 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Record;

typedef struct {
    Record record;
    int next;
} Bucket;

Bucket *buckets[NUM_BUCKETS];

int hash_function(char *key) {
    int sum = 0;
    int i = 0;
    while (key[i]) {
        sum += key[i];
        i++;
    }
    return sum % NUM_BUCKETS;
}

void insert_record(char *key, char *value) {
    int index = hash_function(key);
    Bucket *bucket = buckets[index];
    while (bucket!= NULL) {
        if (strcmp(bucket->record.key, key) == 0) {
            strcpy(bucket->record.value, value);
            return;
        }
        bucket = bucket->next;
    }
    Bucket *new_bucket = (Bucket *)malloc(sizeof(Bucket));
    strcpy(new_bucket->record.key, key);
    strcpy(new_bucket->record.value, value);
    new_bucket->next = buckets[index];
    buckets[index] = new_bucket;
}

void search_record(char *key) {
    int index = hash_function(key);
    Bucket *bucket = buckets[index];
    while (bucket!= NULL) {
        if (strcmp(bucket->record.key, key) == 0) {
            printf("Key: %s, Value: %s\n", bucket->record.key, bucket->record.value);
            return;
        }
        bucket = bucket->next;
    }
    printf("Record not found.\n");
}

int main() {
    int choice, i;
    char key[MAX_KEY_LENGTH], value[MAX_VALUE_LENGTH];

    for (i = 0; i < NUM_BUCKETS; i++) {
        buckets[i] = NULL;
    }

    while (1) {
        printf("1. Insert Record\n2. Search Record\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Key: ");
                scanf("%s", key);
                printf("Enter Value: ");
                scanf("%s", value);
                insert_record(key, value);
                break;
            case 2:
                printf("Enter Key to Search: ");
                scanf("%s", key);
                search_record(key);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid Choice.\n");
        }
    }

    return 0;
}