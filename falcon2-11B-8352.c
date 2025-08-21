//Falcon2-11B DATASET v1.0 Category: QR code generator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to generate a QR code
void generate_qr_code(char *data, int data_length) {
    int qr_matrix[5][5];
    int i, j;
    
    // Initialize QR matrix
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            qr_matrix[i][j] = 0;
        }
    }
    
    // Calculate QR matrix
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            qr_matrix[i][j] = (i * 5) + j;
        }
    }
    
    // Generate QR code
    int k = 0;
    int level = 0;
    int data_index = 0;
    while (k < 5) {
        if (level == 0) {
            level = 1;
            for (i = 0; i < 5; i++) {
                for (j = 0; j < 5; j++) {
                    printf("%d", qr_matrix[i][j]);
                    if ((j + 1) % 5 == 0 || (i + 1) == 5) {
                        printf(" ");
                    }
                }
                printf("\n");
            }
            data_index = data_index % data_length;
            if (data_index == 0) {
                printf("    ");
            }
            printf("%c", data[data_index]);
            if (data_index + 1 < data_length) {
                printf(" ");
            }
            data_index++;
        } else {
            for (i = 0; i < 5; i++) {
                for (j = 0; j < 5; j++) {
                    printf("%d", qr_matrix[i][j]);
                    if ((j + 1) % 5 == 0 || (i + 1) == 5) {
                        printf(" ");
                    }
                }
                printf("\n");
            }
            level = 0;
            k = k + 1;
        }
    }
}

int main() {
    char data[] = "Hello, World!";
    int data_length = strlen(data);
    generate_qr_code(data, data_length);
    return 0;
}