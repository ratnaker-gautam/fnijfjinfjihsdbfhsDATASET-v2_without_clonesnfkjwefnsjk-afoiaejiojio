//Falcon2-11B DATASET v1.0 Category: Alien Language Translator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert C code to Alien Language
void translate(char* input) {
    // Alien Language Translation Logic
    char output[100];
    int i = 0;
    while (input[i]!= '\0') {
        if (input[i] == 'a') {
            output[i] = 'A';
        } else if (input[i] == 'b') {
            output[i] = 'B';
        } else if (input[i] == 'c') {
            output[i] = 'C';
        } else if (input[i] == 'd') {
            output[i] = 'D';
        } else if (input[i] == 'e') {
            output[i] = 'E';
        } else if (input[i] == 'f') {
            output[i] = 'F';
        } else if (input[i] == 'g') {
            output[i] = 'G';
        } else if (input[i] == 'h') {
            output[i] = 'H';
        } else if (input[i] == 'i') {
            output[i] = 'I';
        } else if (input[i] == 'j') {
            output[i] = 'J';
        } else if (input[i] == 'k') {
            output[i] = 'K';
        } else if (input[i] == 'l') {
            output[i] = 'L';
        } else if (input[i] =='m') {
            output[i] = 'M';
        } else if (input[i] == 'n') {
            output[i] = 'N';
        } else if (input[i] == 'o') {
            output[i] = 'O';
        } else if (input[i] == 'p') {
            output[i] = 'P';
        } else if (input[i] == 'q') {
            output[i] = 'Q';
        } else if (input[i] == 'r') {
            output[i] = 'R';
        } else if (input[i] =='s') {
            output[i] = 'S';
        } else if (input[i] == 't') {
            output[i] = 'T';
        } else if (input[i] == 'u') {
            output[i] = 'U';
        } else if (input[i] == 'v') {
            output[i] = 'V';
        } else if (input[i] == 'w') {
            output[i] = 'W';
        } else if (input[i] == 'x') {
            output[i] = 'X';
        } else if (input[i] == 'y') {
            output[i] = 'Y';
        } else if (input[i] == 'z') {
            output[i] = 'Z';
        } else if (input[i] == '0') {
            output[i] = 'O';
        } else if (input[i] == '1') {
            output[i] = 'I';
        } else if (input[i] == '2') {
            output[i] = 'E';
        } else if (input[i] == '3') {
            output[i] = 'E';
        } else if (input[i] == '4') {
            output[i] = 'O';
        } else if (input[i] == '5') {
            output[i] = 'I';
        } else if (input[i] == '6') {
            output[i] = 'E';
        } else if (input[i] == '7') {
            output[i] = 'E';
        } else if (input[i] == '8') {
            output[i] = 'O';
        } else if (input[i] == '9') {
            output[i] = 'I';
        }
        i++;
    }
    printf("%s", output);
}

int main() {
    char input[100];
    printf("Enter C code: ");
    fgets(input, sizeof(input), stdin);
    translate(input);
    return 0;
}