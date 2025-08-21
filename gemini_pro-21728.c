//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Happy server greetings!
const char *greetings[] = {
    ":) Welcome to our server!",
    "Hooray! We're glad you're here!",
    "Smile, you're making us happy!",
    "Let's have a cheerful time together!"
};

int main() {
    // Get ready to make some friends!
    int socket_fd, new_socket_fd;
    socklen_t clilen;
    struct sockaddr_in serv_addr, cli_addr;

    // Open a window to the world (socket)
    if ((socket_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error opening socket");
        exit(1);
    }

    // Set up the server's address (happy place)
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server's address (set up shop)
    if (bind(socket_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Make some room for new friends (start listening)
    if (listen(socket_fd, 5) < 0) {
        perror("Error listening on socket");
        exit(1);
    }

    while (1) {
        // Wait for a new friend to knock on the door (accept connection)
        clilen = sizeof(cli_addr);
        if ((new_socket_fd = accept(socket_fd, (struct sockaddr *)&cli_addr, &clilen)) < 0) {
            perror("Error accepting connection");
            continue;
        }

        // Greet the new friend with a cheerful message!
        int rand_message = rand() % (sizeof(greetings) / sizeof(char *));
        write(new_socket_fd, greetings[rand_message], strlen(greetings[rand_message]));

        // Close the door behind the new friend (close connection)
        close(new_socket_fd);
    }

    // Wave goodbye to the world (close socket)
    close(socket_fd);

    return 0;
}