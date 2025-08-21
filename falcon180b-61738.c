//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000
#define TRUE 1
#define FALSE 0

//Function to convert decimal to binary
void decimalToBinary(int decimal, char* binary){
    int i = 0;
    while(decimal > 0){
        if(decimal % 2 == 0){
            binary[i] = '0';
        }else{
            binary[i] = '1';
        }
        decimal /= 2;
        i++;
    }
    binary[i] = '\0';
    reverse(binary, i);
}

//Function to reverse a string
void reverse(char* str, int length){
    char temp;
    for(int i = 0; i < length / 2; i++){
        temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

//Function to check if input is a valid integer
int isInteger(char* input){
    int i = 0;
    while(input[i]!= '\0'){
        if(!isdigit(input[i])){
            return FALSE;
        }
        i++;
    }
    return TRUE;
}

int main(){
    char input[MAX_LENGTH];
    char binary[MAX_LENGTH];
    int decimal = 0;
    int length = 0;

    //Prompt user for input
    printf("Enter a decimal number: ");
    scanf("%s", input);

    //Check if input is a valid integer
    if(!isInteger(input)){
        printf("Invalid input! Please enter a valid integer.\n");
        return 0;
    }

    //Convert decimal to binary
    decimalToBinary(atoi(input), binary);

    //Print the binary representation
    printf("Binary representation: %s\n", binary);

    return 0;
}