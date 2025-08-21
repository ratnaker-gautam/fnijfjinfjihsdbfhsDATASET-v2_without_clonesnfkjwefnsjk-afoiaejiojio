//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void send_smtp_command(int sockfd, const char *command, char *response, size_t response_size) {
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, response, response_size, 0);
}

void die(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

int main() {
    printf("In the husk of the old world, a lone survivor leads a scavenger trip into the abandoned ruins...\n");
    
    int sockfd;
    struct sockaddr_in server_address;
    char buffer[BUFFER_SIZE];

    // Establishing a connection in the wasteland
    printf("Establishing connection to the SMTP station...\n");
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) die("Failed to create socket");

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(SMTP_PORT);
    
    // The last beacon of hope
    server_address.sin_addr.s_addr = inet_addr("192.0.2.1"); // Placeholder IP
    if (connect(sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) 
        die("Failed to connect to beacon");

    // Greet the server
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Response from server: %s", buffer);

    // HELO command
    send_smtp_command(sockfd, "HELO wasteland\r\n", buffer, BUFFER_SIZE);
    printf("Server response: %s", buffer);

    // Authorization
    // (Assuming basic authorization for the sake of survival)
    send_smtp_command(sockfd, "AUTH LOGIN\r\n", buffer, BUFFER_SIZE);
    printf("Server response: %s", buffer);
    
    // Fake username and password
    const char *username = "survivor@example.com";
    const char *password = "quesadilla123"; // Foraging remains taught necessity
    char base64_user[BUFFER_SIZE], base64_pass[BUFFER_SIZE];
    
    // Simulate base64 encoding of credentials to survive
    strcpy(base64_user, "c3Vydml2b3JAZXhhbXBsZS5jb20=\n"); // Base64 for username
    strcpy(base64_pass, "cXVlc2FkZWxsYTFyZXN0cg==\n"); // Base64 for password

    send_smtp_command(sockfd, base64_user, buffer, BUFFER_SIZE);
    printf("Server response: %s", buffer);
    
    send_smtp_command(sockfd, base64_pass, buffer, BUFFER_SIZE);
    printf("Server response: %s", buffer);

    // Prepare email
    send_smtp_command(sockfd, "MAIL FROM:<survivor@example.com>\r\n", buffer, BUFFER_SIZE);
    printf("Server response: %s", buffer);

    send_smtp_command(sockfd, "RCPT TO:<scavenger@lastrefuge.org>\r\n", buffer, BUFFER_SIZE);
    printf("Server response: %s", buffer);

    // Start the message
    send_smtp_command(sockfd, "DATA\r\n", buffer, BUFFER_SIZE);
    printf("Server response: %s", buffer);

    // Message subject and body
    const char *message = "Subject: A message from the ruins\r\n"
                          "From: survivor@example.com\r\n"
                          "To: scavenger@lastrefuge.org\r\n"
                          "\r\n"
                          "Hello, fellow survivor. The wasteland is harsh, but our spirits endure.\r\n"
                          "Stay strong and carry on.\r\n"
                          ".\r\n"; // The ending mark for data section

    send(sockfd, message, strlen(message), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server response: %s", buffer);

    // Quit the session
    send_smtp_command(sockfd, "QUIT\r\n", buffer, BUFFER_SIZE);
    printf("Server response: %s", buffer);

    // Finalize the connection
    close(sockfd);
    printf("Connection to the SMTP station terminated. Message dispatched into the void.\n");
    
    return 0;
}