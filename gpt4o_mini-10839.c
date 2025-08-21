//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 32

void displayLogo() {
    printf("   ____        __              _   _            _            \n");
    printf("  |  _ \\  ___ / _| ___  _ __ | |_| |__  _ __ | | __ _ _ __ \n");
    printf("  | | | |/ _ \\ |_ / _ \\| '_ \\| __| '_ \\| '_ \\| |/ _` | '_ \\\n");
    printf("  | |_| |  __/  _| (_) | | | | |_| | | | | | | | (_| | | | |\n");
    printf("  |____/ \\___|_|  \\___/|_| |_|\\__|_| |_|_| |_|_|\\__,_|_| |_|\n");
    printf("\n");
}

void showInstructions() {
    printf("Welcome, digital wanderer! Use this binary converter to \n");
    printf("translate your decimal dreams into binary whispers.\n");
    printf("Enter a positive integer (0-2147483647) to begin your journey.\n");
    printf("Type 'exit' to disconnect from the matrix.\n");
}

void convertToBinary(int num) {
    char binary[MAX_LENGTH];
    int index = 0;

    if (num == 0) {
        printf("Binary representation: 0\n");
        return;
    }

    while (num > 0) {
        binary[index++] = (num % 2) + '0';
        num /= 2;
    }

    printf("Binary representation: ");
    for (int i = index - 1; i >= 0; i--) {
        printf("%c", binary[i]);
    }
    printf("\n");
}

void beginConversion() {
    char input[32];

    while (1) {
        printf("> ");
        fgets(input, 32, stdin);

        // Remove newline character from the input
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        if (strcmp(input, "exit") == 0) {
            printf("Disconnecting from the matrix...\n");
            break;
        }

        char *endptr;
        long num = strtol(input, &endptr, 10);

        if (endptr == input || *endptr != '\0' || num < 0 || num > 2147483647) {
            printf("Invalid input. Please enter a positive integer or 'exit'.\n");
        } else {
            convertToBinary((int)num);
        }
    }
}

int main() {
    displayLogo();
    showInstructions();
    beginConversion();
    return 0;
}