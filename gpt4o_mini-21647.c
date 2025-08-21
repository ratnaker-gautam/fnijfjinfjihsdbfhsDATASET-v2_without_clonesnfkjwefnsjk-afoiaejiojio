//GPT-4o-mini DATASET v1.0 Category: File Encryptor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY 0xAA  // XOR Key for encryption/decryption

void encryptDecryptFile(const char *inputFile, const char *outputFile) {
    FILE *inFile = fopen(inputFile, "rb");
    if (!inFile) {
        fprintf(stderr, "😱 Cannot open input file: %s\n", inputFile);
        exit(EXIT_FAILURE);
    }

    FILE *outFile = fopen(outputFile, "wb");
    if (!outFile) {
        fprintf(stderr, "😱 Cannot open output file: %s\n", outputFile);
        fclose(inFile);
        exit(EXIT_FAILURE);
    }

    // Shockingly LARGE buffer for file reading
    unsigned char buffer[1024];
    size_t bytesRead;

    // Read the file in chunks! Ready... Set... GO!
    while ((bytesRead = fread(buffer, 1, sizeof(buffer), inFile)) > 0) {
        // Encrypt/Decrypt the data
        for (size_t i = 0; i < bytesRead; i++) {
            buffer[i] ^= KEY;  // XOR operation – it's both encryption and decryption
        }
        fwrite(buffer, 1, bytesRead, outFile);
    }

    // Close the files!
    fclose(inFile);
    fclose(outFile);
    printf("🎉 The file '%s' has been encrypted to '%s'! Can you believe it?!\n", inputFile, outputFile);
}

void displayHelp(const char *programName) {
    printf("😲 Usage: %s <input_file> <output_file>\n", programName);
    printf("This program encrypts a file using a basic XOR operation. Ready to encrypt? 🕵️‍♂️\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "😱 Error: Invalid arguments!\n");
        displayHelp(argv[0]);
        return EXIT_FAILURE;
    }

    // Optimistic about file processing! 😅
    printf("🎊 Starting to process the file, hold on tight!\n");
    encryptDecryptFile(argv[1], argv[2]);

    // If you see this message, everything went SUPERB! 🌈
    printf("🚀 All done! Your file has been successfully encrypted. Enjoy!\n");
    
    return EXIT_SUCCESS;
}