//Falcon2-11B DATASET v1.0 Category: Hexadecimal Converter ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

int main() {
    // Function to convert decimal to hexadecimal
    int dec_to_hex(int dec) {
        int hex[3];
        int i;
        int r = 0;
        
        if (dec < 0) {
            printf("Error: Invalid input\n");
            return -1;
        }
        
        while (dec > 0) {
            int rem = dec % 16;
            dec = dec / 16;
            
            if (rem < 10) {
                hex[i] = rem + 48;
            } else {
                hex[i] = rem - 10 + 55;
            }
            
            i++;
        }
        
        for (i = i - 1; i >= 0; i--) {
            r = r * 16 + hex[i];
        }
        
        return r;
    }
    
    // Function to convert hexadecimal to decimal
    int hex_to_dec(int hex) {
        int dec[3];
        int i;
        int r = 0;
        
        if (hex < 0) {
            printf("Error: Invalid input\n");
            return -1;
        }
        
        while (hex > 0) {
            int rem = hex % 16;
            hex = hex / 16;
            
            if (rem < 10) {
                dec[i] = rem + 48;
            } else {
                dec[i] = rem - 10 + 55;
            }
            
            i++;
        }
        
        for (i = i - 1; i >= 0; i--) {
            r = r * 16 + dec[i];
        }
        
        return r;
    }
    
    // Main program
    int dec = 10;
    int hex = dec_to_hex(dec);
    printf("Decimal: %d\n", dec);
    printf("Hexadecimal: %x\n", hex);
    
    int hex_val = 0xA;
    dec = hex_to_dec(hex_val);
    printf("Hexadecimal: %x\n", hex_val);
    printf("Decimal: %d\n", dec);
    
    return 0;
}