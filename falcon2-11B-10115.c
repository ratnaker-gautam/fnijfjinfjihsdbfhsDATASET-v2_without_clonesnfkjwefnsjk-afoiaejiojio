//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <sys/time.h>

typedef struct spam_data {
    char* text;
    int length;
} spam_data;

typedef struct spam_data_array {
    spam_data* data;
    int size;
    int capacity;
} spam_data_array;

spam_data_array* create_spam_data_array(int capacity) {
    spam_data_array* array = (spam_data_array*) malloc(sizeof(spam_data_array));
    array->data = (spam_data*) malloc(capacity * sizeof(spam_data));
    array->size = 0;
    array->capacity = capacity;
    return array;
}

void add_spam_data(spam_data_array* array, char* text, int length) {
    if (array->size >= array->capacity) {
        array->capacity *= 2;
        array->data = (spam_data*) realloc(array->data, array->capacity * sizeof(spam_data));
    }
    array->data[array->size].text = (char*) malloc(length * sizeof(char));
    strcpy(array->data[array->size].text, text);
    array->data[array->size].length = length;
    array->size++;
}

void free_spam_data_array(spam_data_array* array) {
    for (int i = 0; i < array->size; i++) {
        free(array->data[i].text);
    }
    free(array->data);
    free(array);
}

bool is_spam(spam_data_array* array, char* text, int length) {
    if (array->size == 0) {
        return false;
    }
    int i;
    for (i = 0; i < array->size; i++) {
        if (strncmp(array->data[i].text, text, length) == 0) {
            return true;
        }
    }
    return false;
}

int main() {
    spam_data_array* array = create_spam_data_array(10);
    add_spam_data(array, "buy now", 6);
    add_spam_data(array, "click here", 6);
    add_spam_data(array, "subscribe now", 8);
    add_spam_data(array, "limited time offer", 14);
    add_spam_data(array, "act fast", 6);
    add_spam_data(array, "don't miss out", 11);
    add_spam_data(array, "get it now", 6);
    add_spam_data(array, "free trial", 8);
    add_spam_data(array, "act today", 8);
    add_spam_data(array, "sign up now", 9);
    add_spam_data(array, "last chance", 8);

    if (is_spam(array, "buy now", 6)) {
        printf("The word 'buy' is found in the spam data.\n");
    }
    if (is_spam(array, "subscribe now", 8)) {
        printf("The word'subscribe' is found in the spam data.\n");
    }
    if (is_spam(array, "limited time offer", 14)) {
        printf("The word 'offer' is found in the spam data.\n");
    }
    if (is_spam(array, "act fast", 6)) {
        printf("The word 'act' is found in the spam data.\n");
    }
    if (is_spam(array, "don't miss out", 11)) {
        printf("The word'miss' is found in the spam data.\n");
    }
    if (is_spam(array, "get it now", 6)) {
        printf("The word 'get' is found in the spam data.\n");
    }
    if (is_spam(array, "free trial", 8)) {
        printf("The word 'trial' is found in the spam data.\n");
    }
    if (is_spam(array, "act today", 8)) {
        printf("The word 'today' is found in the spam data.\n");
    }
    if (is_spam(array, "sign up now", 9)) {
        printf("The word'sign' is found in the spam data.\n");
    }
    if (is_spam(array, "last chance", 8)) {
        printf("The word 'chance' is found in the spam data.\n");
    }
    printf("Done.\n");

    free_spam_data_array(array);
    return 0;
}