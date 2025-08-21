//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 10000
#define BUFFER_SIZE 1024

struct romantic_email {
    char *from;
    char *to;
    char *subject;
    char *message;
};

int main() {
    struct sockaddr_in server_address;
    int sock;
    int send_status;
    char buffer[BUFFER_SIZE];
    struct romantic_email email;

    // Set up server address
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_address.sin_port = htons(PORT);

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Error connecting to server");
        exit(1);
    }

    // Prompt user for email information
    printf("Enter the recipient's email address: ");
    fgets(buffer, BUFFER_SIZE, stdin);
    email.to = buffer;

    printf("Enter the subject of your email: ");
    fgets(buffer, BUFFER_SIZE, stdin);
    email.subject = buffer;

    printf("Enter the message of your email: ");
    fgets(buffer, BUFFER_SIZE, stdin);
    email.message = buffer;

    // Send email
    send_status = send(sock, email.message, strlen(email.message), 0);
    if (send_status < 0) {
        perror("Error sending email");
        exit(1);
    }

    // Print success message
    printf("Email sent successfully!\n");

    // Close socket
    close(sock);

    return 0;
}