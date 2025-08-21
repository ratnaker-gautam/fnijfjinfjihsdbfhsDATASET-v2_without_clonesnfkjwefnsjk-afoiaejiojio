//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1000
#define MAX_DATA 500

typedef struct {
    int size;
    int data[MAX_DATA];
} QRCode;

QRCode generateQRCode(char* data) {
    QRCode qrCode;
    int size = strlen(data);
    int dataCount = 0;

    if (size > MAX_DATA) {
        printf("Error: Data too large.\n");
        exit(1);
    }

    if (size > 0) {
        qrCode.data[dataCount++] = 0;
    }

    for (int i = 0; i < size; i++) {
        qrCode.data[dataCount++] = data[i];
    }

    qrCode.size = dataCount;
    return qrCode;
}

int getModuleValue(int x, int y) {
    int value = 0;

    if (x % 2 == 0 && y % 2 == 0) {
        value = 1;
    } else if (x % 2 == 0 && y % 2 == 1) {
        value = 2;
    } else if (x % 2 == 1 && y % 2 == 0) {
        value = 4;
    } else {
        value = 8;
    }

    return value;
}

void printQRCode(QRCode qrCode) {
    int size = qrCode.size;
    int dataCount = 0;

    for (int i = 0; i < size; i++) {
        if (qrCode.data[i] == 0) {
            for (int j = 0; j < size; j++) {
                printf("  ");
            }
            printf("\n");
        } else {
            int x = 0;
            int y = 0;

            while (dataCount < size * size) {
                int moduleValue = getModuleValue(x, y);

                if (moduleValue == 1) {
                    printf(" X ");
                } else if (moduleValue == 2) {
                    printf("  ");
                } else if (moduleValue == 4) {
                    printf(" * ");
                } else {
                    printf("   ");
                }

                x++;
                if (x == size) {
                    x = 0;
                    y++;
                }

                dataCount++;
            }
        }
    }
}

int main() {
    char* data = "Hello, world! ";
    QRCode qrCode = generateQRCode(data);
    printQRCode(qrCode);

    return 0;
}