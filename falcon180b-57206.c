//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: Dennis Ritchie
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
#include<time.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<fcntl.h>
#include<errno.h>
#define MAX_LINE_LEN 1024
#define PORT_NUMBER 25

struct sockaddr_in server_addr;
int sockfd, bytes_received;
char line[MAX_LINE_LEN];

void main()
{
    char *username = "your_username";
    char *password = "your_password";
    char *mail_server = "smtp.gmail.com";
    char *from_email = "your_email_address";
    char *to_email = "recipient_email_address";
    char *subject = "Test Email";
    char *message = "This is a test email sent using SMTP client in C.";

    int rc;
    fd_set readfds;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd == -1)
    {
        printf("Error creating socket\n");
        exit(0);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT_NUMBER);
    inet_pton(AF_INET, mail_server, &server_addr.sin_addr);

    rc = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if(rc == -1)
    {
        printf("Error connecting to server\n");
        exit(0);
    }

    printf("Connected to server\n");

    rc = send(sockfd, username, strlen(username), 0);
    if(rc == -1)
    {
        printf("Error sending username\n");
        exit(0);
    }

    rc = send(sockfd, password, strlen(password), 0);
    if(rc == -1)
    {
        printf("Error sending password\n");
        exit(0);
    }

    printf("Login successful\n");

    char *helo_cmd = "HELO ";
    char *mail_cmd = "MAIL FROM:<";
    char *rcpt_cmd = ">";
    char *data_cmd = "DATA";
    char *quit_cmd = "QUIT";

    send(sockfd, helo_cmd, strlen(helo_cmd), 0);
    send(sockfd, mail_cmd, strlen(mail_cmd) + strlen(from_email) + 2, 0);
    send(sockfd, rcpt_cmd, strlen(rcpt_cmd) + strlen(to_email) + 2, 0);
    send(sockfd, data_cmd, strlen(data_cmd), 0);

    FILE *file = fopen("email_body.txt", "r");
    if(file == NULL)
    {
        printf("Error opening file\n");
        exit(0);
    }

    char line_from_file[MAX_LINE_LEN];
    while(fgets(line_from_file, MAX_LINE_LEN, file)!= NULL)
    {
        send(sockfd, line_from_file, strlen(line_from_file), 0);
    }

    fclose(file);
    send(sockfd, ".\r\n", 3, 0);

    printf("Email sent successfully\n");

    close(sockfd);
    exit(0);
}