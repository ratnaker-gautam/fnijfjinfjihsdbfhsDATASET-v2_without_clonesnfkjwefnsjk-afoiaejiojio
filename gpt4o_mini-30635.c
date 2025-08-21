//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>

#define MAX_THREADS 4
#define BUFFER_SIZE 1024

typedef struct {
    char *json_string;
    char *parsed_result;
} parse_data_t;

void *parse_json(void *arg) {
    parse_data_t *data = (parse_data_t *)arg;
    char *json = data->json_string;
    char *result = (char *)malloc(BUFFER_SIZE * sizeof(char));
    memset(result, 0, BUFFER_SIZE);

    // Example parsing: removing whitespace and finding string values
    char *ptr = json;
    int in_string = 0;
    while (*ptr) {
        if (*ptr == '"') {
            in_string = !in_string;  // toggle in_string state
            if (in_string) {
                strcat(result, "\"");
            }
        } else if (in_string || !isspace(*ptr)) {
            strncat(result, ptr, 1);
        }
        ptr++;
    }
    data->parsed_result = result;
    return NULL;
}

void join_threads(pthread_t *threads) {
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main() {
    const char *json_data[] = {
        "{\"name\": \"John\", \"age\": 30, \"city\": \"New York\"}",
        "{\"name\": \"Jane\", \"age\": 25, \"city\": \"Los Angeles\"}",
        "{\"name\": \"Mike\", \"age\": 35, \"city\": \"Chicago\"}",
        "{\"name\": \"Anna\", \"age\": 28, \"city\": \"Miami\"}"
    };

    pthread_t threads[MAX_THREADS];
    parse_data_t thread_data[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        thread_data[i].json_string = strdup(json_data[i]);
        pthread_create(&threads[i], NULL, parse_json, (void *)&thread_data[i]);
    }

    join_threads(threads);

    printf("Parsed JSON outputs:\n");
    for (int i = 0; i < MAX_THREADS; i++) {
        printf("Thread %d:\nParsed: %s\n\n", i+1, thread_data[i].parsed_result);
        free(thread_data[i].json_string);
        free(thread_data[i].parsed_result);
    }

    return 0;
}