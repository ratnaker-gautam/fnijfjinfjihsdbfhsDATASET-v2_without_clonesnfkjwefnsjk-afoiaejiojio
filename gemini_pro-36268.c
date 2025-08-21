//GEMINI-pro DATASET v1.0 Category: Modern Encryption ; Style: shape shifting
// Welcome to "Enigma," an encrypted realm where your secrets dance in unbreakable cyphers.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Each rotor is a gear with a permutation, creating a complex dance of letters.
char rotors[][26] = {
    "EKMFLGDQVZNTOWYHXUSPAIBRCJ",
    "AJDKSIRUXBLHWTMCQGZNPYFVOE",
    "BDFHJLCPRTXVZNYEIWGAKMUSQO"
};

// The reflector's job is to bounce letters back into the enigma machine.
char reflector[] = "YRUHQSLDPXNGOKMIEBFZCWVJAT";

// The plugboard allows for custom letter swaps, adding an extra layer of encryption.
char plugboard[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

// Enigma's core: the encryption function.
char encrypt(char c, int rotor_pos) {
    // Rotor 1 applies its permutation.
    c = rotors[0][(c - 'A' + rotor_pos) % 26];

    // Rotor 2 applies its permutation and advances Rotor 1.
    c = rotors[1][(c - 'A') % 26];
    rotor_pos++;

    // Rotor 3 applies its permutation and advances Rotor 2.
    c = rotors[2][(c - 'A') % 26];
    rotor_pos++;

    // The reflector bounces the letter back.
    c = reflector[c - 'A'];

    // The rotors reverse their permutations.
    c = rotors[2][strchr(rotors[2], c) - rotors[2]];
    rotor_pos--;

    c = rotors[1][strchr(rotors[1], c) - rotors[1]];
    rotor_pos--;

    c = rotors[0][strchr(rotors[0], c) - rotors[0]];

    // The plugboard performs its custom swaps.
    return plugboard[c - 'A'];
}

int main() {
    // The Enigma machine is ready, awaiting your message.
    printf("Enter your secret message: ");

    // String to store the encrypted message.
    char encrypted[100];
    scanf("%[^\n]%*c", encrypted);

    // Rotor positions initialized.
    int rotor_pos[3] = {0, 0, 0};

    // The message is encrypted, character by character, rotor by rotor.
    for (int i = 0; encrypted[i] != '\0'; i++) {
        encrypted[i] = encrypt(encrypted[i], rotor_pos[0]);
        rotor_pos[0]++;
        if (rotor_pos[0] == 26) {
            rotor_pos[0] = 0;
            rotor_pos[1]++;
        }
        if (rotor_pos[1] == 26) {
            rotor_pos[1] = 0;
            rotor_pos[2]++;
        }
    }

    // The encrypted message emerges, a testament to the machine's ingenuity.
    printf("Encrypted message: %s\n", encrypted);
    return 0;
}