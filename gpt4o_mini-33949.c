//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024
#define NUM_WISHES 5

void grant_wish(const char *wish) {
    printf("🌈 Wish Granter: \"I got your wish! Let's make it happen!\"\n");
    // Cheerful response from the wish granter
    const char *response = "✨ Your wish has been granted! ✨";
    printf("🌟 Wish Granter says: %s\n\n", response);
}

int main() {
    int pipe_fd[2]; // 0: read, 1: write
    pid_t pid;

    // Create a pipe
    if (pipe(pipe_fd) == -1) {
        perror("Pipe creation failed");
        exit(EXIT_FAILURE);
    }

    // Fork a child process
    pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) {
        // Parent Process – Wish Maker
        close(pipe_fd[0]); // Close the reading end

        const char *wishes[NUM_WISHES] = {
            "I wish for a sunny day!",
            "I wish for endless ice cream!",
            "I wish to fly like a bird!",
            "I wish for a joyful surprise!",
            "I wish for friends to laugh with!"
        };

        printf("☀️ Wish Maker: Here are some wishes I want to send! 🎉\n");

        // Send wishes through the pipe
        for (int i = 0; i < NUM_WISHES; i++) {
            write(pipe_fd[1], wishes[i], strlen(wishes[i]) + 1);
            printf("☀️ Wish Maker sent: \"%s\"\n", wishes[i]);
            sleep(1); // Simulate time taken to craft the wish
        }

        // Close the writing end after sending all wishes
        close(pipe_fd[1]);

        // Wait for the child process to finish
        wait(NULL);
        printf("👋 Wish Maker: All done! Bye-bye! 😄\n");
        
    } else {
        // Child Process – Wish Granter
        close(pipe_fd[1]); // Close the writing end

        char wish_buffer[BUFFER_SIZE];

        printf("👼 Wish Granter is ready to receive wishes! 🌈\n");

        // Read the wishes until there's nothing left to read
        while (read(pipe_fd[0], wish_buffer, sizeof(wish_buffer)) > 0) {
            printf("👼 Wish Granter received: \"%s\"\n", wish_buffer);
            grant_wish(wish_buffer);
            sleep(1); // Simulate taking time to grant the wish
        }

        // Close the reading end after receiving all wishes
        close(pipe_fd[0]);
        printf("✨ Wish Granter: All wishes granted! Time to celebrate! 🎊\n");
    }

    return 0;
}