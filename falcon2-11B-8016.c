//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

// Function to send email
int send_email(char* subject, char* body, char* file_path, char* smtp_server, int smtp_port) {
    int sockfd, sent, n;
    struct sockaddr_in serv_addr;
    struct hostent *server;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    // Convert IP address to binary form
    server = gethostbyname(smtp_server);
    if (server == NULL) {
        perror("ERROR, no such host");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    bcopy((char *)server->h_addr, (char *)&serv_addr.sin_addr.s_addr, server->h_length);
    serv_addr.sin_port = htons(smtp_port);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(EXIT_FAILURE);
    }

    printf("Connected to %s\n", smtp_server);

    if (send(sockfd, subject, strlen(subject), 0) < 0) {
        perror("ERROR sending subject");
        exit(EXIT_FAILURE);
    }

    if (send(sockfd, body, strlen(body), 0) < 0) {
        perror("ERROR sending body");
        exit(EXIT_FAILURE);
    }

    if (send(sockfd, "From: ", 8, 0) < 0) {
        perror("ERROR sending from");
        exit(EXIT_FAILURE);
    }

    if (send(sockfd, file_path, strlen(file_path), 0) < 0) {
        perror("ERROR sending file path");
        exit(EXIT_FAILURE);
    }

    sent = send(sockfd, "\r\n", 2, 0);
    if (sent < 0) {
        perror("ERROR sending end of message");
        exit(EXIT_FAILURE);
    }

    close(sockfd);
    return 0;
}

// Function to read email file and load its contents into the email message
void read_email_file(char* file_path, char* email_msg) {
    FILE *fp;
    char line[100];

    fp = fopen(file_path, "r");
    if (fp == NULL) {
        perror("ERROR opening file");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), fp)) {
        strncat(email_msg, line, sizeof(email_msg));
        strncat(email_msg, "\r\n", sizeof(email_msg));
    }

    fclose(fp);
}

// Function to write email message to a file
void write_email_to_file(char* email_msg, char* file_path) {
    FILE *fp;

    fp = fopen(file_path, "w");
    if (fp == NULL) {
        perror("ERROR opening file");
        exit(EXIT_FAILURE);
    }

    fprintf(fp, "%s", email_msg);

    fclose(fp);
}

int main() {
    char email_msg[1000];
    char subject[100];
    char body[1000];
    char file_path[100];
    char smtp_server[100];
    int smtp_port = 25;

    // Read email file and load its contents into the email message
    read_email_file("email_file.txt", email_msg);

    // Set subject and body
    sprintf(subject, "Subject: Test Email");
    sprintf(body, "This is a test email message.");

    // Set SMTP server and port
    sprintf(smtp_server, "smtp.gmail.com");
    smtp_port = 587;

    // Send email
    send_email(subject, body, file_path, smtp_server, smtp_port);

    // Write email message to a file
    sprintf(file_path, "email_sent.txt");
    write_email_to_file(email_msg, file_path);

    return 0;
}