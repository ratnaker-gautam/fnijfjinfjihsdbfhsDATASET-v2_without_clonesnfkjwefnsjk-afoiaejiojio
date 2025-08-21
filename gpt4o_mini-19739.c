//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: light-weight
#include <stdio.h>

void printBits(int n) {
    for (int i = sizeof(n) * 8 - 1; i >= 0; i--) {
        printf("%d", (n >> i) & 1);
        if (i % 4 == 0) printf(" "); // Space for easy reading
    }
    printf("\n");
}

int setBit(int n, int pos) {
    return n | (1 << pos);
}

int clearBit(int n, int pos) {
    return n & ~(1 << pos);
}

int toggleBit(int n, int pos) {
    return n ^ (1 << pos);
}

int checkBit(int n, int pos) {
    return (n & (1 << pos)) != 0;
}

void displayMenu(int status) {
    printf("Current Status (Bit Representation): ");
    printBits(status);
    printf("\nChoose an action:\n");
    printf("1. Set Bit\n");
    printf("2. Clear Bit\n");
    printf("3. Toggle Bit\n");
    printf("4. Check Bit\n");
    printf("5. Exit\n");
}

int main() {
    int status = 0; // Initial status of the player
    int choice, pos;

    printf("Welcome to the Bitwise Adventure Game!\n");
    printf("You will manipulate your status with bitwise operations.\n");

    while (1) {
        displayMenu(status);
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 5) {
            printf("Exiting the game. Final status: ");
            printBits(status);
            printf("Thanks for playing!\n");
            break;
        }

        if (choice < 1 || choice > 5) {
            printf("Invalid choice! Please choose again.\n");
            continue;
        }

        printf("Enter the position of the bit (0-31): ");
        scanf("%d", &pos);

        if (pos < 0 || pos > 31) {
            printf("Invalid position! Please enter a position between 0 and 31.\n");
            continue;
        }

        switch (choice) {
            case 1:
                status = setBit(status, pos);
                printf("Bit %d set!\n", pos);
                break;
            case 2:
                status = clearBit(status, pos);
                printf("Bit %d cleared!\n", pos);
                break;
            case 3:
                status = toggleBit(status, pos);
                printf("Bit %d toggled!\n", pos);
                break;
            case 4:
                if (checkBit(status, pos)) {
                    printf("Bit %d is set!\n", pos);
                } else {
                    printf("Bit %d is not set!\n", pos);
                }
                break;
            default:
                printf("Something went wrong!\n");
        }
    }

    return 0;
}