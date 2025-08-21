//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to encrypt the file
void encrypt_file(FILE *file, char *key) {
    int ch;
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            ch = (ch - 'a' + 26 - atoi(key)) % 26 + 'a';
        }
        fputc(ch, stdout);
    }
}

// Function to decrypt the file
void decrypt_file(FILE *file, char *key) {
    int ch;
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            ch = (ch - 'a' - atoi(key) + 26) % 26 + 'a';
        }
        fputc(ch, stdout);
    }
}

int main() {
    FILE *file;
    char *filename = "test.txt";
    char *mode = "r";
    char *key = "secret";
    char *mode_encrypt = "w";

    // Open the file for reading
    file = fopen(filename, mode);
    if (file == NULL) {
        printf("Error opening file for reading.\n");
        exit(1);
    }

    // Read the contents of the file
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file)!= NULL) {
        printf("Original file contents:\n%s", buffer);
        encrypt_file(file, key);
        printf("\nEncrypted file contents:\n%s", buffer);
        decrypt_file(file, key);
        printf("\nDecrypted file contents:\n%s\n", buffer);
    }

    // Close the file
    fclose(file);
    return 0;
}