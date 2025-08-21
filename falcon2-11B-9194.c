//Falcon2-11B DATASET v1.0 Category: File Encyptor ; Style: automated
#include <stdio.h>
#include <string.h>

#define FILE_SIZE 1024 // Maximum file size in bytes
#define KEY_SIZE 16 // Maximum key size in bytes

void encryptFile(const char* filePath, const char* key) {
    FILE* file = fopen(filePath, "rb");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    char buffer[FILE_SIZE];
    int size = fread(buffer, 1, FILE_SIZE, file);
    if (size == 0) {
        printf("Error reading file.\n");
        fclose(file);
        return;
    }

    for (int i = 0; i < size; i++) {
        int temp = buffer[i] ^ key[i % KEY_SIZE];
        buffer[i] = temp;
    }

    fwrite(buffer, 1, size, file);
    fclose(file);
}

void decryptFile(const char* filePath, const char* key) {
    FILE* file = fopen(filePath, "rb");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    char buffer[FILE_SIZE];
    int size = fread(buffer, 1, FILE_SIZE, file);
    if (size == 0) {
        printf("Error reading file.\n");
        fclose(file);
        return;
    }

    for (int i = 0; i < size; i++) {
        int temp = buffer[i] ^ key[i % KEY_SIZE];
        buffer[i] = temp;
    }

    fwrite(buffer, 1, size, file);
    fclose(file);
}

int main() {
    char filePath[100];
    printf("Enter the path of the file to be encrypted: ");
    fgets(filePath, sizeof(filePath), stdin);

    char key[KEY_SIZE];
    printf("Enter the encryption key: ");
    fgets(key, sizeof(key), stdin);

    encryptFile(filePath, key);
    printf("File encrypted successfully.\n");

    char decryptedPath[100];
    printf("Enter the path of the file to be decrypted: ");
    fgets(decryptedPath, sizeof(decryptedPath), stdin);

    decryptFile(decryptedPath, key);
    printf("File decrypted successfully.\n");

    return 0;
}