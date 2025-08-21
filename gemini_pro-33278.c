//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Watson's Enigma Machine
typedef struct {
    int rotor_position[3];
    char rotor_wiring[3][26];
} enigma_machine;

// Initializes the Enigma machine with its default settings
void enigma_init(enigma_machine *machine) {
    // Set the rotor positions to 1
    for (int i = 0; i < 3; i++) {
        machine->rotor_position[i] = 1;
    }

    // Set the rotor wiring to its default configuration
    char wiring[3][26] = {
        "EKMFLGDQVZNTOWYHXUSPAIBRCJ",
        "AJDKSIRUXBLHWTMCQGZNPYFVE",
        "BDFHJLCPRTXVZNYEIWGAKMUSQ"
    };

    for (int i = 0; i < 3; i++) {
        strcpy(machine->rotor_wiring[i], wiring[i]);
    }
}

// Encrypts a single character using the Enigma machine
char enigma_encrypt(enigma_machine *machine, char character) {
    // Rotate the rotors
    for (int i = 2; i >= 0; i--) {
        machine->rotor_position[i]++;
        if (machine->rotor_position[i] > 26) {
            machine->rotor_position[i] = 1;
            if (i > 0) {
                machine->rotor_position[i - 1]++;
            }
        }
    }

    // Pass the character through the rotors
    char encrypted_character = character;
    for (int i = 2; i >= 0; i--) {
        encrypted_character = machine->rotor_wiring[i][encrypted_character - 'A'];
    }

    // Return the encrypted character
    return encrypted_character;
}

// Decrypts a single character using the Enigma machine
char enigma_decrypt(enigma_machine *machine, char character) {
    // Pass the character back through the rotors
    char decrypted_character = character;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 26; j++) {
            if (machine->rotor_wiring[i][j] == decrypted_character) {
                decrypted_character = j + 'A';
                break;
            }
        }
    }

    // Rotate the rotors back
    for (int i = 0; i < 3; i++) {
        machine->rotor_position[i]--;
        if (machine->rotor_position[i] < 1) {
            machine->rotor_position[i] = 26;
            if (i < 2) {
                machine->rotor_position[i + 1]--;
            }
        }
    }

    // Return the decrypted character
    return decrypted_character;
}

// Encrypts a string using the Enigma machine
char *enigma_encrypt_string(enigma_machine *machine, char *string) {
    char *encrypted_string = malloc(strlen(string) + 1);
    for (int i = 0; i < strlen(string); i++) {
        encrypted_string[i] = enigma_encrypt(machine, string[i]);
    }
    encrypted_string[strlen(string)] = '\0';
    return encrypted_string;
}

// Decrypts a string using the Enigma machine
char *enigma_decrypt_string(enigma_machine *machine, char *string) {
    char *decrypted_string = malloc(strlen(string) + 1);
    for (int i = 0; i < strlen(string); i++) {
        decrypted_string[i] = enigma_decrypt(machine, string[i]);
    }
    decrypted_string[strlen(string)] = '\0';
    return decrypted_string;
}

// Prints the Enigma machine's current settings
void enigma_print_settings(enigma_machine *machine) {
    printf("Rotor positions: %d, %d, %d\n", machine->rotor_position[0], machine->rotor_position[1], machine->rotor_position[2]);
    for (int i = 0; i < 3; i++) {
        printf("Rotor %d wiring: %s\n", i + 1, machine->rotor_wiring[i]);
    }
}

int main() {
    // Create an Enigma machine
    enigma_machine machine;

    // Initialize the Enigma machine
    enigma_init(&machine);

    // Print the Enigma machine's settings
    enigma_print_settings(&machine);

    // Encrypt a message
    char *encrypted_message = enigma_encrypt_string(&machine, "Hello, world!");

    // Print the encrypted message
    printf("Encrypted message: %s\n", encrypted_message);

    // Decrypt the message
    char *decrypted_message = enigma_decrypt_string(&machine, encrypted_message);

    // Print the decrypted message
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}