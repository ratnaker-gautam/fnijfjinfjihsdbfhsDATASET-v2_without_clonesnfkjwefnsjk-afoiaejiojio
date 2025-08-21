//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_EMAIL_LENGTH 1024
#define MAX_SUBJECT_LENGTH 256
#define MAX_FROM_LENGTH 256
#define MAX_TO_LENGTH 256

struct email {
    char *subject;
    char *from;
    char *to;
    char *message;
};

int main() {
    int sock, client_sock;
    struct email email;
    char buffer[1024];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Bind the socket to a specific address and port
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(1024),
        .sin_addr.s_addr = INADDR_ANY
    };
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(1);
    }

    printf("Waiting for incoming connections...\n");

    // Accept an incoming connection
    client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("Accept failed");
        exit(1);
    }

    printf("Connection accepted from %s\n", inet_ntoa(server_addr.sin_addr));

    // Read email data from the client
    while (1) {
        int bytes_read = read(client_sock, buffer, 1024);
        if (bytes_read < 0) {
            perror("Read failed");
            exit(1);
        }
        printf("Received message: %s\n", buffer);

        // Parse the email data
        char *ptr = buffer;
        email.subject = ptr;
        ptr += strcspn(ptr, "\n") + 1;
        email.from = ptr;
        ptr += strcspn(ptr, "\n") + 1;
        email.to = ptr;
        ptr += strcspn(ptr, "\n") + 1;
        email.message = ptr;

        // Send a response email
        char *message = "Surprise! You've received an email!";
        send(client_sock, message, strlen(message), 0);
    }

    // Close the socket
    close(client_sock);
    return 0;
}