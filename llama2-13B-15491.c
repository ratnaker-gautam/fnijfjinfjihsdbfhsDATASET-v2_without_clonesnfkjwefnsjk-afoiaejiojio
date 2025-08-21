//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_NAME_LEN 256
#define MAX_COMMAND_LEN 1024

struct user_info {
    char name[MAX_NAME_LEN];
    char command[MAX_COMMAND_LEN];
};

int main(void) {
    setbuf(stdout, NULL);

    // Display a gratitude message
    printf("Gratitude is the memory of the heart...\n");

    // Get the user's name and command
    struct user_info user;
    printf("What is your name? ");
    fgets(user.name, MAX_NAME_LEN, stdin);
    printf("What is your command? ");
    fgets(user.command, MAX_COMMAND_LEN, stdin);

    // Check if the command is valid
    if (strlen(user.command) > 0) {
        // Run the command
        int status;
        if (system(user.command) == -1) {
            perror("Error running command: ");
            exit(EXIT_FAILURE);
        }
        status = wait(&status);
        if (status == -1) {
            perror("Error waiting for command to finish: ");
            exit(EXIT_FAILURE);
        }
        printf("Command executed successfully\n");
    } else {
        printf("Thank you for your input, but I cannot run empty commands.\n");
    }

    // Display a gratitude message
    printf("Gratitude is the music of the heart...\n");

    return EXIT_SUCCESS;
}