//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <ctype.h>

#define MAX_BUFFER 1024
#define MAX_TOKENS 100

typedef struct {
    char *json;
    char *tokens[MAX_TOKENS];
    int count;
} JsonData;

void *tokenize_json(void *arg) {
    JsonData *data = (JsonData *)arg;
    char *json = data->json;
    char buffer[MAX_BUFFER];
    int index = 0;
    int token_start = -1;

    for (int i = 0; json[i] != '\0'; i++) {
        char current = json[i];

        if (isspace(current)) {
            if (token_start != -1) { // end of token
                buffer[index] = '\0';
                data->tokens[data->count++] = strdup(buffer);
                index = 0;
                token_start = -1;
            }
        } else {
            if (token_start == -1) { // start of token
                token_start = i;
            }
            buffer[index++] = current;
        }
    }

    if (token_start != -1) { // catch the last token
        buffer[index] = '\0';
        data->tokens[data->count++] = strdup(buffer);
    }

    return NULL;
}

void *print_tokens(void *arg) {
    JsonData *data = (JsonData *)arg;

    for (int i = 0; i < data->count; i++) {
        printf("Token %d: %s\n", i + 1, data->tokens[i]);
        free(data->tokens[i]); // clean up memory
    }

    return NULL;
}

int main() {
    JsonData data;
    
    char *input_json = "{ \"name\": \"John\", \"age\": 30, \"city\": \"New York\" }";
    data.json = input_json;
    data.count = 0;

    pthread_t tokenizer_thread, printer_thread;

    // Launch tokenizer thread
    if (pthread_create(&tokenizer_thread, NULL, tokenize_json, &data) != 0) {
        fprintf(stderr, "Error creating tokenizer thread\n");
        return 1;
    }

    // Wait for tokenizer to complete
    pthread_join(tokenizer_thread, NULL);

    // Launch printer thread
    if (pthread_create(&printer_thread, NULL, print_tokens, &data) != 0) {
        fprintf(stderr, "Error creating printer thread\n");
        return 1;
    }

    // Wait for printer to complete
    pthread_join(printer_thread, NULL);
    
    return 0;
}