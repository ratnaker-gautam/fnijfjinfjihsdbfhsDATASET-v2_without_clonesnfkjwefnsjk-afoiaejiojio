//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: Romeo and Juliet
#include<stdio.h>
#include<string.h>
#include<ctype.h>

#define MAX 100

int main() {
    char str[MAX];
    printf("Enter the password: ");
    fgets(str, sizeof(str), stdin);
    int len = strlen(str);
    int numChar = len;
    int numDigit = 0;
    int numUpper = 0;
    int numLower = 0;
    int numSpecial = 0;
    int key = 13;
    for(int i=0; i<len; i++) {
        char c = str[i];
        if(isalpha(c)) {
            if(isupper(c))
                numUpper++;
            else
                numLower++;
        }
        else if(isdigit(c))
            numDigit++;
        else
            numSpecial++;
    }
    char encrypted[len];
    for(int i=0; i<len; i++) {
        char c = str[i];
        if(isalpha(c)) {
            if(isupper(c))
                encrypted[i] = (c + key) % 26 + 'A';
            else
                encrypted[i] = (c + key) % 26 + 'a';
        }
        else if(isdigit(c))
            encrypted[i] = (c + key) % 10 + '0';
        else
            encrypted[i] = c;
    }
    printf("Password strength check:\n");
    printf("Number of characters: %d\n", numChar);
    printf("Number of digits: %d\n", numDigit);
    printf("Number of uppercase characters: %d\n", numUpper);
    printf("Number of lowercase characters: %d\n", numLower);
    printf("Number of special characters: %d\n", numSpecial);
    printf("Encrypted password: %s\n", encrypted);
    return 0;
}