//MISTRAL-7B DATASET v1.0 Category: Encryption ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <time.h>

#define KEY_SIZE 256
#define PLAIN_TEXT_SIZE 1024
#define CIPHER_TEXT_SIZE 1024
#define ROTATION 3

typedef struct {
    char key[KEY_SIZE];
    char plain_text[PLAIN_TEXT_SIZE];
    char cipher_text[CIPHER_TEXT_SIZE];
} encryption_data;

void generate_key(char *key) {
    int i;

    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = (rand() % 26) + 'A';
    }

    key[KEY_SIZE - 1] = '\0';
}

void encrypt(encryption_data *data) {
    int i, j;
    char temp;

    for (i = 0; i < strlen(data->plain_text); i++) {
        j = (int)data->plain_text[i] - 'A' + ROTATION;

        if (isalpha(data->plain_text[i])) {
            if (isupper(data->plain_text[i])) {
                temp = data->key[(j % KEY_SIZE)];

                data->cipher_text[i] = (char)isupper(temp);

                if ((int)data->cipher_text[i] > (int)data->plain_text[i]) {
                    data->cipher_text[i] -= 26;
                }
            } else {
                temp = data->key[(j % KEY_SIZE)];
                data->cipher_text[i] = temp;
            }
        } else {
            data->cipher_text[i] = data->plain_text[i];
        }
    }

    data->cipher_text[strlen(data->plain_text)] = '\0';
}

void print_data(encryption_data *data) {
    printf("\nKey: %s", data->key);
    printf("\nPlain Text: %s", data->plain_text);
    printf("\nCipher Text: %s", data->cipher_text);
}

int main() {
    srand(time(NULL));
    encryption_data data;

    generate_key(data.key);
    printf("Enter plain text: ");
    fgets(data.plain_text, PLAIN_TEXT_SIZE, stdin);
    data.plain_text[strlen(data.plain_text) - 1] = '\0';

    encrypt(&data);
    print_data(&data);

    return 0;
}