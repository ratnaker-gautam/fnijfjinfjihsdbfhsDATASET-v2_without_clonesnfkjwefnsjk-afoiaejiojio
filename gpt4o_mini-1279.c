//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

void print_separator() {
    printf("\n---------------------------------------\n");
}

void welcome_message() {
    printf("Welcome to the Decimal to Hexadecimal Converter!\n");
    printf("In this serene program, you can transform decimal numbers into beautiful hexadecimal representations.\n");
    print_separator();
}

void goodbye_message() {
    printf("\nThank you for using the converter! Have a peaceful day ahead.\n");
}

void convert_and_print(int decimal) {
    printf("Decimal: %d \t Hexadecimal: 0x%X\n", decimal, decimal);
}

int main() {
    int number = 0;
    char user_choice[3];

    welcome_message();

    do {
        printf("Please enter a decimal number (or type 'exit' to quit): ");
        
        // Using fgets to read input safely, and then checking if it is "exit"
        if (fgets(user_choice, sizeof(user_choice), stdin) != NULL) {
            if (user_choice[0] == 'e' && user_choice[1] == 'x' && user_choice[2] == 'i' && user_choice[3] == 't') {
                break;
            }
            else {
                // Try converting input to an integer
                number = atoi(user_choice); // Convert string input to an integer
                convert_and_print(number);
            }
        }

        print_separator();

    } while (1);

    goodbye_message();
    
    return 0;
}