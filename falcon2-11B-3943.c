//Falcon2-11B DATASET v1.0 Category: Text to Morse code conversion ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#define BUF_SIZE 1024
#define DELAY 0.1
int main() {
    char input[BUF_SIZE];
    char output[BUF_SIZE];
    char morse_code[BUF_SIZE];
    char morse_code_output[BUF_SIZE];
    int i, j, k, length, count;
    char c;
    srand(time(NULL));
    while (1) {
        printf("Enter text to convert to Morse code: ");
        fgets(input, BUF_SIZE, stdin);
        length = strlen(input);
        for (i = 0; i < length; i++) {
            c = input[i];
            if (isalpha(c)) {
                if (isupper(c)) {
                    count = toupper(c) - 'A';
                    j = ((count / 5) + 1) * 5;
                    k = count % 5;
                    morse_code[i] = (j + 'A') + ((k + '0') * 100);
                } else {
                    count = tolower(c) - 'a';
                    j = ((count / 5) + 1) * 5;
                    k = count % 5;
                    morse_code[i] = (j + 'a') + ((k + '0') * 100);
                }
            } else {
                morse_code[i] = c;
            }
        }
        strcpy(output, input);
        strcpy(morse_code_output, morse_code);
        printf("Morse code for '%s':\n", input);
        for (i = 0; i < length; i++) {
            if (morse_code[i] >= 'A' && morse_code[i] <= 'Z') {
                sprintf(output, "%c%s", morse_code[i], morse_code_output + i);
            } else if (morse_code[i] >= 'a' && morse_code[i] <= 'z') {
                sprintf(output, "%c%s", morse_code[i], morse_code_output + i);
            } else {
                sprintf(output, "%c%s", morse_code[i], morse_code_output + i);
            }
        }
        printf("%s\n", output);
        printf("Press any key to continue...\n");
        getchar();
    }
    return 0;
}