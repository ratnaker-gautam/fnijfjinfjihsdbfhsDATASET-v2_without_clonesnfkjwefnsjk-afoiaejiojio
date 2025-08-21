//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define SHOCKWAVE_SIZE 50

typedef struct {
    int size;
    char data[MAX_SIZE];
} shockwave_t;

void compress(shockwave_t *sw) {
    int i, j, k, n = sw->size;

    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (sw->data[i] == sw->data[j]) {
                for (k = j + 1; k < n; k++) {
                    if (sw->data[k]!= sw->data[j]) {
                        break;
                    }
                }

                if (k - j + 1 > SHOCKWAVE_SIZE) {
                    break;
                }

                strncpy(sw->data + j, sw->data + k, SHOCKWAVE_SIZE);
                sw->size -= k - j + 1;
                break;
            }
        }
    }
}

void decompress(shockwave_t *sw) {
    int i, j, k, n = sw->size;

    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (sw->data[i] == sw->data[j]) {
                for (k = j + 1; k < n; k++) {
                    if (sw->data[k]!= sw->data[j]) {
                        break;
                    }
                }

                if (k - j + 1 > SHOCKWAVE_SIZE) {
                    break;
                }

                strncpy(sw->data + j, sw->data + k, SHOCKWAVE_SIZE);
                sw->size += k - j + 1;
                break;
            }
        }
    }
}

int main() {
    shockwave_t sw;
    char input[MAX_SIZE], output[MAX_SIZE];
    int i, j, k, n, m;

    printf("Enter a string: ");
    fgets(input, MAX_SIZE, stdin);

    n = strlen(input);
    if (n > MAX_SIZE) {
        printf("String too long!\n");
        exit(1);
    }

    memset(&sw, 0, sizeof(sw));
    strncpy(sw.data, input, n);
    sw.size = n;

    printf("Original string: %s\n", input);

    compress(&sw);

    m = sw.size;
    if (m > MAX_SIZE) {
        printf("Compressed string too long!\n");
        exit(1);
    }

    strncpy(output, sw.data, m);
    printf("Compressed string: %s\n", output);

    decompress(&sw);

    printf("Decompressed string: %s\n", sw.data);

    return 0;
}