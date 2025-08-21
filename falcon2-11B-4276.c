//Falcon2-11B DATASET v1.0 Category: Checksum Calculator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate checksum
int calculateChecksum(char *str, int len) {
    int checksum = 0;
    int i;
    
    for (i = 0; i < len; i++) {
        checksum += str[i];
    }
    
    checksum = checksum % 10;
    return checksum;
}

// Function to print checksum
void printChecksum(char *str, int len, int checksum) {
    int i;
    
    printf("Original string: %s\n", str);
    printf("Length: %d\n", len);
    printf("Checksum: %d\n", checksum);
    
    // Print each character of the original string and its corresponding checksum
    for (i = 0; i < len; i++) {
        printf("%c %d\n", str[i], (str[i] + checksum) % 10);
    }
}

int main() {
    char str[100];
    int len, checksum;
    int i;
    
    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);
    
    // Get the length of the string
    len = strlen(str);
    
    // Calculate checksum
    checksum = calculateChecksum(str, len);
    
    // Print checksum
    printChecksum(str, len, checksum);
    
    return 0;
}