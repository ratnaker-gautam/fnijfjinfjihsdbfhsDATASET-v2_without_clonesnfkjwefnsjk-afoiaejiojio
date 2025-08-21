//Falcon-180B DATASET v1.0 Category: Data mining ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int i, j, n, m, sum = 0;
    int matrix[10][10];
    int freq[256] = { 0 };
    char ch;

    //initialize matrix with random values
    srand(time(NULL));
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            matrix[i][j] = rand() % 26 + 'a';
        }
    }

    //print matrix
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            printf("%c ", matrix[i][j]);
        }
        printf("\n");
    }

    //calculate frequency of each character
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            freq[matrix[i][j]]++;
        }
    }

    //print frequency of each character
    for (i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            printf("%c : %d\n", i, freq[i]);
        }
    }

    //sort characters based on frequency
    for (i = 0; i < 256; i++) {
        for (j = i + 1; j < 256; j++) {
            if (freq[j] > freq[i]) {
                int temp = freq[i];
                freq[i] = freq[j];
                freq[j] = temp;
            }
        }
    }

    //print sorted frequency of each character
    for (i = 0; i < 256; i++) {
        printf("%c : %d\n", i, freq[i]);
    }

    //ask user to enter a character
    printf("Enter a character: ");
    scanf("%c", &ch);

    //find frequency of entered character
    int freq_ch = freq[ch];

    //print frequency of entered character
    printf("Frequency of %c : %d\n", ch, freq_ch);

    return 0;
}