//Falcon2-11B DATASET v1.0 Category: File Encyptor ; Style: romantic
#include <stdio.h>
#include <string.h>

int main() {
    char fileName[] = "love_letter.txt";
    FILE *file = fopen(fileName, "r+");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char key[] = "my_secret_key";
    int keyLength = strlen(key);

    int fileLength = ftell(file);
    if (fileLength == -1) {
        printf("Error reading file size.\n");
        fclose(file);
        return 1;
    }

    char* encryptedFile = (char*) malloc(sizeof(char) * fileLength);
    if (encryptedFile == NULL) {
        printf("Error allocating memory.\n");
        fclose(file);
        return 1;
    }

    int encryptedIndex = 0;
    char encryptedChar;
    char plainChar;
    for (int i = 0; i < fileLength; i++) {
        plainChar = fgetc(file);
        encryptedChar = (char) ((plainChar + key[i % keyLength]) % 26 + 'A');
        encryptedFile[encryptedIndex++] = encryptedChar;
    }

    fseek(file, 0, SEEK_SET);
    int written = fwrite(encryptedFile, sizeof(char), encryptedIndex, file);
    if (written!= encryptedIndex) {
        printf("Error writing file.\n");
        fclose(file);
        free(encryptedFile);
        return 1;
    }

    fclose(file);
    printf("File encrypted successfully!\n");
    free(encryptedFile);
    return 0;
}