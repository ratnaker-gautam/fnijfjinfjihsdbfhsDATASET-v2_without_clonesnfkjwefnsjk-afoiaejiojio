//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 256

// A structure to hold our beloved characters and their frequencies
typedef struct {
    char character;
    int frequency;
} CharFreq;

// A gentle function to compare frequencies as we sort our beloved characters
int compare(const void* a, const void* b) {
    CharFreq* charA = (CharFreq*)a;
    CharFreq* charB = (CharFreq*)b;
    return charA->frequency - charB->frequency;
}

// The heart of our romantic compression algorithm
void compressString(const char* str, CharFreq* charFrequencies, int* size) {
    int count[256] = {0}; // Array to keep track of character counts
    
    // Counting the frequency of each character
    for (int i = 0; str[i] != '\0'; i++) {
        count[(unsigned char)str[i]]++;
    }

    // Storing characters and their frequencies in the structure
    for (int i = 0; i < 256; i++) {
        if (count[i] > 0) {
            charFrequencies[*size].character = (char)i;
            charFrequencies[*size].frequency = count[i];
            (*size)++;
        }
    }
}

// A soft whisper, creating the compressed file representing our love
void writeCompressedFile(const char* filename, CharFreq* charFrequencies, int size) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s for writing.\n", filename);
        return;
    }

    fwrite(charFrequencies, sizeof(CharFreq), size, file); // Write frequencies to file
    fclose(file);
}

// An enchanting function to read the compressed file back into our loving array
void readCompressedFile(const char* filename, CharFreq* charFrequencies, int* size) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s for reading.\n", filename);
        return;
    }

    *size = fread(charFrequencies, sizeof(CharFreq), 256, file); // Read frequencies from file
    fclose(file);
}

// An everlasting function to display our love's frequencies
void displayFrequencies(CharFreq* charFrequencies, int size) {
    for (int i = 0; i < size; i++) {
        printf("Character: '%c', Frequency: %d\n", charFrequencies[i].character, charFrequencies[i].frequency);
    }
}

int main() {
    char inputString[MAX_STRING_LENGTH];

    printf("Whisper your secrets of love (text to compress): ");
    fgets(inputString, sizeof(inputString), stdin); // Capture user input
    inputString[strcspn(inputString, "\n")] = '\0'; // Remove trailing newline

    CharFreq charFrequencies[256]; // Array to hold character frequencies
    int size = 0; // To track how many unique characters
    compressString(inputString, charFrequencies, &size);

    // Sorting the loving characters by frequency
    qsort(charFrequencies, size, sizeof(CharFreq), compare);

    // Displaying the beauty of frequencies
    printf("\nFrequencies of your love:\n");
    displayFrequencies(charFrequencies, size);

    // Write to a file named "compressed_love.bin"
    const char* filename = "compressed_love.bin";
    writeCompressedFile(filename, charFrequencies, size);
    printf("\nYour love's frequencies have been lovingly saved in '%s'.\n", filename);

    // Read from the file and display again as a sweet reminder
    CharFreq loadedFrequencies[256];
    int loadedSize = 0;
    readCompressedFile(filename, loadedFrequencies, &loadedSize);
    
    printf("\nThe frequencies have been brought back from the embrace of time:\n");
    displayFrequencies(loadedFrequencies, loadedSize);

    return 0;
}