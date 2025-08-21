//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 10000
#define MAX_CODE_SIZE 200

typedef struct {
    char *string;
    int code;
} entry;

entry dictionary[MAX_SIZE];
int next_code = 0;

void init() {
    memset(dictionary, 0, sizeof(dictionary));
}

int get_code(char *string) {
    int i;
    for (i = 0; i < next_code; i++) {
        if (strcmp(dictionary[i].string, string) == 0) {
            return dictionary[i].code;
        }
    }
    dictionary[next_code].string = strdup(string);
    dictionary[next_code].code = next_code;
    return next_code++;
}

void encode(char *source, char *destination) {
    int i, j;
    for (i = 0, j = 0; source[i]!= '\0'; i++) {
        int code = get_code(source + i);
        if (code == -1) {
            destination[j++] = source[i];
        } else {
            destination[j++] = code >> 8;
            destination[j++] = code & 0xff;
        }
    }
    destination[j] = '\0';
}

void decode(char *source, char *destination) {
    int i, j;
    for (i = 0, j = 0; source[i]!= '\0'; i += 2) {
        int code = (source[i] << 8) | source[i + 1];
        if (code == 0) {
            destination[j++] = '\0';
            break;
        }
        strncat(destination, dictionary[code].string, MAX_SIZE - j);
    }
}

int main() {
    char source[MAX_SIZE];
    char destination[MAX_SIZE];

    printf("Enter source string: ");
    scanf("%s", source);

    init();
    encode(source, destination);

    printf("Encoded string: ");
    printf("%s\n", destination);

    decode(destination, source);

    printf("Decoded string: ");
    printf("%s\n", source);

    return 0;
}