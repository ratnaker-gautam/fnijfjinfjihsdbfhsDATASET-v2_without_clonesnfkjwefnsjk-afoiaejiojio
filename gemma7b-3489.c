//Gemma-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: Alan Turing
#include <stdio.h>

int main()
{
    // Define a 4-bit register
    int reg[4] = {0, 0, 0, 0};

    // Loop until the user enters 'q'
    char input;
    while (1)
    {
        // Get the user's input
        scanf("Enter an instruction: ", &input);

        // Decode the instruction
        switch (input)
        {
            case 'a':
                // Set the first bit of the register to 1
                reg[0] |= 1;
                break;
            case 'b':
                // Set the second bit of the register to 1
                reg[1] |= 1;
                break;
            case 'c':
                // Set the third bit of the register to 1
                reg[2] |= 1;
                break;
            case 'd':
                // Set the fourth bit of the register to 1
                reg[3] |= 1;
                break;
            case 'r':
                // Reset all bits of the register to 0
                reg[0] = reg[1] = reg[2] = reg[3] = 0;
                break;
            case 'q':
                // Quit the simulator
                printf("Thank you for using the C Classical Circuit Simulator.\n");
                return 0;
            default:
                // Invalid instruction
                printf("Invalid instruction. Please try again.\n");
                break;
        }

        // Print the value of the register
        printf("The value of the register is: ");
        for (int i = 0; i < 4; i++)
        {
            printf("%d ", reg[i]);
        }
        printf("\n");
    }

    return 0;
}