//GPT-4o-mini DATASET v1.0 Category: System process viewer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256
#define COMMAND_SIZE 512

void print_welcome_message() {
    printf("🎉🎈 Welcome to the Happy Process Viewer! 🎈🎉\n");
    printf("Here we bring you joy and insights about running processes!\n");
    printf("Let's party with some process magic! 🎊\n\n");
}

void print_processes() {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    char command[COMMAND_SIZE];

    // Using 'ps' command to list processes
    snprintf(command, sizeof(command), "ps aux --sort=-%mem | head -n 10");
    
    // Execute the command
    fp = popen(command, "r");
    
    if (fp == NULL) {
        printf("Oops! Could not open the pipe! 🎭\n");
        exit(1);
    }
    
    printf("✨ Here are the top 10 processes using the most memory! ✨\n");
    printf("-------------------------------------------------------------------------------\n");
    printf("| USER          | PID       | %CPU  | %MEM  | Command                            |\n");
    printf("-------------------------------------------------------------------------------\n");
    
    // Read the output from the command
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Print each line of the output
        printf("%s", buffer);
    }
    
    printf("-------------------------------------------------------------------------------\n");
    printf("That was fun! 🎉 Now you know what's happening! 🎉\n\n");
    
    // Close the pipe
    pclose(fp);
}

void print_goodbye_message() {
    printf("Thank you for using the Happy Process Viewer! 🥳\n");
    printf("Remember to keep your system clean and happy! 🌼\n");
    printf("Until next time! ✨\n\n");
}

int main() {
    print_welcome_message();
    print_processes();
    print_goodbye_message();
    return 0;
}