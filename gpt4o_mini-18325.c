//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256

typedef struct {
    char character;
    int frequency;
} Element;

void swap(Element *a, Element *b) {
    Element temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Element arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j].frequency < arr[j+1].frequency) {
                swap(&arr[j], &arr[j+1]);
            }
        }
    }
}

void calculateFrequency(const char *input, Element frequencyTable[]) {
    int length = strlen(input);
    int index = 0;
    int found;

    for (int i = 0; i < length; i++) {
        found = 0;
        for (int j = 0; j < index; j++) {
            if (frequencyTable[j].character == input[i]) {
                frequencyTable[j].frequency++;
                found = 1;
                break;
            }
        }
        if (!found) {
            frequencyTable[index].character = input[i];
            frequencyTable[index].frequency = 1;
            index++;
        }
    }
    bubbleSort(frequencyTable, index);
}

void compress(const char *input, const char *output) {
    Element frequencyTable[MAX_LENGTH] = {0};
    calculateFrequency(input, frequencyTable);

    FILE *outFile = fopen(output, "wb");
    if (!outFile) {
        perror("Unable to open output file");
        exit(EXIT_FAILURE);
    }

    fwrite(frequencyTable, sizeof(Element), MAX_LENGTH, outFile);
    fclose(outFile);
}

int main() {
    const char *inputString = "This is a sample input string for the compression algorithm demonstration!";
    const char *outputFile = "compressed.bin";

    printf("Original text: %s\n", inputString);
    printf("Compressing to %s...\n", outputFile);

    compress(inputString, outputFile);

    printf("Compression completed successfully. Data stored in %s.\n", outputFile);
    return 0;
}