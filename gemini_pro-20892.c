//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: Alan Turing
/* Imitation Alan Turing File Encryptor */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 10
#define BLOCK_SIZE 16

/* Turing-Inspired Rotor Machine */
unsigned char rotor_table[KEY_SIZE][KEY_SIZE];
int rotor_position[KEY_SIZE];

/* File Encryption Function */
void encrypt_file(char *input_file, char *output_file) {
    FILE *fin, *fout;
    unsigned char buffer[BLOCK_SIZE];
    int num_bytes_read;

    fin = fopen(input_file, "rb");
    if (fin == NULL) {
        perror("Cannot open input file");
        exit(EXIT_FAILURE);
    }
    fout = fopen(output_file, "wb");
    if (fout == NULL) {
        perror("Cannot open output file");
        exit(EXIT_FAILURE);
    }

    while ((num_bytes_read = fread(buffer, 1, BLOCK_SIZE, fin)) > 0) {
        for (int i = 0; i < num_bytes_read; i++) {
            for (int j = 0; j < KEY_SIZE; j++) {
                buffer[i] ^= rotor_table[rotor_position[j]][j];
            }
        }
        fwrite(buffer, 1, num_bytes_read, fout);
        for (int j = 0; j < KEY_SIZE; j++) {
            rotor_position[j] = (rotor_position[j] + 1) % KEY_SIZE;
        }
    }
    fclose(fin);
    fclose(fout);
}

/* Turing-Inspired Key Generation Function */
void generate_key() {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        for (int j = 0; j < KEY_SIZE; j++) {
            rotor_table[i][j] = rand() % 256;
        }
        rotor_position[i] = rand() % KEY_SIZE;
    }
}

int main(int argc, char **argv) {
    if (argc != 4) {
        printf("Usage: %s <input file> <output file> <key file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    generate_key();
    encrypt_file(argv[1], argv[2]);
    FILE *key_file = fopen(argv[3], "wb");
    if (key_file == NULL) {
        perror("Cannot open key file");
        exit(EXIT_FAILURE);
    }
    fwrite(rotor_table, 1, sizeof(rotor_table), key_file);
    fwrite(rotor_position, 1, sizeof(rotor_position), key_file);
    fclose(key_file);

    return EXIT_SUCCESS;
}