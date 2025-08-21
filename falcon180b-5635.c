//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: future-proof
#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>
#include<stdbool.h>

#define ROWS 50
#define COLS 100

char input[ROWS][COLS];
char output[ROWS][COLS];

void init() {
    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            input[i][j] = '\0';
            output[i][j] = '\0';
        }
    }
}

void print_input() {
    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            printf("%c", input[i][j]);
        }
        printf("\n");
    }
}

void print_output() {
    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            printf("%c", output[i][j]);
        }
        printf("\n");
    }
}

void convert() {
    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            if(input[i][j] == '\0') {
                output[i][j] = '\0';
            } else {
                if(isalpha(input[i][j])) {
                    if(isupper(input[i][j])) {
                        output[i][j] = input[i][j] + 32;
                    } else {
                        output[i][j] = input[i][j] - 32;
                    }
                } else {
                    output[i][j] = input[i][j];
                }
            }
        }
    }
}

int main() {
    init();
    printf("Enter the ASCII art:\n");
    for(int i=0; i<ROWS; i++) {
        fgets(input[i], COLS, stdin);
    }
    convert();
    printf("The ASCII art is:\n");
    print_output();
    return 0;
}