//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define QR_MAX_SIZE 4096
#define QR_MAX_MODULES 177

struct qr_code {
    int size;
    int modules[QR_MAX_MODULES];
};

struct qr_code *qrcode_generate(char *data, int len) {
    struct qr_code *qrcode = malloc(sizeof(struct qr_code));
    qrcode->size = 1;
    qrcode->modules[0] = 0;

    int i, j, k, count = 0;
    for (i = 0; i < len; i++) {
        if (isdigit(data[i])) {
            count++;
            if (count == 4) {
                count = 0;
                qrcode->size++;
            }
        }
    }

    if (count!= 0) {
        qrcode->size++;
        count = 0;
    }

    for (i = 0; i < len; i++) {
        if (isdigit(data[i])) {
            count++;
            if (count == 4) {
                count = 0;
                qrcode->modules[k++] = 0;
            }
        } else {
            int c = tolower(data[i]) - 'a';
            if (c >= 0 && c <= 25) {
                qrcode->modules[k++] = 1;
            }
        }
    }

    if (count!= 0) {
        qrcode->modules[k++] = 0;
    }

    return qrcode;
}

void qrcode_print(struct qr_code *qrcode) {
    int i, j;
    for (i = 0; i < qrcode->size; i++) {
        for (j = 0; j < qrcode->size; j++) {
            if (qrcode->modules[i * qrcode->size + j] == 0) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}

int main() {
    char *data = "https://example.com";
    struct qr_code *qrcode = qrcode_generate(data, strlen(data));
    qrcode_print(qrcode);

    free(qrcode);
    return 0;
}