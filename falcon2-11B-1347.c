//Falcon2-11B DATASET v1.0 Category: Hexadecimal Converter ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

void hexToDec(char *str, int *dec){
    int len = strlen(str);
    int base = 16;
    int i;
    for(i=len-1; i>=0; i--){
        if(str[i] >= '0' && str[i] <= '9'){
            str[i] = str[i] - '0';
        }
        else if(str[i] >= 'A' && str[i] <= 'F'){
            str[i] = str[i] - 'A' + 10;
        }
        else if(str[i] >= 'a' && str[i] <= 'f'){
            str[i] = str[i] - 'a' + 10;
        }
    }
    int k = 0;
    while(k<len){
        int val = str[k] - '0';
        if(val < 0){
            val = val + 16;
        }
        int pow = 0;
        int dec = 0;
        while(val>0){
            dec += pow*val;
            val = val / base;
            pow += 1;
        }
        str[k] = dec + '0';
        k += 1;
    }
    str[len] = '\0';
    *dec = atoi(str);
}

void decToHex(int num, char *hex){
    int base = 16;
    int len = 0;
    int i;
    while(num>0){
        hex[len] = num%16 + '0';
        num = num/base;
        len += 1;
    }
    hex[len] = '\0';
}

int main(){
    int num = 255;
    char str[100];
    int dec;
    decToHex(num, str);
    printf("Decimal: %d\n", num);
    printf("Hexadecimal: %s\n", str);
    hexToDec(str, &dec);
    printf("Decimal: %d\n", dec);
    return 0;
}