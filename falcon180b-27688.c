//Falcon-180B DATASET v1.0 Category: Database querying ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATA_SIZE 100
#define MAX_QUERY_SIZE 200

typedef struct {
    char key[MAX_DATA_SIZE];
    char value[MAX_DATA_SIZE];
} Data;

typedef struct {
    char *query;
    int num_results;
    Data *results;
} Query;

void execute_query(Data *data, int num_data, Query *query) {
    int i, j, k;
    char *token;
    char *key;
    char *value;
    char *delimiter = "=";
    char *query_copy = malloc(MAX_QUERY_SIZE);
    strcpy(query_copy, query->query);

    token = strtok(query_copy, " ");
    while (token!= NULL) {
        if (strstr(token, "SELECT") == token) {
            token = strtok(NULL, " ");
            key = strtok(NULL, " ");

            for (i = 0; i < num_data; i++) {
                if (strcmp(data[i].key, key) == 0) {
                    query->results[query->num_results++] = data[i];
                    break;
                }
            }
        } else if (strstr(token, "INSERT") == token) {
            token = strtok(NULL, " ");
            key = strtok(NULL, " ");
            value = strtok(NULL, " ");

            for (i = 0; i < num_data; i++) {
                if (strcmp(data[i].key, key) == 0) {
                    strcpy(data[i].value, value);
                    break;
                }
            }
        }
        token = strtok(NULL, " ");
    }

    free(query_copy);
}

int main() {
    int i;
    Data data[MAX_DATA_SIZE];
    Query query;

    for (i = 0; i < MAX_DATA_SIZE; i++) {
        strcpy(data[i].key, "");
        strcpy(data[i].value, "");
    }

    strcpy(data[0].key, "name");
    strcpy(data[0].value, "John");

    strcpy(data[1].key, "age");
    strcpy(data[1].value, "30");

    strcpy(data[2].key, "gender");
    strcpy(data[2].value, "male");

    strcpy(query.query, "SELECT name WHERE age > 25");
    query.num_results = 0;
    execute_query(data, 3, &query);

    for (i = 0; i < query.num_results; i++) {
        printf("Result %d: %s = %s\n", i+1, query.results[i].key, query.results[i].value);
    }

    return 0;
}