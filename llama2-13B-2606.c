//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 25
#define MAX_MESSAGE_SIZE 512

struct email {
    char *from;
    char *to;
    char *subject;
    char *message;
};

int main() {
    struct email email;
    char buffer[1024];
    socklen_t client_len = sizeof(struct sockaddr_in);
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };

    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming connections...\n");

    while (1) {
        if (accept(sock, (struct sockaddr *)&server_addr, &client_len) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        read(sock, buffer, 1024);
        buffer[1024 - 1] = '\0';

        // Parse email message
        char *message_start = strtok(buffer, "\n");
        char *message_end = strtok(NULL, "\n");
        email.message = message_start;

        // Extract email headers
        char *headers = strtok(NULL, "\n");
        char *header;
        while ((header = strtok(headers, ": ")) != NULL) {
            if (strcmp(header, "From") == 0) {
                email.from = strtok(NULL, "<");
            } else if (strcmp(header, "To") == 0) {
                email.to = strtok(NULL, "<");
            } else if (strcmp(header, "Subject") == 0) {
                email.subject = strtok(NULL, "<");
            }
        }

        // Send email response
        char *response = "Hello! This is a response to your email.\n";
        send(sock, response, strlen(response), 0);

        // Print email message and headers
        printf("Email Message:\n%s\n", email.message);
        printf("Email Headers:\nFrom: %s\nTo: %s\nSubject: %s\n",
            email.from, email.to, email.subject);

        // Free memory
        free(email.message);
        free(email.from);
        free(email.to);
        free(email.subject);
    }

    close(sock);
    return 0;
}