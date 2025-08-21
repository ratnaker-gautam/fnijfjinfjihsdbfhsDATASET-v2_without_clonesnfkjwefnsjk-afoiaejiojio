//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 100
#define MAX_FILE_SIZE 1000000

void encrypt(char *file_name, char *key) {
    FILE *fp;
    fp = fopen(file_name, "rb");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    char buffer[MAX_FILE_SIZE];
    memset(buffer, 0, MAX_FILE_SIZE);

    int key_index = 0;
    int file_index = 0;

    while ((fread(&buffer[file_index], 1, 1, fp))!= 0) {
        int key_char = key[key_index % strlen(key)];
        buffer[file_index] ^= key_char;
        key_index++;
        file_index++;
    }

    fclose(fp);

    FILE *enc_fp;
    enc_fp = fopen(file_name, "wb");
    if (enc_fp == NULL) {
        printf("Error creating encrypted file.\n");
        exit(1);
    }

    fwrite(&buffer[0], 1, strlen(buffer), enc_fp);

    fclose(enc_fp);
}

void decrypt(char *file_name, char *key) {
    FILE *fp;
    fp = fopen(file_name, "rb");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    char buffer[MAX_FILE_SIZE];
    memset(buffer, 0, MAX_FILE_SIZE);

    int key_index = 0;
    int file_index = 0;

    while ((fread(&buffer[file_index], 1, 1, fp))!= 0) {
        int key_char = key[key_index % strlen(key)];
        buffer[file_index] ^= key_char;
        key_index++;
        file_index++;
    }

    fclose(fp);

    FILE *dec_fp;
    dec_fp = fopen(file_name, "wb");
    if (dec_fp == NULL) {
        printf("Error creating decrypted file.\n");
        exit(1);
    }

    fwrite(&buffer[0], 1, strlen(buffer), dec_fp);

    fclose(dec_fp);
}

int main() {
    char file_name[100];
    printf("Enter the name of the file to be encrypted: ");
    scanf("%s", file_name);

    char key[MAX_KEY_SIZE];
    printf("Enter the encryption key: ");
    scanf("%s", key);

    encrypt(file_name, key);
    printf("File %s encrypted successfully.\n", file_name);

    char dec_file_name[100];
    strcpy(dec_file_name, file_name);
    strcat(dec_file_name, ".dec");

    decrypt(dec_file_name, key);
    printf("File %s decrypted successfully.\n", dec_file_name);

    return 0;
}