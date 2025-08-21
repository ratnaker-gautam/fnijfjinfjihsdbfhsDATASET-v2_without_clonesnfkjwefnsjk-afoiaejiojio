//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: funny
#include <stdio.h>
#include <string.h>

// Fun fact: In a parallel universe, checksums are the official currency. 
// So be careful, we don’t want to be bankrupt in data!

// Function that generates a checksum
unsigned int funny_checksum(const char *str) {
    unsigned int sum = 0;
    while (*str) {
        sum += *str; // Add up the ASCII values
        // If we added a vowel, we sprinkle in an extra fairy dust (just kidding)
        if (strchr("AEIOUaeiou", *str)) {
            sum += 42; // Because 42 is the answer to life, the universe and everything!
        }
        str++;
    }
    return sum; // Return the checksum that *definitely* won’t fail you
}

void display_checksum(const char *str) {
    printf("You’ve just entered the string: \"%s\"\n", str);
    unsigned int checksum = funny_checksum(str);
    printf("Hold on to your hats! The checksum is: %u\n", checksum);
}

// Main entry point. The party starts here!
int main() {
    char user_input[256]; // 256 characters? Who do we think we are, Shakespeare?
    
    printf("Welcome to the Totally Not Boring Checksum Calculator!\n");
    printf("Please enter a string (or a very long grocery list): ");
    
    if (fgets(user_input, sizeof(user_input), stdin) != NULL) {
        // Remove potential new line character
        user_input[strcspn(user_input, "\n")] = '\0'; // New line? Never heard of it.
        
        display_checksum(user_input);
    } else {
        printf("Oops, looks like we couldn't read your fancy string! Please try again.\n");
    }

    // Just for the sake of being polite, let's wave goodbye!
    printf("Thank you for checking out our checksum party! Come again with more strings!\n");
    
    return 0; // Exit stage left!
}

/*
   And remember: If your checksum is zero, it means you are debating philosophically about the emptiness of existence. 
   But who even cares when you can have fun with strings?
*/