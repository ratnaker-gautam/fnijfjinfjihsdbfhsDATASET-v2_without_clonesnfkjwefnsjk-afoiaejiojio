//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_LENGTH 8
#define MESSAGE_LENGTH 256

void generate_key(char *key) {
    const char characters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = characters[rand() % (sizeof(characters) - 1)];
    }
    key[KEY_LENGTH] = '\0';
}

void print_binary(unsigned char byte) {
    for (int i = 7; i >= 0; i--) {
        printf("%d", (byte >> i) & 1);
    }
    printf(" ");
}

void encrypt_message(const char *message, const char *key, char *encrypted) {
    for (int i = 0; i < strlen(message); i++) {
        encrypted[i] = message[i] ^ key[i % KEY_LENGTH];
    }
    encrypted[strlen(message)] = '\0';
}

void decrypt_message(const char *encrypted, const char *key, char *decrypted) {
    for (int i = 0; i < strlen(encrypted); i++) {
        decrypted[i] = encrypted[i] ^ key[i % KEY_LENGTH];
    }
    decrypted[strlen(encrypted)] = '\0';
}

void fancy_print(const char *msg) {
    printf("🤖💡 Fancy Message: ");
    for (size_t i = 0; i < strlen(msg); i++) {
        print_binary(msg[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    char key[KEY_LENGTH + 1];
    generate_key(key);

    char message[MESSAGE_LENGTH];
    printf("🎩📝 Welcome to the Super Secret Encryption Station! \n");
    printf("Please enter your message: ");
    fgets(message, MESSAGE_LENGTH, stdin);
    message[strcspn(message, "\n")] = '\0'; // Remove newline from input

    printf("🔑 Your encryption key is: %s\n", key);

    char encrypted[MESSAGE_LENGTH];
    encrypt_message(message, key, encrypted);
    printf("🔒 Your encrypted message is: ");
    fancy_print(encrypted);

    char decrypted[MESSAGE_LENGTH];
    decrypt_message(encrypted, key, decrypted);
    printf("🔓 Your decrypted message is: %s\n", decrypted);

    printf("🤷‍♂️🧙‍♂️ And voila! You've just seen the magic of encryption!\n");

    // Do some optional funny stuff
    printf("🎉 Now let's have some fun: \n");
    for (int i = 0; i < 5; i++) {
        printf("🐒 Monkey says: %s %d 🐒\n", message, i);
    }

    // Let's leave with a pun!
    printf("💡 Encryption is like a good joke; if you have to explain it, it’s probably not good!\n");

    return 0;
}