//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

#define MAX_USERNAME_LEN 20
#define MAX_PASSWORD_LEN 20
#define MAX_EMAIL_LEN 50
#define MAX_SUBJECT_LEN 20
#define MAX_MESSAGE_LEN 100

typedef struct {
    char username[MAX_USERNAME_LEN];
    char password[MAX_PASSWORD_LEN];
    char email[MAX_EMAIL_LEN];
    char subject[MAX_SUBJECT_LEN];
    char message[MAX_MESSAGE_LEN];
} user_info;

int main(void) {
    int sock;
    struct sockaddr_in server_addr;
    user_info user;

    // Initialize socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(PORT);

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    // Prompt user for login information
    printf("RetroMail\n");
    printf("Username: ");
    fgets(user.username, MAX_USERNAME_LEN, stdin);
    printf("Password: ");
    fgets(user.password, MAX_PASSWORD_LEN, stdin);

    // Send login information to server
    send(sock, user.username, strlen(user.username), 0);
    send(sock, user.password, strlen(user.password), 0);

    // Receive server response
    char server_response[100];
    recv(sock, server_response, 100, 0);

    // Print server response
    printf("Server response: %s\n", server_response);

    // Prompt user for email information
    printf("Compose email\n");
    printf("To: ");
    fgets(user.email, MAX_EMAIL_LEN, stdin);
    printf("Subject: ");
    fgets(user.subject, MAX_SUBJECT_LEN, stdin);
    printf("Message: ");
    fgets(user.message, MAX_MESSAGE_LEN, stdin);

    // Send email information to server
    send(sock, user.email, strlen(user.email), 0);
    send(sock, user.subject, strlen(user.subject), 0);
    send(sock, user.message, strlen(user.message), 0);

    // Receive server response
    char server_response_email[100];
    recv(sock, server_response_email, 100, 0);

    // Print server response
    printf("Server response (email): %s\n", server_response_email);

    // Close socket
    close(sock);

    return 0;
}