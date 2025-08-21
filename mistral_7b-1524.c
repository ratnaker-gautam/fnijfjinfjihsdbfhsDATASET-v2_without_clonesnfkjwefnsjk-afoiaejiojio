//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define PIPE_NAME "mystic_pipe"

struct message {
    char sender[20];
    char receiver[20];
    char message_text[100];
};

int main(int argc, char *argv[]) {
    int fd[2];
    struct message my_message;
    char read_buffer[100];
    char temp_str[20];

    if (pipe(fd) == -1) {
        perror("Error creating pipe");
        exit(1);
    }

    if (fork() > 0) { // Parent process
        close(fd[0]); // Close read end
        strcpy(my_message.sender, "Sir Galahad");
        strcpy(my_message.receiver, "Lady Guinevere");
        strcpy(my_message.message_text, "Thou art the fairest lady in the realm.");
        write(fd[1], &my_message, sizeof(struct message)); // Send message
        close(fd[1]); // Close write end

        wait(NULL); // Wait for child process to finish
        read(fd[0], read_buffer, sizeof(read_buffer)); // Read response
        printf("Response from Lady Guinevere: %s\n", read_buffer);
        close(fd[0]);
    } else { // Child process
        close(fd[1]); // Close write end
        read(fd[0], &my_message, sizeof(struct message)); // Receive message
        printf("Message from Sir Galahad: %s\n", my_message.message_text);
        sprintf(temp_str, "%d", getpid());
        strcpy(my_message.sender, temp_str);
        strcpy(my_message.receiver, "Sir Lancelot");
        strcpy(my_message.message_text, "I have received thy message, Sir Galahad.");
        write(fd[1], &my_message, sizeof(struct message)); // Send response
        close(fd[0]);
        exit(0);
    }

    return 0;
}