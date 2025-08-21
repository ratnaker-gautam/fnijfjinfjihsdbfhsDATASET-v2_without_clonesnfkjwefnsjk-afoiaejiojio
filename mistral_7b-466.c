//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define BUF_SIZE 1024
#define MAX_ORDER 12

typedef struct {
    int order;
    float *corr;
} Autocorrelation;

Autocorrelation init_ac(int order) {
    Autocorrelation ac = {.order = order};
    ac.corr = calloc(order + 1, sizeof(float));
    return ac;
}

void calc_ac(Autocorrelation *ac, const char *data, int len) {
    int i, j;
    for (i = 0; i <= ac->order; i++) {
        ac->corr[i] = 0.0f;
    }

    for (i = 0; i < len - ac->order; i++) {
        for (j = 0; j <= ac->order; j++) {
            ac->corr[j] += (data[i + j] == data[i]) ? 1.0f : 0.0f;
        }
    }
}

void encode(const Autocorrelation *ac, const char *data, int len, char *out) {
    int i, j, code;
    float max_corr = -INFINITY;

    for (i = 0; i < ac->order; i++) {
        if (ac->corr[i] > max_corr) {
            max_corr = ac->corr[i];
            code = i;
        }
    }

    for (i = 0; i < len; i++) {
        for (j = 0; j <= ac->order; j++) {
            if (data[i] == data[i - j]) {
                out[i] = code + '0';
                break;
            }
        }

        if (j == ac->order + 1) {
            out[i] = data[i] + '0';
        }
    }
}

void decode(const char *data, int len, char *out) {
    int i, j, code;

    for (i = 0; i < len; i++) {
        if (data[i] >= '0' && data[i] <= '9') {
            code = data[i] - '0';
            for (j = 0; j <= MAX_ORDER; j++) {
                out[i - j] = out[i - j] == code ? data[i] : out[i - j];
            }
        } else {
            out[i] = data[i];
        }
    }
}

int main() {
    const char *data = "aaabbbbbbbbbccccaacccc";
    Autocorrelation ac = init_ac(MAX_ORDER);
    char in[BUF_SIZE], out[BUF_SIZE];
    int len = strlen(data);

    calc_ac(&ac, data, len);

    strcpy(in, data);
    encode(&ac, data, len, out);

    printf("Original data: %s\n", data);
    printf("Encoded data: %s\n", out);

    strcpy(in, out);
    decode(in, strlen(in), out);

    printf("Decoded data: %s\n", out);

    free(ac.corr);

    return 0;
}