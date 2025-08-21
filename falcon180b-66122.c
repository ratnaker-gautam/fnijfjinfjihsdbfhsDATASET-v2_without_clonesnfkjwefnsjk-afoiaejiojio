//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: Sherlock Holmes
#include <stdio.h>

// function to convert decimal to binary
void dec_to_bin(int dec) {
    int bin[32];
    int i = 0;

    while (dec > 0) {
        bin[i++] = dec % 2;
        dec /= 2;
    }

    // print the binary number in reverse order
    for (int j = i - 1; j >= 0; j--) {
        printf("%d", bin[j]);
    }
}

int main() {
    int choice, num;

    do {
        // display menu options
        printf("\n");
        printf("1. Convert decimal to binary\n");
        printf("2. Convert binary to decimal\n");
        printf("3. Exit\n");
        printf("\n");

        // get user choice
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // perform conversion based on user choice
        switch (choice) {
        case 1:
            // get decimal number from user
            printf("Enter a decimal number: ");
            scanf("%d", &num);

            // call function to convert decimal to binary
            dec_to_bin(num);
            break;

        case 2:
            // get binary number from user
            char bin_str[33];
            printf("Enter a binary number: ");
            scanf("%s", bin_str);

            // convert binary string to integer
            int bin_num = 0;
            for (int i = 0; i < strlen(bin_str); i++) {
                if (bin_str[i] == '1') {
                    bin_num += pow(2, strlen(bin_str) - i - 1);
                }
            }

            // print the decimal equivalent
            printf("The decimal equivalent is: %d\n", bin_num);
            break;

        case 3:
            // exit program
            printf("Exiting program...\n");
            break;

        default:
            // invalid choice
            printf("Invalid choice. Please try again.\n");
            break;
        }

    } while (choice!= 3);

    return 0;
}