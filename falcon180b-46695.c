//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1000

int main(int argc, char *argv[]) {
    
    char input_buffer[MAX_BUFFER_SIZE];
    char output_buffer[MAX_BUFFER_SIZE];
    
    printf("Enter a hexadecimal number: ");
    fgets(input_buffer, MAX_BUFFER_SIZE, stdin);
    
    int input_length = strlen(input_buffer);
    
    if (input_length == 0) {
        printf("Error: Empty input\n");
        return 1;
    }
    
    int i = 0;
    while (i < input_length) {
        char current_char = input_buffer[i];
        if (isxdigit(current_char)) {
            if (isdigit(current_char)) {
                output_buffer[i] = current_char;
            } else {
                output_buffer[i] = current_char - 'A' + 10;
            }
        } else {
            printf("Error: Invalid character '%c'\n", current_char);
            return 1;
        }
        i++;
    }
    
    output_buffer[i] = '\0';
    
    int output_length = strlen(output_buffer);
    
    if (output_length == 0) {
        printf("Error: Empty input\n");
        return 1;
    }
    
    printf("Decimal representation: %s\n", output_buffer);
    
    return 0;
}