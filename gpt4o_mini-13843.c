//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BLOCK_SIZE 16
#define KEY_SIZE 16
#define MAX_INPUT_SIZE 1024

// Function prototype declarations
void generate_key(unsigned char *key);
void print_hex(const unsigned char *data, size_t length);
void xor_block(const unsigned char *input, const unsigned char *key, unsigned char *output);
void encrypt_block(const unsigned char *input, const unsigned char *key, unsigned char *output);
void decrypt_block(const unsigned char *input, const unsigned char *key, unsigned char *output);
void pad_for_aes(unsigned char *input, size_t *input_length);
void unpad_after_aes(unsigned char *input, size_t *input_length);
void encrypt_message(const unsigned char *message, const unsigned char *key, unsigned char *ciphertext);
void decrypt_message(const unsigned char *ciphertext, const unsigned char *key, unsigned char *message);
void log_activity(const char *activity);

int main() {
    unsigned char key[KEY_SIZE];
    generate_key(key);
    
    const char *message = "Hello, Cryptography!";
    unsigned char ciphertext[MAX_INPUT_SIZE];
    unsigned char decrypted_message[MAX_INPUT_SIZE];

    log_activity("Starting encryption process...");
    encrypt_message((const unsigned char *)message, key, ciphertext);
    log_activity("Encryption completed.");

    log_activity("Starting decryption process...");
    decrypt_message(ciphertext, key, decrypted_message);
    log_activity("Decryption completed.");

    printf("Original Message: %s\n", message);
    printf("Ciphertext in Hex: ");
    print_hex(ciphertext, BLOCK_SIZE);
    printf("Decrypted Message: %s\n", decrypted_message);
    
    return 0;
}

void generate_key(unsigned char *key) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void print_hex(const unsigned char *data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        printf("%02x ", data[i]);
    }
    printf("\n");
}

void xor_block(const unsigned char *input, const unsigned char *key, unsigned char *output) {
    for (size_t i = 0; i < BLOCK_SIZE; i++) {
        output[i] = input[i] ^ key[i];
    }
}

void encrypt_block(const unsigned char *input, const unsigned char *key, unsigned char *output) {
    // Simple encryption: XOR with key
    xor_block(input, key, output);
}

void decrypt_block(const unsigned char *input, const unsigned char *key, unsigned char *output) {
    // Simple decryption: XOR with key
    xor_block(input, key, output);
}

void pad_for_aes(unsigned char *input, size_t *input_length) {
    size_t padding_length = BLOCK_SIZE - (*input_length % BLOCK_SIZE);
    for (size_t i = *input_length; i < *input_length + padding_length; i++) {
        input[i] = (unsigned char)padding_length;
    }
    *input_length += padding_length;
}

void unpad_after_aes(unsigned char *input, size_t *input_length) {
    size_t padding_length = input[*input_length - 1];
    *input_length -= padding_length;
}

void encrypt_message(const unsigned char *message, const unsigned char *key, unsigned char *ciphertext) {
    size_t message_length = strlen((const char *)message);
    unsigned char padded_message[MAX_INPUT_SIZE];
    memcpy(padded_message, message, message_length);
    pad_for_aes(padded_message, &message_length);
    
    for (size_t i = 0; i < message_length; i += BLOCK_SIZE) {
        encrypt_block(&padded_message[i], key, &ciphertext[i]);
    }
}

void decrypt_message(const unsigned char *ciphertext, const unsigned char *key, unsigned char *message) {
    size_t message_length = MAX_INPUT_SIZE;
    memcpy(message, ciphertext, message_length);
    
    for (size_t i = 0; i < message_length; i += BLOCK_SIZE) {
        decrypt_block(&message[i], key, &message[i]);
    }
    
    unpad_after_aes(message, &message_length);
    message[message_length] = '\0'; // Null terminate the decrypted string
}

void log_activity(const char *activity) {
    FILE *log_file = fopen("crypt_activity.log", "a");
    if (log_file) {
        fprintf(log_file, "%s: %s\n", activity, ctime(&(time_t){time(NULL)}));
        fclose(log_file);
    } else {
        perror("Failed to log activity");
    }
}