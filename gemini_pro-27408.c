//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1024

typedef struct {
    char *data;
    int len;
} string_t;

string_t *new_string(const char *str) {
    string_t *s = malloc(sizeof(string_t));
    s->data = malloc(strlen(str) + 1);
    strcpy(s->data, str);
    s->len = strlen(str);
    return s;
}

void free_string(string_t *s) {
    free(s->data);
    free(s);
}

string_t *compress(string_t *s) {
    string_t *compressed = new_string("");
    int count = 1;
    for (int i = 0; i < s->len; i++) {
        if (i + 1 < s->len && s->data[i] == s->data[i + 1]) {
            count++;
        } else {
            char buf[100];
            sprintf(buf, "%d%c", count, s->data[i]);
            strcat(compressed->data, buf);
            count = 1;
        }
    }
    return compressed;
}

string_t *decompress(string_t *s) {
    string_t *decompressed = new_string("");
    int count = 0;
    for (int i = 0; i < s->len; i++) {
        if (isdigit(s->data[i])) {
            count = count * 10 + (s->data[i] - '0');
        } else {
            for (int j = 0; j < count; j++) {
                strcat(decompressed->data, &s->data[i]);
            }
            count = 0;
        }
    }
    return decompressed;
}

int main() {
    string_t *s = new_string("AAABBBCCCDDD");
    string_t *compressed = compress(s);
    string_t *decompressed = decompress(compressed);

    printf("Original: %s\n", s->data);
    printf("Compressed: %s\n", compressed->data);
    printf("Decompressed: %s\n", decompressed->data);

    free_string(s);
    free_string(compressed);
    free_string(decompressed);

    return 0;
}