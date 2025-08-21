//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 10
#define WHITE " "
#define BLACK "*"

void generate_qr_code(int size, char *data) {
    int i, j, k, x, y, count = 0;
    char *qr_data = (char *)malloc(size * size * sizeof(char));
    for (i = 0; i < size * size; i++) {
        qr_data[i] = WHITE;
    }

    for (i = 0; i < strlen(data); i++) {
        switch (data[i]) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            x = i % size;
            y = i / size;
            for (j = 0; j < size; j++) {
                for (k = 0; k < size; k++) {
                    if (j == x && k == y) {
                        qr_data[count] = BLACK;
                    } else {
                        qr_data[count] = WHITE;
                    }
                    count++;
                }
            }
            break;
        default:
            break;
        }
    }

    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            printf("%c", qr_data[i * size + j]);
        }
        printf("\n");
    }

    free(qr_data);
}

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 1;
    char *data = (char *)malloc(size * sizeof(char));
    for (int i = 0; i < size; i++) {
        data[i] = rand() % 26 + 'a';
    }

    printf("Generated QR code:\n");
    generate_qr_code(size, data);

    free(data);
    return 0;
}