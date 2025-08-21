//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define BLACK "  "
#define WHITE "* "
#define EMPTY "  "

void generateQRCode(int data[], int size);
void printQRCode(int data[], int size);

int main() {
    srand(time(NULL));
    int data[WIDTH*HEIGHT];
    for(int i=0; i<WIDTH*HEIGHT; i++) {
        data[i] = rand()%2;
    }
    generateQRCode(data, WIDTH*HEIGHT);
    return 0;
}

void generateQRCode(int data[], int size) {
    int version = rand()%10 + 1;
    int errorCorrectionLevel = rand()%4;
    printf("QR Code Version: %d\n", version);
    printf("Error Correction Level: %d\n", errorCorrectionLevel);
    int numDataBytes = size - (version*2) - (errorCorrectionLevel*3) - 1;
    int numBlocks = numDataBytes/8;
    int numRemainingBytes = numDataBytes%8;
    int numTotalBytes = numBlocks*8 + (numRemainingBytes?8:0);
    int numRSBlocks = numTotalBytes/255 + ((numTotalBytes%255)?1:0);
    int numDataCodewords = numTotalBytes - (numRSBlocks*10);
    int numRSCodewords = numRSBlocks*10;
    int numCodewords = numDataCodewords + numRSCodewords;
    int mask = 0x80;
    for(int i=0; i<numCodewords; i++) {
        if((i%2) == 0) {
            data[i] = rand()%2;
        } else {
            data[i] = 0;
        }
    }
    printf("Number of Data Codewords: %d\n", numDataCodewords);
    printf("Number of RS Codewords: %d\n", numRSCodewords);
    printf("Number of Codewords: %d\n", numCodewords);
}

void printQRCode(int data[], int size) {
    for(int i=0; i<size; i++) {
        for(int j=0; j<size; j++) {
            if(data[i*size+j]) {
                printf(BLACK);
            } else {
                printf(WHITE);
            }
        }
        printf("\n");
    }
}