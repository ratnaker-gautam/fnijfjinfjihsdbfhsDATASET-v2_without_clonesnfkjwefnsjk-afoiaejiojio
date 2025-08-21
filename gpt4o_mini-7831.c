//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: romantic
#include <stdio.h>
#include <string.h>

// A loving embrace of constants
#define MAX_STRING_LENGTH 1000

// A function to calculate the romantic checksum of a string
unsigned int calculate_checksum(const char *str) {
    unsigned int checksum = 0;
    while (*str) {
        // Enveloping each character in a warm hug of addition
        checksum += (unsigned char)(*str);
        str++;
    }
    return checksum; // A promise of fidelity
}

// A function to display our romantic message with style
void display_message(const char *message) {
    printf("🌹 Here lies our sweet message:\n");
    printf("%s\n", message);
    printf("💌 Together, we shall create a checksum!\n");
}

// A function to capture the essence of romance and code
void romantic_checksum_calculator() {
    char message[MAX_STRING_LENGTH];
    
    // A gentle request for the user's cherished input
    printf("💕 Please share your heartfelt message: ");
    fgets(message, sizeof(message), stdin);
    
    // Removing newline character, if present
    message[strcspn(message, "\n")] = 0;

    // Displaying the message
    display_message(message);
    
    // Calculating the romantic checksum
    unsigned int checksum = calculate_checksum(message);
    
    // Sharing the results in the moonlight
    printf("✨ The checksum of your message is: %u\n", checksum);
    printf("🌙 May it carry the weight of your affection forever!\n");
}

int main() {
    // The beginning of our love story
    printf("💖 Welcome to the Romantic Checksum Calculator 💖\n");
    romantic_checksum_calculator();
    
    // A tender farewell
    printf("🌸 Thank you for sharing your love with us! 🌸\n");
    return 0;
}