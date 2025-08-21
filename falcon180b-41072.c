//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_LENGTH 12

typedef struct {
    char code[MAX_CODE_LENGTH];
    int length;
} Code;

void initialize_codes(Code codes[], int num_codes) {
    int i;
    for (i = 0; i < num_codes; i++) {
        codes[i].length = 0;
        codes[i].code[0] = '\0';
    }
}

void encode(char input[], int input_length, Code codes[], int num_codes) {
    int i, j;
    for (i = 0; i < input_length; i++) {
        for (j = 0; j < num_codes; j++) {
            if (codes[j].length > 0 && codes[j].code[0] == input[i]) {
                strcat(codes[j].code, &input[i + 1]);
                codes[j].length++;
                break;
            }
        }
        if (j == num_codes) {
            if (codes[num_codes - 1].length == 0) {
                strcpy(codes[num_codes - 1].code, &input[i]);
                codes[num_codes - 1].length = 1;
            } else if (codes[num_codes - 1].length == 1) {
                strcat(codes[num_codes - 1].code, &input[i]);
                codes[num_codes - 1].length += 1;
            } else {
                printf("Error: Too many symbols.\n");
                exit(1);
            }
        }
    }
}

void decode(char input[], int input_length, Code codes[], int num_codes) {
    int i, j;
    for (i = 0; i < input_length; i++) {
        for (j = 0; j < num_codes; j++) {
            if (codes[j].length > 0 && strcmp(codes[j].code, &input[i]) == 0) {
                printf("%s", codes[j].code);
                break;
            }
        }
    }
}

int main() {
    char input[100];
    Code codes[26];
    int num_codes = 0;

    initialize_codes(codes, 26);

    printf("Enter input string: ");
    scanf("%s", input);

    encode(input, strlen(input), codes, 26);

    printf("Encoded string: ");
    for (int i = 0; i < num_codes; i++) {
        printf("%s ", codes[i].code);
    }

    printf("\nDecoded string: ");
    decode(input, strlen(input), codes, num_codes);

    return 0;
}