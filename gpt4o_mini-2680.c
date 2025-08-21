//GPT-4o-mini DATASET v1.0 Category: File Encryptor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <time.h>

#define MAX_BUFFER 1024
#define KEY_SIZE 16

void generate_key(unsigned char *key) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void print_key(unsigned char *key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        printf("%02x", key[i]);
    }
    printf("\n");
}

void encrypt(char *input, unsigned char *key, char *output) {
    for (size_t i = 0; i < strlen(input); i++) {
        output[i] = input[i] ^ key[i % KEY_SIZE];
    }
    output[strlen(input)] = '\0'; // null-terminate the output
}

void decrypt(char *input, unsigned char *key, char *output) {
    for (size_t i = 0; i < strlen(input); i++) {
        output[i] = input[i] ^ key[i % KEY_SIZE];
    }
    output[strlen(input)] = '\0'; // null-terminate the output
}

void clear_screen() {
    printf("\033[H\033[J");
}

void display_header() {
    clear_screen();
    printf("====================================\n");
    printf("      CYBER-ENCRYPTOR 3000 \n");
    printf("====================================\n\n");
}

void display_menu() {
    printf("Options:\n");
    printf("1. Encrypt File\n");
    printf("2. Decrypt File\n");
    printf("3. Show Key\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

char *get_file_name(const char *prompt) {
    static char filename[MAX_BUFFER];
    printf("%s", prompt);
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = 0; // remove newline
    return filename;
}

void encrypt_file(const char *filename, unsigned char *key) {
    char buffer[MAX_BUFFER];
    char encrypted[MAX_BUFFER];
    FILE *input = fopen(filename, "r");
    if (!input) {
        perror("Failed to open the input file");
        return;
    }

    FILE *output = fopen("encrypted_file.enc", "w");
    if (!output) {
        fclose(input);
        perror("Failed to create the output file");
        return;
    }

    while (fgets(buffer, sizeof(buffer), input)) {
        encrypt(buffer, key, encrypted);
        fputs(encrypted, output);
    }

    fclose(input);
    fclose(output);
    printf("File encrypted successfully as 'encrypted_file.enc'\n");
}

void decrypt_file(const char *filename, unsigned char *key) {
    char buffer[MAX_BUFFER];
    char decrypted[MAX_BUFFER];
    FILE *input = fopen(filename, "r");
    if (!input) {
        perror("Failed to open the encrypted file");
        return;
    }

    FILE *output = fopen("decrypted_file.txt", "w");
    if (!output) {
        fclose(input);
        perror("Failed to create the output file");
        return;
    }

    while (fgets(buffer, sizeof(buffer), input)) {
        decrypt(buffer, key, decrypted);
        fputs(decrypted, output);
    }

    fclose(input);
    fclose(output);
    printf("File decrypted successfully as 'decrypted_file.txt'\n");
}

int main() {
    unsigned char key[KEY_SIZE];
    generate_key(key);
    display_header();

    while (1) {
        display_menu();
        int choice;
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1: {
                char *filename = get_file_name("Enter the name of the file to encrypt: ");
                encrypt_file(filename, key);
                break;
            }
            case 2: {
                char *filename = get_file_name("Enter the name of the file to decrypt: ");
                decrypt_file(filename, key);
                break;
            }
            case 3: {
                printf("Current Encryption Key: ");
                print_key(key);
                break;
            }
            case 4:
                printf("Shutting down Cyber-Encryptor 3000...\n");
                return 0;
            default:
                printf("Invalid choice, try again.\n");
        }
    }
    return 0;
}