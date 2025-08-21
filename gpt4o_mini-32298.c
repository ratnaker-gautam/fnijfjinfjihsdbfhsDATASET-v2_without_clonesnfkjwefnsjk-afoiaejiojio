//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Funky function to make the QR code party
void generateQRCode(const char *input) {
    // Let's not be boring and imagine the QR code as a city grid
    printf("\nWelcome to the QR Code City - Where Information Takes a Trip!\n");
    printf("Validating the input... Please hold on...\n");
    
    // Check if the input is too long for our tiny houses
    if (strlen(input) > 255) {
        printf("Uh oh! This city is too crowded! Please enter a smaller message (255 characters max).\n");
        return;
    }
    
    // Pretend we are calculating some fun complexities
    int complexity = strlen(input) % 5;
    printf("Calculating QR Code complexity... Our city has a complexity level of %d!\n", complexity);
    
    // Time to lay down the streets (read: QR code matrix)
    int size = (complexity + 1) * 5; // Let's keep it interesting and random!
    char qrCode[size][size];
    
    // PID (Pretty Important Detail) - Initiating city map
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            qrCode[i][j] = (rand() % 2) ? '#' : ' '; // Randomly place buildings (walls) and parks (spaces)
        }
    }
    
    // Layout features of the city (putting in a personal touch)
    qrCode[0][0] = qrCode[size-1][size-1] = qrCode[size-1][0] = qrCode[0][size-1] = '@'; // Corners are fancy cafes!
    qrCode[size/2][size/2] = '*'; // The City Center is always the star of the show!
    
    // Let's pretend to convert input to bits (not really, but let's have some fun)
    printf("Turning your message into a magical QR Code...\n");
    for(int i = 0; i < strlen(input); i++) {
        qrCode[i % size][(i / size) % size] = input[i]; // Place characters like they’re going to a party!
    }
    
    // Let’s print our QR Code City!
    printf("\nHere's your unique QR Code for the party:\n");
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%c", qrCode[i][j]); // Display the layout of our QR Code
        }
        printf("\n"); // New line for the next street
    }
    printf("\nHope you have fun scanning! Don’t forget to invite friends!\n");
}

int main() {
    printf("Welcome to the QR Code Generator 3000!\n");
    char input[300]; // Maximum input size - just in case we need a longer message
    printf("Please enter a message you want to turn into a QR Code: ");
    
    fgets(input, sizeof(input), stdin);
    
    // Removing newline character that fgets may add
    size_t length = strlen(input);
    if (length > 0 && input[length - 1] == '\n') {
        input[length - 1] = '\0';
    }
   
    printf("You entered: '%s' - Lovely choice, now let’s build that QR Code!\n\n", input);
    
    generateQRCode(input); // Generate our funky QR Code
    
    printf("\nThank you for using the QR Code Generator 3000. Remember, there's no coding like funny coding!\n");
    
    return 0;
}