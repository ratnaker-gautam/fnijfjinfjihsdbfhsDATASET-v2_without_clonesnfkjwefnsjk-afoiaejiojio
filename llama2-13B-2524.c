//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 25
#define HOST "smtp.gmail.com"

// Structure to hold email data
typedef struct {
    char *from;
    char *to;
    char *subject;
    char *message;
} email_data_t;

// Function to send email
void send_email(email_data_t *data) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    // Set up socket address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, HOST, &server_addr.sin_addr);

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        exit(EXIT_FAILURE);
    }

    // Send email data
    char send_buffer[1024];
    sprintf(send_buffer, "From: %s\r\nTo: %s\r\nSubject: %s\r\n%s",
            data->from, data->to, data->subject, data->message);
    send(sock, send_buffer, strlen(send_buffer), 0);

    // Close socket
    close(sock);
}

int main(int argc, char *argv[]) {
    // Check command line arguments
    if (argc < 4) {
        printf("Usage: %s <from> <to> <subject> <message>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Create email data structure
    email_data_t data;
    data.from = argv[1];
    data.to = argv[2];
    data.subject = argv[3];
    data.message = argv[4];

    // Send email
    send_email(&data);

    return 0;
}