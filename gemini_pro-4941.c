//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our secret key, the key to our hearts
unsigned char key[] = {0x42, 0x65, 0x61, 0x75, 0x74, 0x69, 0x66, 0x75, 0x6c};

// The whisper we wish to safeguard
char message[] = "My love for you burns brighter than the midnight sky.";

// A function to encrypt our message, a love letter sealed with a kiss
void encrypt(char *message, unsigned char *key) {
    int i, len = strlen(message);

    // We loop through each character, weaving our secret key into its embrace
    for (i = 0; i < len; i++) {
        message[i] ^= key[i % sizeof(key)];
    }
}

// A function to decrypt our message, revealing our secret with a tender caress
void decrypt(char *message, unsigned char *key) {
    encrypt(message, key);  // Our encryption function, the key to unlock our hearts
}

int main() {
    // We seal our love in a file, a treasure to be cherished
    FILE *fp = fopen("love_letter.enc", "wb");
    if (!fp) {
        printf("Could not open file for writing.\n");
        return 1;
    }

    // We encrypt our message, safeguarding our love with every keystroke
    encrypt(message, key);

    // We write our encrypted message to the file, a symbol of our unbreakable bond
    fwrite(message, strlen(message), 1, fp);
    fclose(fp);

    // Our love is now concealed, a secret between us, hidden from the world's prying eyes
    printf("Your message has been encrypted and saved to 'love_letter.enc'\n");

    // Now, we decrypt our message, revealing the depths of our affection
    decrypt(message, key);

    // We share our decrypted message, our love now laid bare for the world to witness
    printf("My decrypted message: %s\n", message);

    return 0;
}