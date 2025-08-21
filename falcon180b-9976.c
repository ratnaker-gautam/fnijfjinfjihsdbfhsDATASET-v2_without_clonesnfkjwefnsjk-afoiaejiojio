//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000

typedef struct {
    char *data;
    int size;
} string_t;

string_t new_string(int size) {
    string_t s = {(char *)malloc(size * sizeof(char)), size};
    if (s.data == NULL) {
        printf("Error: memory allocation failed.\n");
        exit(1);
    }
    return s;
}

string_t copy_string(string_t s) {
    string_t t = new_string(s.size);
    strcpy(t.data, s.data);
    return t;
}

string_t concat_strings(string_t s1, string_t s2) {
    string_t t = new_string(s1.size + s2.size);
    strcpy(t.data, s1.data);
    strcat(t.data, s2.data);
    return t;
}

void print_string(string_t s) {
    printf("%s", s.data);
}

int main() {
    string_t input = new_string(0);
    string_t output = new_string(0);

    printf("Enter a string: ");
    fgets(input.data, MAX_SIZE, stdin);
    input.size = strlen(input.data) - 1; // exclude newline character

    output = concat_strings(output, copy_string(input));

    int i = 0;
    while (i < input.size) {
        if (isalpha(input.data[i])) {
            output = concat_strings(output, copy_string(input));
            i++;
        } else {
            i++;
        }
    }

    print_string(output);

    free(input.data);
    free(output.data);

    return 0;
}