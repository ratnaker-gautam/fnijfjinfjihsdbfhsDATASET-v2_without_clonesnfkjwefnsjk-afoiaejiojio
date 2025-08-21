//Falcon-180B DATASET v1.0 Category: Text to Morse code conversion ; Style: visionary
#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>

#define MAX_LEN 100
#define NUM_CODE 10
#define ALPHA_CODE 26

char morse_code[MAX_LEN][NUM_CODE+ALPHA_CODE];

void init_morse_code() {
    int i, j;

    for (i = 0; i < ALPHA_CODE; i++) {
        for (j = 0; j < NUM_CODE; j++) {
            if (i == j) {
                sprintf(morse_code[i*NUM_CODE+j], "%c", i+'A');
            } else {
                sprintf(morse_code[i*NUM_CODE+j], "-");
            }
        }
    }

    for (i = 0; i < NUM_CODE; i++) {
        sprintf(morse_code[i*NUM_CODE+ALPHA_CODE], "%d", i+1);
    }
}

int main() {
    char input[MAX_LEN];
    int len, i;

    init_morse_code();

    printf("Enter a string to convert to Morse code: ");
    fgets(input, MAX_LEN, stdin);
    len = strlen(input);

    for (i = 0; i < len; i++) {
        if (isalpha(input[i])) {
            printf("%s ", morse_code[toupper(input[i])-'A']);
        } else if (isdigit(input[i])) {
            printf("%s ", morse_code[input[i]-'0']);
        } else {
            printf(" ");
        }
    }

    return 0;
}