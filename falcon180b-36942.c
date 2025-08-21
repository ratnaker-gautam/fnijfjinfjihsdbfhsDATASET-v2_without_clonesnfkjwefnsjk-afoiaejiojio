//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY "mysecretkey"
#define BUFFER_SIZE 1024

void encrypt(char *message, char *encrypted_message) {
    int message_length = strlen(message);
    int i, j;
    for (i = 0, j = 0; i < message_length; i++) {
        char c = tolower(message[i]);
        if (isalpha(c)) {
            encrypted_message[j++] = c ^ KEY[i % strlen(KEY)];
        } else {
            encrypted_message[j++] = c;
        }
    }
    encrypted_message[j] = '\0';
}

void decrypt(char *encrypted_message, char *message) {
    int encrypted_message_length = strlen(encrypted_message);
    int i, j;
    for (i = 0, j = 0; i < encrypted_message_length; i++) {
        char c = encrypted_message[i];
        if (isalpha(c)) {
            message[j++] = c ^ KEY[i % strlen(KEY)];
        } else {
            message[j++] = c;
        }
    }
    message[j] = '\0';
}

int main() {
    FILE *input_file, *output_file;
    char message[BUFFER_SIZE];
    char encrypted_message[BUFFER_SIZE];
    char decrypted_message[BUFFER_SIZE];
    int message_length;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        exit(1);
    }

    while (fgets(message, BUFFER_SIZE, input_file)!= NULL) {
        message_length = strlen(message);
        encrypt(message, encrypted_message);
        decrypt(encrypted_message, decrypted_message);
        fprintf(output_file, "Encrypted message: %s\n", encrypted_message);
        fprintf(output_file, "Decrypted message: %s\n\n", decrypted_message);
    }

    fclose(input_file);
    fclose(output_file);

    printf("File encryption completed successfully.\n");
    return 0;
}