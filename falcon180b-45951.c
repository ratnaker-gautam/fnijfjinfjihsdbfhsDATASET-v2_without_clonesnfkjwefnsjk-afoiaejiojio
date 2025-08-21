//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Cryptic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_KEY_SIZE 32
#define MAX_VALUE_SIZE 256
#define MAX_NUM_KEY_VALUE_PAIRS 100

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} KeyValuePair;

int main() {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    char *token;
    int num_key_value_pairs = 0;
    KeyValuePair key_value_pairs[MAX_NUM_KEY_VALUE_PAIRS];

    fp = fopen("example.log", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        token = strtok(line, " \t\r\n\f\v");
        while (token!= NULL) {
            if (num_key_value_pairs >= MAX_NUM_KEY_VALUE_PAIRS) {
                printf("Maximum number of key-value pairs reached.\n");
                exit(1);
            }
            strcpy(key_value_pairs[num_key_value_pairs].key, token);
            token = strtok(NULL, " \t\r\n\f\v");
            if (token == NULL) {
                printf("Invalid line format.\n");
                exit(1);
            }
            strcpy(key_value_pairs[num_key_value_pairs].value, token);
            num_key_value_pairs++;
            token = strtok(NULL, " \t\r\n\f\v");
        }
    }

    fclose(fp);

    printf("Number of key-value pairs: %d\n", num_key_value_pairs);

    for (int i = 0; i < num_key_value_pairs; i++) {
        printf("Key: %s, Value: %s\n", key_value_pairs[i].key, key_value_pairs[i].value);
    }

    return 0;
}