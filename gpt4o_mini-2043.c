//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void displayBinary(char *str);
void convertToBinary(int num);
void loveLetter(char *message);

int main() {
    char loveMessage[] = "A rose by any other name would smell as sweet.";
    loveLetter(loveMessage);
    
    char choice[5];
    printf("Oh Romeo! Enter the number you'd like to convert to binary, if thou darest: ");
    fgets(choice, sizeof(choice), stdin);
    int number = atoi(choice);

    printf("Hold thy breath, as we present the binary of %d:\n", number);
    convertToBinary(number);
    
    printf("Collect the fragments of ocean dreams, and whisper them in binary:\n");
    printf("Enter a phrase, sweet Juliet, to be kissed with binary transformation: ");
    char str[100];
    fgets(str, sizeof(str), stdin);
    
    // To remove newline character potentially added by fgets
    str[strcspn(str, "\n")] = 0; 
    displayBinary(str);

    return 0;
}

void loveLetter(char *message) {
    printf("\n-------------------------\n");
    printf("To my dearest love,\n");
    printf("%s\n", message);
    printf("Wishing our hearts may entwine,\n");
    printf("-------------------------\n");
}

void convertToBinary(int num) {
    if (num == 0) {
        printf("00000000\n");
        return;
    }

    int binary[32];
    int index = 0;
    
    while (num > 0) {
        binary[index] = num % 2;
        num = num / 2;
        index++;
    }

    // Print binary representation in reverse order
    int startLeadingZeroes = 1;
    for (int i = index - 1; i >= 0; i--) {
        if (binary[i] == 1) {
            startLeadingZeroes = 0;
        }
        if (!startLeadingZeroes) {
            printf("%d", binary[i]);
        }
    }
    if (startLeadingZeroes) { // If the number was Zero
        printf("0");
    }
    printf("\n");
}

void displayBinary(char *str) {
    printf("In the realm of binary dreams, dear Juliet, we unveil:\n");
    for (int i = 0; str[i] != '\0'; i++) {
        printf("Character: '%c' -> Binary: ", str[i]);
        int charValue = (int) str[i];
        convertToBinary(charValue);
    }
}