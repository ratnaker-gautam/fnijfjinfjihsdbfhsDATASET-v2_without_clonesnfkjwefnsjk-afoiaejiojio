//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define QR_VERSION 9
#define QR_SIZE (QR_VERSION * 4 + 17)
#define QR_DATA_SIZE (QR_SIZE * QR_SIZE)

static unsigned char qr_data[QR_DATA_SIZE];

static void qr_init() {
    memset(qr_data, 0, sizeof(qr_data));
    for (int i = 0; i < QR_SIZE; i++) {
        qr_data[i * QR_SIZE + i] = 1;
        qr_data[(QR_SIZE - 1 - i) * QR_SIZE + i] = 1;
        qr_data[i * QR_SIZE + (QR_SIZE - 1 - i)] = 1;
    }
    qr_data[7 * QR_SIZE + 7] = 1;
}

static void qr_set_finder_pattern() {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            qr_data[i * QR_SIZE + j] = 1;
            qr_data[i * QR_SIZE + (QR_SIZE - 1 - j)] = 1;
            qr_data[(QR_SIZE - 1 - i) * QR_SIZE + j] = 1;
        }
    }
}

static void qr_set_alignment_pattern() {
    int ap_pos[] = {17, 32, 18, 29, 19, 28, 20, 27, 21, 26, 22, 25, 23, 24};
    for (int i = 0; i < 14; i++) {
        for (int j = -1; j <= 1; j++) {
            for (int k = -1; k <= 1; k++) {
                qr_data[ap_pos[i] * QR_SIZE + j + QR_VERSION * 2 + 2] = 1;
                qr_data[ap_pos[i] * QR_SIZE + k + QR_VERSION * 2 + 2] = 1;
                qr_data[j + QR_VERSION * 2 + 2 + QR_SIZE * (ap_pos[i] + 1)] = 1;
                qr_data[k + QR_VERSION * 2 + 2 + QR_SIZE * (ap_pos[i] + 1)] = 1;
            }
        }
    }
}

static void qr_set_timing_pattern() {
    for (int i = 6; i < QR_SIZE; i += 2) {
        for (int j = 0; j < 6; j++) {
            qr_data[i * QR_SIZE + j] = 1;
            qr_data[j * QR_SIZE + i] = 1;
        }
    }
}

static void qr_set_dark_module() {
    qr_data[8 * QR_SIZE + QR_VERSION * 2 + 3] = 1;
}

static void qr_set_version() {
    int version_info = (QR_VERSION << 12) | 0x11;
    for (int i = 0; i < 18; i++) {
        if (version_info & (1 << (17 - i))) {
            qr_data[(QR_SIZE - 11 + i % 3) * QR_SIZE + QR_VERSION * 2 - i / 3 - 2] = 1;
        }
    }
}

static void qr_set_data(unsigned char *data, int size) {
    int x = QR_VERSION * 2;
    int y = QR_VERSION * 2 + 3;
    int w = QR_SIZE - 1;
    int h = QR_SIZE - 1;
    int dir = 1;
    int index = 0;
    while (index < size) {
        if (x == w && y == 0) {
            x -= 2;
            y += 4;
            dir = -dir;
        } else if (x == 0 && y == h) {
            x += 4;
            y -= 2;
            dir = -dir;
        } else if (x == w && y == h) {
            x -= 2;
            y += 4;
            dir = -dir;
        } else if (x == 0 && y == 0) {
            x += 4;
            y -= 2;
            dir = -dir;
        } else if (y == h && qr_data[x * QR_SIZE + y - 1] && !qr_data[(x - 1) * QR_SIZE + y]) {
            x -= 2;
            y += 4;
            dir = -dir;
        } else if (x == w && qr_data[(x - 1) * QR_SIZE + y] && !qr_data[x * QR_SIZE + y - 1]) {
            x += 4;
            y -= 2;
            dir = -dir;
        }
        qr_data[y * QR_SIZE + x] = data[index++];
        x += dir;
        y -= dir;
    }
}

static void qr_set_mask() {
    int mask = 0;
    for (int y = 0; y < QR_SIZE; y++) {
        for (int x = 0; x < QR_SIZE; x++) {
            if (qr_data[y * QR_SIZE + x]) {
                continue;
            }
            int s = (x + y) % 2 == 0 ? y : x;
            if (s % 3 == mask) {
                qr_data[y * QR_SIZE + x] = 1;
            }
        }
    }
}

static void qr_print() {
    for (int i = 0; i < QR_SIZE; i++) {
        for (int j = 0; j < QR_SIZE; j++) {
            printf("%d ", qr_data[i * QR_SIZE + j]);
        }
        printf("\n");
    }
}

int main() {
    qr_init();
    qr_set_finder_pattern();
    qr_set_alignment_pattern();
    qr_set_timing_pattern();
    qr_set_dark_module();
    qr_set_version();
    qr_set_data("Hello World!", strlen("Hello World!"));
    qr_set_mask();
    qr_print();
    return 0;
}