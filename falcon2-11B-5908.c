//Falcon2-11B DATASET v1.0 Category: File Encyptor ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "test.txt"
#define KEY_LENGTH 16

// Function to encrypt a file
void encryptFile(const char* fileName, const char* key) {
    // Open the file for reading
    FILE* file = fopen(fileName, "rb");
    if (!file) {
        printf("Error opening file\n");
        return;
    }
    
    // Read the file into a buffer
    char buffer[1024];
    int bytesRead = fread(buffer, 1, 1024, file);
    
    // Close the file
    fclose(file);
    
    // Encrypt the buffer
    char encrypted[bytesRead];
    for (int i = 0; i < bytesRead; i++) {
        encrypted[i] = buffer[i] ^ key[i % KEY_LENGTH];
    }
    
    // Open the file for writing
    file = fopen(fileName, "wb");
    if (!file) {
        printf("Error opening file\n");
        return;
    }
    
    // Write the encrypted buffer to the file
    fwrite(encrypted, 1, bytesRead, file);
    
    // Close the file
    fclose(file);
}

// Function to decrypt a file
void decryptFile(const char* fileName, const char* key) {
    // Open the file for reading
    FILE* file = fopen(fileName, "rb");
    if (!file) {
        printf("Error opening file\n");
        return;
    }
    
    // Read the file into a buffer
    char buffer[1024];
    int bytesRead = fread(buffer, 1, 1024, file);
    
    // Close the file
    fclose(file);
    
    // Decrypt the buffer
    char decrypted[bytesRead];
    for (int i = 0; i < bytesRead; i++) {
        decrypted[i] = buffer[i] ^ key[i % KEY_LENGTH];
    }
    
    // Open the file for writing
    file = fopen(fileName, "wb");
    if (!file) {
        printf("Error opening file\n");
        return;
    }
    
    // Write the decrypted buffer to the file
    fwrite(decrypted, 1, bytesRead, file);
    
    // Close the file
    fclose(file);
}

int main() {
    char key[KEY_LENGTH];
    printf("Enter a key (16 characters): ");
    fgets(key, KEY_LENGTH, stdin);
    
    // Encrypt the file
    encryptFile(FILE_NAME, key);
    
    // Decrypt the file
    decryptFile(FILE_NAME, key);
    
    return 0;
}