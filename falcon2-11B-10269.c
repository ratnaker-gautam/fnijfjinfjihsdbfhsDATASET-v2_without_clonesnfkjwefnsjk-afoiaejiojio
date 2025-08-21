//Falcon2-11B DATASET v1.0 Category: Cryptography Implementation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void cryptic_encrypt(char* message, char* key) {
    int message_len = strlen(message);
    int key_len = strlen(key);
    
    if (message_len < key_len) {
        fprintf(stderr, "Error: Key is longer than message\n");
        return;
    }
    
    char encrypted[message_len + 1];
    memset(encrypted, '\0', sizeof(encrypted));
    
    int j = 0;
    for (int i = 0; i < message_len; i++) {
        char c = message[i];
        int k = key[j % key_len];
        encrypted[i] = c ^ k;
        j++;
    }
    encrypted[message_len] = '\0';
    
    printf("Encrypted message: %s\n", encrypted);
}

void cryptic_decrypt(char* message, char* key) {
    int message_len = strlen(message);
    int key_len = strlen(key);
    
    if (message_len < key_len) {
        fprintf(stderr, "Error: Key is longer than message\n");
        return;
    }
    
    char decrypted[message_len + 1];
    memset(decrypted, '\0', sizeof(decrypted));
    
    int j = 0;
    for (int i = 0; i < message_len; i++) {
        char c = message[i];
        int k = key[j % key_len];
        decrypted[i] = c ^ k;
        j++;
    }
    decrypted[message_len] = '\0';
    
    printf("Decrypted message: %s\n", decrypted);
}

int main() {
    char message[] = "Hello, world!";
    char key[] = "12345";
    
    cryptic_encrypt(message, key);
    cryptic_decrypt(message, key);
    
    return 0;
}