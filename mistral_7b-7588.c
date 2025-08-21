//MISTRAL-7B DATASET v1.0 Category: Encryption ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOX_SIZE 25
#define KEY_SIZE 5

typedef struct {
    int box[BOX_SIZE][BOX_SIZE];
    int key[KEY_SIZE];
} ShannonBox;

void initBox(ShannonBox *box) {
    int i, j;
    for (i = 0; i < BOX_SIZE; i++) {
        for (j = 0; j < BOX_SIZE; j++) {
            box->box[i][j] = rand() % BOX_SIZE;
        }
    }
}

void initKey(ShannonBox *box, char *input) {
    int i, j, k;
    for (i = 0; i < KEY_SIZE; i++) {
        box->key[i] = input[i] - 'A';
    }
}

void encrypt(ShannonBox *box, char *input, char *output) {
    int i, j, k;
    for (i = 0; i < strlen(input); i++) {
        j = (box->key[i % KEY_SIZE] + input[i]) % BOX_SIZE;
        k = box->box[j][(box->box[j][j] + i) % BOX_SIZE];
        output[i] = k + 'A';
    }
    output[strlen(input)] = '\0';
}

int main() {
    ShannonBox box;
    char input[20], output[20];
    char key[KEY_SIZE] = "B D A C E";

    srand(time(NULL));
    initBox(&box);
    initKey(&box, key);

    printf("Input: ");
    scanf("%s", input);

    encrypt(&box, input, output);

    printf("Output: %s\n", output);

    return 0;
}