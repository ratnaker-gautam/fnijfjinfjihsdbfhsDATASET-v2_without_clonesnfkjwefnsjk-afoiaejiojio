//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 64
#define MAX_DATA_LENGTH 1024

// Function prototypes
void generate_key(char *key);
void encrypt(const char *input, const char *key, char *output);
void decrypt(const char *input, const char *key, char *output);
void handle_error(const char *message);
void display_key(const char *key);
void display_usage();

int main(int argc, char *argv[]) {
    if (argc < 4) {
        display_usage();
        return EXIT_FAILURE;
    }
    
    char key[KEY_SIZE + 1];
    generate_key(key);
    display_key(key);

    const char *mode = argv[1];
    const char *input_file = argv[2];
    const char *output_file = argv[3];

    FILE *fp_in = fopen(input_file, "r");
    if (fp_in == NULL) handle_error("Unable to open input file!");

    FILE *fp_out = fopen(output_file, "w");
    if (fp_out == NULL) {
        fclose(fp_in);
        handle_error("Unable to open output file!");
    }

    char data[MAX_DATA_LENGTH];
    while (fgets(data, sizeof(data), fp_in) != NULL) {
        char output[MAX_DATA_LENGTH];
        if (strcmp(mode, "encrypt") == 0) {
            encrypt(data, key, output);
        } else if (strcmp(mode, "decrypt") == 0) {
            decrypt(data, key, output);
        } else {
            fclose(fp_in);
            fclose(fp_out);
            handle_error("Invalid mode! Use 'encrypt' or 'decrypt'.");
        }
        
        fprintf(fp_out, "%s\n", output);
    }

    fclose(fp_in);
    fclose(fp_out);
    printf("Operation completed successfully.\n");

    return EXIT_SUCCESS;
}

void generate_key(char *key) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = 'A' + (rand() % 26);  // Generates a random uppercase letter
    }
    key[KEY_SIZE] = '\0';
}

void encrypt(const char *input, const char *key, char *output) {
    // Simple XOR encryption for cyberpunk aesthetic
    for (int i = 0; input[i] != '\0'; i++) {
        output[i] = input[i] ^ key[i % KEY_SIZE];
    }
    output[strlen(input)] = '\0'; // Add null terminator
}

void decrypt(const char *input, const char *key, char *output) {
    // Decrypting is the same as encrypting in XOR
    for (int i = 0; input[i] != '\0'; i++) {
        output[i] = input[i] ^ key[i % KEY_SIZE];
    }
    output[strlen(input)] = '\0'; // Add null terminator
}

void handle_error(const char *message) {
    fprintf(stderr, "Error: %s\n", message);
    exit(EXIT_FAILURE);
}

void display_key(const char *key) {
    printf("Generated Key: %s\n", key);
}

void display_usage() {
    printf("Usage: cybercrypt <encrypt|decrypt> <input_file> <output_file>\n");
    printf("Example: cybercrypt encrypt secret.txt encrypted.txt\n");
    printf("Example: cybercrypt decrypt encrypted.txt decrypted.txt\n");
}