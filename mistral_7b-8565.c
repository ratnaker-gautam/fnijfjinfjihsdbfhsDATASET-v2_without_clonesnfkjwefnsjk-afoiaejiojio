//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

// Function to convert decimal to hexadecimal
char* decToHex(int dec) {
    int i;
    char *hex = malloc(2 * sizeof(char));
    for (i = 0; dec > 0; i++) {
        hex[i] = 48 + dec % 16;
        dec /= 16;
    }
    if (dec > 0) {
        hex[i++] = 48 + dec;
    }
    hex[i] = '\0';
    reverseString(hex);
    return hex;
}

// Function to reverse a string
void reverseString(char *str) {
    int i = 0, j = strlen(str) - 1;
    char temp;
    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

// Function to print hexadecimal value in a surrealistic way
void printHexSurreal(char *hex) {
    printf("In the land of non-colors, the number %s\n", hex);
    printf("transforms into the following creatures:\n");
    int i;
    for (i = 0; hex[i] != '\0'; i++) {
        switch (hex[i]) {
            case '0': printf("A slumbering dragon,\n"); break;
            case '1': printf("A dancing fairy,\n"); break;
            case '2': printf("A melancholic elephant,\n"); break;
            case '3': printf("A jubilant hippopotamus,\n"); break;
            case '4': printf("A thoughtful tiger,\n"); break;
            case '5': printf("A curious giraffe,\n"); break;
            case '6': printf("A mischievous monkey,\n"); break;
            case '7': printf("A wise old owl,\n"); break;
            case '8': printf("A majestic peacock,\n"); break;
            case '9': printf("A playful panda,\n"); break;
            case 'A': printf("A dreaming angel,\n"); break;
            case 'B': printf("A mystical unicorn,\n"); break;
            case 'C': printf("A fiery phoenix,\n"); break;
            case 'D': printf("A mysterious dragonfly,\n"); break;
            case 'E': printf("A mischievous elf,\n"); break;
            case 'F': printf("A mesmerizing mermaid.\n"); break;
        }
    }
    printf("And together, they form the magical number:\n");
    printf("%s\n", hex);
}

// Main function to convert decimal to hexadecimal and print it surrealistically
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <decimal number>\n", argv[0]);
        return 1;
    }

    int decimal = atoi(argv[1]);
    char *hex = decToHex(decimal);
    printHexSurreal(hex);
    free(hex);
    return 0;
}