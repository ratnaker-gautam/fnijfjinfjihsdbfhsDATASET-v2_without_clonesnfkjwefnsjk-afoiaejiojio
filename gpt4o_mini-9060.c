//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void toUpperCase(char *str);
void reverseString(char *str);
void addExclamation(char *str);
void createHappyGreeting(char *name);

int main() {
    // Creating a happy little greeting
    char name[100];
    
    printf("🎉 Hello! What's your name? ");
    fgets(name, sizeof(name), stdin);
    
    // Remove the newline character from fgets
    name[strcspn(name, "\n")] = 0;

    createHappyGreeting(name);

    // Adding a little twist
    printf("Let's make it even more fun! We'll reverse your name.\n");
    reverseString(name);
    printf("🎈 Reversed name: %s\n", name);
    
    addExclamation(name);
    printf("🎊 Exciting name with exclamation: %s\n", name);
    
    return 0;
}

void toUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

void reverseString(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

void addExclamation(char *str) {
    strcat(str, "!!!");
}

void createHappyGreeting(char *name) {
    char greeting[150] = "💖 Welcome, ";
    strcat(greeting, name);
    strcat(greeting, "! We're so happy to see you here! 🌟");
    
    // Convert to uppercase for added cheer
    toUpperCase(greeting);
    
    printf("%s\n", greeting);
}