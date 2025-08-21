//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINE_LENGTH 256
#define NUM_TESTS 10000
#define SIZE 1024 * 1024

typedef struct string {
    char data[SIZE];
    size_t len;
} String;

void str_init(String *s) {
    s->len = 0;
}

size_t str_append(String *s, const char *app) {
    size_t len = s->len + strlen(app);
    if (len > SIZE) {
        perror("Error: String is too small.\n");
        exit(EXIT_FAILURE);
    }

    strncat(s->data, app, SIZE - s->len);
    s->len += strlen(app);

    return len;
}

String *str_copy(const String *s) {
    String *new_string = malloc(sizeof(String));

    str_init(new_string);
    str_append(new_string, s->data);

    return new_string;
}

void str_destroy(String *s) {
    free(s);
}

void generate_random_string(String *s) {
    char alphabet[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

    for (size_t i = 0; i < NUM_TESTS; i++) {
        for (size_t j = 0; j < rand() % MAX_LINE_LENGTH; j++) {
            s->data[j] = alphabet[rand() % (sizeof(alphabet) / sizeof(alphabet[0]))];
        }
        s->data[s->len] = '\0';

        String *copy = str_copy(s);
        printf("Test %d: Original String: %s, Copied String: %s\n", i + 1, s->data, copy->data);
        str_destroy(copy);

        s->len = 0;
    }
}

int main() {
    srand(time(NULL));

    String str;
    str_init(&str);

    generate_random_string(&str);

    str_destroy(&str);

    return EXIT_SUCCESS;
}