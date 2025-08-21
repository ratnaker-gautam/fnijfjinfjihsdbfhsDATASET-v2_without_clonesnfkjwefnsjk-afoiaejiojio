//GEMINI-pro DATASET v1.0 Category: System administration ; Style: immersive
// The System Administration Grand Adventure
// A journey into the enigmatic realm of UNIX sorcery

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>

// Define the path to the enchanted forest (aka the root directory)
#define FOREST_PATH "/"

// Declare the main hero of our adventure
char *hero_name = "SysAdmin";

// Define the magical incantations (aka system calls) that our hero will use
#define LIST_DIRECTORY "ls -l"
#define CHANGE_DIRECTORY "cd"
#define CREATE_FILE "touch"
#define WRITE_FILE "echo"
#define READ_FILE "cat"
#define DELETE_FILE "rm"
#define SUPER_POWER "sudo"

// Embark on the journey
int main() {
    // Greet the brave hero and introduce them to their task
    printf("Greetings, adventurous SysAdmin! Welcome to the enigmatic realm of UNIX.\n");
    printf("Your quest is to traverse this forest, wielding the power of system calls to conquer challenges and unravel its secrets.\n\n");

    // Begin the adventure in the heart of the forest
    char current_path[1024];
    getcwd(current_path, sizeof(current_path));
    printf("You stand at the path: %s\n", current_path);

    // Prompt the hero for their next action
    char command[1024];
    while (1) {
        printf("> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        // Parse the hero's command and embark on their request
        if (strcmp(command, "ls") == 0) {
            // Cast the "ls" incantation to list the contents of the current directory
            system(LIST_DIRECTORY);
        } else if (strstr(command, CHANGE_DIRECTORY) != NULL) {
            // Extract the destination from the "cd" incantation
            char *destination = command + strlen(CHANGE_DIRECTORY) + 1;

            // Invoke the "cd" incantation to change the current directory
            if (chdir(destination) == 0) {
                getcwd(current_path, sizeof(current_path));
                printf("You have ventured to: %s\n", current_path);
            } else {
                printf("Your path is blocked! Destination not found.\n");
            }
        } else if (strstr(command, CREATE_FILE) != NULL) {
            // Extract the file name from the "touch" incantation
            char *file_name = command + strlen(CREATE_FILE) + 1;

            // Cast the "touch" incantation to create a new file
            if (system(CREATE_FILE) == 0) {
                printf("You have conjured a new file: %s\n", file_name);
            } else {
                printf("Your incantation failed! File not created.\n");
            }
        } else if (strstr(command, WRITE_FILE) != NULL) {
            // Extract the file name and message from the "echo" incantation
            char *file_name = command + strlen(WRITE_FILE) + 1;
            char *message = strchr(command, ' ') + 1;

            // Cast the "echo" incantation to write to a file
            char write_command[1024];
            sprintf(write_command, "%s %s >> %s", WRITE_FILE, message, file_name);
            if (system(write_command) == 0) {
                printf("You have inscribed your message into the file: %s\n", file_name);
            } else {
                printf("Your message remains unspoken! File not found or inaccessible.\n");
            }
        } else if (strstr(command, READ_FILE) != NULL) {
            // Extract the file name from the "cat" incantation
            char *file_name = command + strlen(READ_FILE) + 1;

            // Cast the "cat" incantation to read the contents of a file
            char read_command[1024];
            sprintf(read_command, "%s %s", READ_FILE, file_name);
            if (system(read_command) == 0) {
                printf("You have deciphered the contents of the file: %s\n", file_name);
            } else {
                printf("Your incantation failed! File not found or inaccessible.\n");
            }
        } else if (strstr(command, DELETE_FILE) != NULL) {
            // Extract the file name from the "rm" incantation
            char *file_name = command + strlen(DELETE_FILE) + 1;

            // Cast the "rm" incantation to delete a file
            if (system(DELETE_FILE) == 0) {
                printf("You have vanquished the file: %s\n", file_name);
            } else {
                printf("Your incantation failed! File not found or inaccessible.\n");
            }
        } else if (strstr(command, SUPER_POWER) != NULL) {
            // Extract the command to be executed with super powers
            char *super_command = command + strlen(SUPER_POWER) + 1;

            // Cast the "sudo" incantation to execute the command with elevated privileges
            if (system(SUPER_POWER) == 0) {
                printf("You have invoked the power of sudo! Command executed: %s\n", super_command);
            } else {
                printf("Your incantation failed! You lack the necessary privileges.\n");
            }
        } else if (strcmp(command, "exit") == 0) {
            // The hero's journey comes to an end
            printf("Farewell, brave SysAdmin! May your adventures in the realm of UNIX continue.\n");
            return 0;
        } else {
            // Inform the hero of their invalid incantation
            printf("Your incantation is unknown! Try again, young apprentice.\n");
        }
    }

    return 0;
}