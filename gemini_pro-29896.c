//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: Dennis Ritchie
#include <stdlib.h>
#include <stdio.h>
#include <inttypes.h>

#define QR_SIZE 21

typedef struct {
	uint8_t data[QR_SIZE * QR_SIZE];
	int size;
} QRCode;

void qr_init(QRCode *qr) {
	qr->size = QR_SIZE;
	for (int i = 0; i < qr->size * qr->size; i++)
		qr->data[i] = 255;
}

void qr_draw_finder_pattern(QRCode *qr, int x, int y, int size) {
	int i, j;
	for (i = -size; i <= size; i++) {
		for (j = -size; j <= size; j++) {
			if (i == 0 || j == 0 ||
				abs(i) == size || abs(j) == size)
				qr->data[(y + i) * qr->size + (x + j)] = 255;
		}
	}
}

void qr_draw_alignment_pattern(QRCode *qr, int x, int y, int size) {
	int i, j;
	for (i = -size; i <= size; i++) {
		for (j = -size; j <= size; j++) {
			if (abs(i) <= 1 || abs(j) == size ||
				abs(j) <= 1 || abs(i) == size)
				qr->data[(y + i) * qr->size + (x + j)] = 255;
		}
	}
}

void qr_draw_dark_module(QRCode *qr, int x, int y) {
	qr->data[y * qr->size + x] = 0;
}

void qr_draw_text(QRCode *qr, char *text) {
	int i = 0;
	int x = 4;
	int y = 6;
	while (*text != '\0') {
		qr_draw_dark_module(qr, x, y);
		i++;
		x += 2;
		if (x >= qr->size - 4) {
			y += 2;
			x = 4;
		}
		text++;
	}
}

void qr_print(QRCode *qr) {
	int i, j;
	for (i = 0; i < qr->size; i++) {
		for (j = 0; j < qr->size; j++) {
			if (qr->data[i * qr->size + j] == 0)
				printf("██");
			else
				printf("  ");
		}
		printf("\n");
	}
}

int main() {
	QRCode qr;

	qr_init(&qr);
	qr_draw_finder_pattern(&qr, 0, 0, 7);
	qr_draw_finder_pattern(&qr, qr.size - 7, 0, 7);
	qr_draw_finder_pattern(&qr, 0, qr.size - 7, 7);
	qr_draw_alignment_pattern(&qr, 1, 1, 2);
	qr_draw_alignment_pattern(&qr, qr.size - 3, 1, 2);
	qr_draw_alignment_pattern(&qr, 1, qr.size - 3, 2);
	qr_draw_dark_module(&qr, 8, 8);
	qr_draw_dark_module(&qr, 8, 8 + 1);
	qr_draw_dark_module(&qr, 8, 8 + 2);
	qr_draw_dark_module(&qr, 8 + 1, 8);
	qr_draw_dark_module(&qr, 8 + 1, 8 + 1);
	qr_draw_dark_module(&qr, 8 + 1, 8 + 2);
	qr_draw_dark_module(&qr, 8 + 2, 8);
	qr_draw_dark_module(&qr, 8 + 2, 8 + 1);
	qr_draw_dark_module(&qr, 8 + 2, 8 + 2);
	qr_draw_text(&qr, "Dennis Ritchie");
	qr_print(&qr);

	return 0;
}