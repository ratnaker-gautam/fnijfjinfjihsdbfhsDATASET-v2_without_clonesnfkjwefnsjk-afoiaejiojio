//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <netinet/in.h>
#include <string.h>

int main() {
    // Setup the socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    // Specify the POP3 server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(110);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    int status = connect(sockfd, (struct sockaddr*) &server_addr, sizeof(server_addr));
    if (status == -1) {
        perror("connect() failed");
        exit(EXIT_FAILURE);
    }

    // Send the USER command
    char* username = "username";
    char user_cmd[strlen(username) + 6];
    sprintf(user_cmd, "USER %s\r\n", username);
    status = send(sockfd, user_cmd, strlen(user_cmd), 0);
    if (status == -1) {
        perror("send() failed");
        exit(EXIT_FAILURE);
    }

    // Receive the response
    char response[1024];
    status = recv(sockfd, response, sizeof(response), 0);
    if (status == -1) {
        perror("recv() failed");
        exit(EXIT_FAILURE);
    }

    // Check the response
    if (strncmp(response, "+OK", 3) != 0) {
        printf("Error receiving USER response: %s", response);
        exit(EXIT_FAILURE);
    }

    // Send the PASS command
    char* password = "password";
    char pass_cmd[strlen(password) + 6];
    sprintf(pass_cmd, "PASS %s\r\n", password);
    status = send(sockfd, pass_cmd, strlen(pass_cmd), 0);
    if (status == -1) {
        perror("send() failed");
        exit(EXIT_FAILURE);
    }

    // Receive the response
    status = recv(sockfd, response, sizeof(response), 0);
    if (status == -1) {
        perror("recv() failed");
        exit(EXIT_FAILURE);
    }

    // Check the response
    if (strncmp(response, "+OK", 3) != 0) {
        printf("Error receiving PASS response: %s", response);
        exit(EXIT_FAILURE);
    }

    // Send the STAT command
    char stat_cmd[] = "STAT\r\n";
    status = send(sockfd, stat_cmd, strlen(stat_cmd), 0);
    if (status == -1) {
        perror("send() failed");
        exit(EXIT_FAILURE);
    }

    // Receive the response
    status = recv(sockfd, response, sizeof(response), 0);
    if (status == -1) {
        perror("recv() failed");
        exit(EXIT_FAILURE);
    }

    // Check the response
    if (strncmp(response, "+OK ", 3) != 0) {
        printf("Error receiving STAT response: %s", response);
        exit(EXIT_FAILURE);
    }

    // Parse the number of messages from the response
    int num_messages = atoi(response + 4);

    // Send the LIST command
    char list_cmd[] = "LIST\r\n";
    status = send(sockfd, list_cmd, strlen(list_cmd), 0);
    if (status == -1) {
        perror("send() failed");
        exit(EXIT_FAILURE);
    }

    // Receive the response
    status = recv(sockfd, response, sizeof(response), 0);
    if (status == -1) {
        perror("recv() failed");
        exit(EXIT_FAILURE);
    }

    // Check the response
    if (strncmp(response, "+OK", 3) != 0) {
        printf("Error receiving LIST response: %s", response);
        exit(EXIT_FAILURE);
    }

    // Parse the message sizes from the response
    int message_sizes[num_messages];
    char* token = strtok(response + 4, "\r\n");
    int i = 0;
    while (token != NULL) {
        message_sizes[i++] = atoi(token);
        token = strtok(NULL, "\r\n");
    }

    // Send the RETR command for the first message
    char retr_cmd[strlen("RETR 1\r\n") + 1];
    sprintf(retr_cmd, "RETR 1\r\n");
    status = send(sockfd, retr_cmd, strlen(retr_cmd), 0);
    if (status == -1) {
        perror("send() failed");
        exit(EXIT_FAILURE);
    }

    // Receive the response
    status = recv(sockfd, response, sizeof(response), 0);
    if (status == -1) {
        perror("recv() failed");
        exit(EXIT_FAILURE);
    }

    // Check the response
    if (strncmp(response, "+OK", 3) != 0) {
        printf("Error receiving RETR response: %s", response);
        exit(EXIT_FAILURE);
    }

    // Print the message
    printf("%s", response + 4);

    // Send the QUIT command
    char quit_cmd[] = "QUIT\r\n";
    status = send(sockfd, quit_cmd, strlen(quit_cmd), 0);
    if (status == -1) {
        perror("send() failed");
        exit(EXIT_FAILURE);
    }

    // Close the socket
    close(sockfd);

    return 0;
}