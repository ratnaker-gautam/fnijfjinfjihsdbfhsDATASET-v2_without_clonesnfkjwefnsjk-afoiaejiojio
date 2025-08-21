//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_BYTES 100

typedef struct {
    int num_bytes;
    char bytes[MAX_NUM_BYTES];
} ByteArray;

void generate_random_bytes(char* bytes, int num_bytes) {
    FILE* file = fopen("/dev/urandom", "r");
    if (file == NULL) {
        printf("Error: could not open /dev/urandom\n");
        exit(1);
    }
    fread(bytes, num_bytes, 1, file);
    fclose(file);
}

void print_byte_array(const ByteArray* bytes) {
    printf("{");
    for (int i = 0; i < bytes->num_bytes; i++) {
        printf("0x%02x", bytes->bytes[i]);
        if (i < bytes->num_bytes - 1) {
            printf(", ");
        }
    }
    printf("}\n");
}

void generate_public_key(ByteArray* public_key) {
    ByteArray private_key;
    generate_random_bytes(private_key.bytes, MAX_NUM_BYTES);
    public_key->num_bytes = private_key.num_bytes / 2;
    for (int i = 0; i < public_key->num_bytes; i++) {
        public_key->bytes[i] = private_key.bytes[i * 2];
    }
}

void generate_private_key(ByteArray* private_key) {
    generate_random_bytes(private_key->bytes, MAX_NUM_BYTES);
}

int main() {
    ByteArray public_key, private_key;
    generate_private_key(&private_key);
    generate_public_key(&public_key);

    printf("Private key: ");
    print_byte_array(&private_key);

    printf("Public key: ");
    print_byte_array(&public_key);

    return 0;
}