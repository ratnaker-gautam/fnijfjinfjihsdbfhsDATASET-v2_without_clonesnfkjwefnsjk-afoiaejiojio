//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100

int main() {
    char key[MAX_KEY_LENGTH];
    char filename[100];
    char encryptedfilename[200];
    FILE *file;
    FILE *encryptedfile;
    int ch;
    int i;
    int j;
    int keyindex;
    int isalpha;

    // Get user input for filename and key
    printf("Enter filename: ");
    scanf("%s", filename);
    printf("Enter encryption key: ");
    scanf("%s", key);

    // Check if key is valid
    for (i = 0; i < strlen(key); i++) {
        isalpha = isalpha(key[i]);
        if (isalpha == 0) {
            printf("Invalid encryption key. Key must only contain alphabets.\n");
            return 0;
        }
    }

    // Open file for reading
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 0;
    }

    // Open encrypted file for writing
    strcpy(encryptedfilename, filename);
    strcat(encryptedfilename, ".enc");
    encryptedfile = fopen(encryptedfilename, "w");
    if (encryptedfile == NULL) {
        printf("Error opening encrypted file.\n");
        fclose(file);
        return 0;
    }

    // Encrypt file contents
    keyindex = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            ch = toupper(ch);
            ch = (ch - 65 + keyindex) % 26 + 65;
        } else {
            ch = ch;
        }
        fputc(ch, encryptedfile);
        keyindex = (keyindex + 1) % strlen(key);
    }

    // Close files
    fclose(file);
    fclose(encryptedfile);

    printf("File encrypted successfully.\n");

    return 0;
}