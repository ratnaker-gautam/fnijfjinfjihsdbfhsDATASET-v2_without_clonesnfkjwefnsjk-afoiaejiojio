//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

#define PORT 25
#define MAX_BUFFER_SIZE 1024

struct email {
    char *from;
    char *to;
    char *subject;
    char *message;
};

int main() {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    int client_len = sizeof(client_addr);
    char buffer[MAX_BUFFER_SIZE];
    struct email email;

    // Create the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, client_len) < 0) {
        perror("Connect failed");
        exit(1);
    }

    printf("Connected to the server\n");

    while (1) {
        // Wait for a client connection
        listen(sock, 3);
        client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);

        // Read the email from the client
        read(client_sock, buffer, MAX_BUFFER_SIZE);
        email.from = strtok(buffer, "@");
        email.to = strtok(NULL, "@");
        email.subject = strtok(NULL, " ");
        email.message = strtok(NULL, "\n");

        // Send the email to the server
        write(sock, buffer, strlen(buffer));

        // Print the received email
        printf("Received email from %s to %s with subject %s and message %s\n",
               email.from, email.to, email.subject, email.message);

        // Close the client socket
        close(client_sock);
    }

    // Close the server socket
    close(sock);

    return 0;
}