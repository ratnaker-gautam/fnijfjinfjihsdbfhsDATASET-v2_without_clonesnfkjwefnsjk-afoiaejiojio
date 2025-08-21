//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: retro
#include <stdio.h>
#include <string.h>

// Function to compute checksum
unsigned long compute_checksum(const char *input) {
    unsigned long checksum = 0;
    int i;
    
    for (i = 0; input[i] != '\0'; i++) {
        checksum += input[i];
    }

    return checksum;
}

void display_banner() {
    printf("+---------------------------------------------------+\n");
    printf("|          Welcome to the Retro Checksum Tool      |\n");
    printf("+---------------------------------------------------+\n");
}

void display_instructions() {
    printf("Instructions: Enter a string and press Enter.\n");
    printf("The program will calculate the checksum of the string.\n");
    printf("Type 'exit' to quit the program.\n");
}

int main() {
    char input[256];
    
    display_banner();
    display_instructions();

    while (1) {
        printf("\nEnter your string: ");
        fgets(input, sizeof(input), stdin);

        // Remove trailing newline character if it exists
        input[strcspn(input, "\n")] = 0;

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        // Calculate checksum
        unsigned long checksum = compute_checksum(input);
        printf("Checksum: %lu\n", checksum);
    }

    return 0;
}