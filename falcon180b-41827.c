//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: modular
/* C Binary Converter */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Function to convert binary to decimal */
int binaryToDecimal(char* binary){
    int decimal = 0;
    int power = 0;
    int length = strlen(binary);
    
    for(int i=length-1; i>=0; i--){
        if(binary[i] == '1'){
            decimal += pow(2, power);
        }
        power++;
    }
    return decimal;
}

/* Function to convert decimal to binary */
void decimalToBinary(int decimal, char* binary){
    int quotient = decimal;
    int remainder = 0;
    int i = 0;
    
    while(quotient > 0){
        remainder = quotient % 2;
        binary[i] = remainder + '0';
        quotient /= 2;
        i++;
    }
    binary[i] = '\0';
    reverse(binary);
}

/* Function to reverse a string */
void reverse(char* str){
    int length = strlen(str);
    char temp[length];
    strcpy(temp, str);
    strcpy(str, temp);
}

/* Main function */
int main(){
    char binary[100];
    int decimal;
    
    printf("Enter a binary number: ");
    scanf("%s", binary);
    decimal = binaryToDecimal(binary);
    printf("Decimal equivalent: %d\n", decimal);
    
    printf("Enter a decimal number: ");
    scanf("%d", &decimal);
    decimalToBinary(decimal, binary);
    printf("Binary equivalent: %s\n", binary);
    
    return 0;
}

/* End of C Binary Converter */