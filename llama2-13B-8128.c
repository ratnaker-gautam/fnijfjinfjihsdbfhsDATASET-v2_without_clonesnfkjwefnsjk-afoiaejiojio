//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: genius
// Genius Email Client v1.0 - Because ordinary is boring

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

struct email {
    char *from;
    char *to;
    char *subject;
    char *body;
};

int main() {
    setvbuf(stdin, NULL, _IONBF, 0);
    setvbuf(stdout, NULL, _IONBF, 0);

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8025),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    // Read email from the server
    char buffer[BUFFER_SIZE];
    while (read(sock, buffer, BUFFER_SIZE) > 0) {
        // Print the email
        printf("Received email from %s to %s with subject %s and body %s\n",
               buffer, buffer, buffer, buffer);

        // Check if the email is a reply
        if (strstr(buffer, "Reply to:") != NULL) {
            // Extract the reply email address
            char *reply_to = strstr(buffer, "Reply to:") + 7;
            // Send the reply email
            char reply[BUFFER_SIZE];
            sprintf(reply, "Hello from the genius email client!%s", reply_to);
            send(sock, reply, strlen(reply), 0);
        }
    }

    // Close the socket
    close(sock);

    return 0;
}