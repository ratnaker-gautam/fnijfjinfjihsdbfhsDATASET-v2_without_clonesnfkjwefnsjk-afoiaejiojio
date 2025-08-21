//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAXLINE 1024
#define SERVER "./my_server"
#define PORT 110 // The standard POP3 port
#define USERNAME "your_username"
#define PASSWORD "your_password"

// Function to check for response from server
int check_response(FILE *fp, const char *expected) {
    char buffer[MAXLINE];
    fgets(buffer, MAXLINE, fp);
    if (strncmp(buffer, expected, strlen(expected)) == 0) {
        return 1; // Expected response received
    }
    printf("Unexpected response: %s", buffer);
    return 0; // Unexpected response
}

// Function to fetch and print email headers
void list_emails(FILE *fp) {
    fprintf(fp, "LIST\r\n");
    check_response(fp, "+OK");

    char buffer[MAXLINE];
    while (fgets(buffer, MAXLINE, fp) && strncmp(buffer, ".", 1) != 0) {
        printf("%s", buffer);
    }
}

// Function to delete an email from the server
void delete_email(FILE *fp, const char *msg_id) {
    fprintf(fp, "DELE %s\r\n", msg_id);
    check_response(fp, "+OK");
}

// Main function
int main() {
    int sockfd;
    struct sockaddr_in servaddr;
    FILE *fp;

    // Creating a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setting up the server address structure
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, SERVER, &servaddr.sin_addr) <= 0) {
        perror("Invalid address or address not supported");
        exit(EXIT_FAILURE);
    }

    // Connect to the POP3 server
    if (connect(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) < 0) {
        perror("Connection to the server failed");
        exit(EXIT_FAILURE);
    }

    // Creating a FILE stream for reading and writing from/to the socket
    fp = fdopen(sockfd, "r+");
    if (fp == NULL) {
        perror("fdopen failed");
        exit(EXIT_FAILURE);
    }

    // Greeting from the server
    check_response(fp, "+OK");

    // Sending user credentials
    fprintf(fp, "USER %s\r\n", USERNAME);
    check_response(fp, "+OK");
    fprintf(fp, "PASS %s\r\n", PASSWORD);
    check_response(fp, "+OK");

    // Fetch and print email headers
    printf("Fetching email headers...\n");
    list_emails(fp);

    // Here you can add code to delete specific emails
    // delete_email(fp, "1"); // Uncomment and change `1` to your desired message ID

    // Quit the session
    fprintf(fp, "QUIT\r\n");
    check_response(fp, "+OK");

    fclose(fp); // Close the stream which in turn closes the socket
    printf("Disconnected from POP3 server. Have a nice day!\n");

    return 0;
}