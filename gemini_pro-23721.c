//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define QR_VERSION 5
#define QR_SIZE (QR_VERSION * 4 + 17)
#define QR_MASK_PATTERN 0

typedef struct {
	uint8_t data;
	uint8_t ecc;
} qr_bit_t;

static qr_bit_t qr_code[QR_SIZE][QR_SIZE];

static void qr_init() {
	for (int i = 0; i < QR_SIZE; i++) {
		for (int j = 0; j < QR_SIZE; j++) {
			qr_code[i][j].data = 0;
			qr_code[i][j].ecc = 0;
		}
	}
}

static void qr_set_bit(int x, int y, uint8_t data, uint8_t ecc) {
	if (x < 0 || x >= QR_SIZE || y < 0 || y >= QR_SIZE) return;
	qr_code[x][y].data = data;
	qr_code[x][y].ecc = ecc;
}

static void qr_generate_finder_patterns() {
	for (int i = 0; i < 7; i++) {
		for (int j = 0; j < 7; j++) {
			if (i != 0 && i != 6 && j != 0 && j != 6) continue;
			qr_set_bit(i, j, 1, 0);
			qr_set_bit(i, QR_SIZE - 1 - j, 1, 0);
			qr_set_bit(QR_SIZE - 1 - i, j, 1, 0);
		}
	}
}

static void qr_generate_alignment_patterns() {
	for (int i = 0; i < QR_VERSION; i++) {
		int x = 6 + (i * 2);
		for (int j = 0; j < QR_VERSION; j++) {
			int y = 6 + (j * 2);
			if (i == 0 || i == QR_VERSION - 1 || j == 0 || j == QR_VERSION - 1) continue;
			qr_set_bit(x, y, 1, 0);
		}
	}
}

static void qr_generate_timing_patterns() {
	for (int i = 8; i < QR_SIZE - 8; i++) {
		if (i % 2 == 0) {
			qr_set_bit(i, 6, 1, 0);
			qr_set_bit(6, i, 1, 0);
		}
	}
}

static void qr_generate_data_bits(const char *data) {
	int x = QR_SIZE - 1;
	int y = QR_SIZE - 1;
	int bit = 0;
	while (*data != '\0') {
		if (qr_code[x][y].data == 0) {
			qr_set_bit(x, y, (*data >> bit) & 1, 0);
			bit++;
			if (bit == 8) {
				bit = 0;
				data++;
			}
		}
		if (x == 0 && y == 0) {
			break;
		}
		if (x == 0 || qr_code[x - 1][y].data != 0) {
			x++;
			y--;
		} else {
			x--;
		}
	}
}

static void qr_generate_ecc_bits() {
	// ...
}

static void qr_generate_mask() {
	// ...
}

static void qr_print() {
	for (int i = 0; i < QR_SIZE; i++) {
		for (int j = 0; j < QR_SIZE; j++) {
			printf("%d ", qr_code[i][j].data);
		}
		printf("\n");
	}
}

int main() {
	qr_init();
	qr_generate_finder_patterns();
	qr_generate_alignment_patterns();
	qr_generate_timing_patterns();
	qr_generate_data_bits("Hello, world!");
	qr_generate_ecc_bits();
	qr_generate_mask();
	qr_print();
	return 0;
}