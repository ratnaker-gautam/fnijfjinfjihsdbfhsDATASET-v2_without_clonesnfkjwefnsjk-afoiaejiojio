//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 50

void convert_hex_to_decimal(char hex[]) {
    int decimal = 0, i, len = strlen(hex), power = 0;
    char digit;

    for(i = len - 1; i >= 0; i--) {
        digit = hex[i];
        if(isdigit(digit))
            decimal += (isdigit(digit) - '0') * pow(16, power++);
        else
            decimal += (10 + (tolower(digit) - 'a')) * pow(16, power++);
    }

    printf("%d\n", decimal);
}

int main() {
    char hex[MAX_LENGTH];

    printf("Hey there, friend! Welcome to my relaxed and funky Hexadecimal Converter!\n");
    printf("Type in a Hexadecimal number and let me convert it to Decimal for you!\n");
    printf("I promise I won't judge if it's a mess or if it's all neat and tidy.\n");
    printf("Go ahead, give it a shot:\n");

    fgets(hex, MAX_LENGTH, stdin);

    hex[strcspn(hex, "\n")] = '\0'; // remove newline character

    if(strlen(hex) > MAX_LENGTH - 1) {
        printf("Whoa there, that's a big hex number! It's too long for my humble converter.\n");
        return 1;
    }

    if(hex[0] == '0' && (strlen(hex) == 1 || (hex[1] && (hex[1] != 'x' && hex[1] != 'X')))) {
        printf("Zero is a special case in Hexadecimal, it represents nothing.\n");
        return 0;
    }

    if(!strchr(hex, '0') || !strchr(hex, '1') || !strchr(hex, '2') || !strchr(hex, '3') || !strchr(hex, '4') ||
       !strchr(hex, '5') || !strchr(hex, '6') || !strchr(hex, '7') || !strchr(hex, '8') || !strchr(hex, '9') ||
       (strlen(hex) > 2 && (isdigit(hex[0]) || (hex[0] == '0' && hex[1] == 'x')))) {
        printf("Uh-oh! It seems like that's not a valid Hexadecimal number.\n");
        return 1;
    }

    convert_hex_to_decimal(hex);

    printf("Alrighty then! The decimal representation of that Hexadecimal number is:\n");

    return 0;
}