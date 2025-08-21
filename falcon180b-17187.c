//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 100000
#define MAX_CODE_SIZE 1000

typedef struct {
    char *string;
    int code;
    bool is_code;
} Dictionary;

Dictionary dictionary[MAX_CODE_SIZE];
int dictionary_size = 0;

void add_to_dictionary(char *string) {
    if (dictionary_size >= MAX_CODE_SIZE) {
        printf("Dictionary is full\n");
        return;
    }

    dictionary[dictionary_size].string = string;
    dictionary[dictionary_size].is_code = false;

    dictionary_size++;
}

void print_dictionary() {
    for (int i = 0; i < dictionary_size; i++) {
        printf("%s - %d\n", dictionary[i].string, dictionary[i].code);
    }
}

int get_code(char *string) {
    for (int i = 0; i < dictionary_size; i++) {
        if (strcmp(string, dictionary[i].string) == 0) {
            return dictionary[i].code;
        }
    }

    return -1;
}

int main() {
    char input[MAX_SIZE];
    int code = 0;
    bool is_code = false;

    printf("Enter the text to compress:\n");
    fgets(input, MAX_SIZE, stdin);

    char *token = strtok(input, " ");
    while (token!= NULL) {
        if (strcmp(token, "code") == 0) {
            is_code = true;
        } else if (strcmp(token, "endcode") == 0) {
            is_code = false;
        } else if (is_code) {
            int code_value = atoi(token);
            if (code_value < 0 || code_value >= MAX_CODE_SIZE) {
                printf("Invalid code value\n");
                exit(1);
            }

            if (get_code(token)!= -1) {
                printf("Duplicate code\n");
                exit(1);
            }

            dictionary[code_value].string = token;
            dictionary[code_value].is_code = true;
            dictionary[code_value].code = code;
            code++;
        } else {
            int code_value = get_code(token);
            if (code_value == -1) {
                add_to_dictionary(token);
                code_value = code;
                code++;
            }

            printf("%d ", code_value);
        }

        token = strtok(NULL, " ");
    }

    printf("\n");
    print_dictionary();

    return 0;
}