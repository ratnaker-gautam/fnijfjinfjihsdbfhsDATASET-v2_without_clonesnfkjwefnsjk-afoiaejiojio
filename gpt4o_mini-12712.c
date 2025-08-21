//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_ACTIVITY_LENGTH 100
#define MAX_MESSAGE_LENGTH 200

void to_uppercase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = toupper(str[i]);
    }
}

void create_message(char *name, char *activity, char *message) {
    // Construct a cheerful message
    strcpy(message, "Hooray! ");
    strcat(message, name);
    strcat(message, ", I heard you love ");
    strcat(message, activity);
    strcat(message, "! That's fantastic!!! 🎉");
}

int main() {
    char name[MAX_NAME_LENGTH];
    char activity[MAX_ACTIVITY_LENGTH];
    char cheerful_message[MAX_MESSAGE_LENGTH];
    
    printf("🎈 Welcome to the Cheerful String Creator! 🎈\n");
    
    // Get the user's name
    printf("What's your name, dear friend? ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    // Remove the trailing newline character
    name[strcspn(name, "\n")] = 0;

    // Get the user's favorite activity
    printf("What’s your favorite activity, %s? ", name);
    fgets(activity, MAX_ACTIVITY_LENGTH, stdin);
    // Remove the trailing newline character
    activity[strcspn(activity, "\n")] = 0;
    
    // Convert to uppercase for extra cheer!
    to_uppercase(name);
    to_uppercase(activity);
    
    // Create the mesmerizing message!
    create_message(name, activity, cheerful_message);
    
    // Display the cheerful message
    printf("\n✨ Here's your special message: \n");
    printf("%s\n", cheerful_message);
    
    // Let's have a little fun with string lengths and manipulations
    int name_length = strlen(name);
    int activity_length = strlen(activity);
    
    printf("Your name length is: %d characters! 🌟\n", name_length);
    printf("Your favorite activity length is: %d characters! 🌈\n", activity_length);
    
    // Combine lengths into a fun fact
    int total_length = name_length + activity_length;
    printf("🎊 Fun Fact: The total number of characters in your name and favorite activity is: %d characters! 🎊\n", total_length);
    
    // Ending note with more cheer
    printf("Thank you for joining the fun! Remember, keep smiling and enjoy your activities! 😄\n");
    
    return 0;
}