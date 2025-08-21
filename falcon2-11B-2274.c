//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <time.h>

// Global Variables
char *recipient;
char *message;
char *subject;
char *sender;
char *smtp_server = "smtp.example.com";
int smtp_port = 25;
int socketfd;
struct sockaddr_in serveraddr;

int main(int argc, char *argv[])
{
    if(argc!= 7) {
        printf("Usage: %s <recipient> <message> <subject> <sender> <smtp_server> <smtp_port>\n", argv[0]);
        return 1;
    }

    recipient = argv[1];
    message = argv[2];
    subject = argv[3];
    sender = argv[4];

    if(inet_pton(AF_INET, smtp_server, &serveraddr.sin_addr) <= 0) {
        fprintf(stderr, "Invalid SMTP server address\n");
        return 1;
    }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(smtp_port);

    socketfd = socket(AF_INET, SOCK_STREAM, 0);
    if(socketfd == -1) {
        perror("Socket creation failed");
        return 1;
    }

    if(connect(socketfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        perror("Connection failed");
        return 1;
    }

    time_t now = time(NULL);
    char *date_string = ctime(&now);
    date_string[strlen(date_string) - 1] = '\0'; // Remove '\n'

    sendmail(socketfd, recipient, message, subject, sender, date_string);

    close(socketfd);
    return 0;
}

// Sendmail function
void sendmail(int socketfd, char *recipient, char *message, char *subject, char *sender, char *date_string)
{
    char sendmail_command[] = "MAIL FROM:<";
    sendmail_command[strlen(sendmail_command) - 1] = '\0';
    strcat(sendmail_command, sender);
    strcat(sendmail_command, ">");
    sendmail_command[strlen(sendmail_command) - 1] = '\0';

    write(socketfd, sendmail_command, strlen(sendmail_command));
    fflush(stdout);

    char rcode = '\0';
    read(socketfd, &rcode, 1);

    if(rcode!= 250) {
        perror("Sending MAIL FROM command failed");
        exit(1);
    }

    char rcpt_command[] = "RCPT TO:<";
    rcpt_command[strlen(rcpt_command) - 1] = '\0';
    strcat(rcpt_command, recipient);
    strcat(rcpt_command, ">");
    rcpt_command[strlen(rcpt_command) - 1] = '\0';

    write(socketfd, rcpt_command, strlen(rcpt_command));
    fflush(stdout);

    rcode = '\0';
    read(socketfd, &rcode, 1);

    if(rcode!= 250) {
        perror("Sending RCPT TO command failed");
        exit(1);
    }

    char data_command[] = "DATA";
    data_command[strlen(data_command) - 1] = '\0';
    write(socketfd, data_command, strlen(data_command));
    fflush(stdout);

    rcode = '\0';
    read(socketfd, &rcode, 1);

    if(rcode!= 354) {
        perror("Sending DATA command failed");
        exit(1);
    }

    write(socketfd, "Subject: ", 9);
    fflush(stdout);

    strcpy(sendmail_command, "Subject: ");
    strcat(sendmail_command, subject);
    strcat(sendmail_command, "\r\n");

    write(socketfd, sendmail_command, strlen(sendmail_command));
    fflush(stdout);

    write(socketfd, message, strlen(message));
    fflush(stdout);

    write(socketfd, "\r\n.", 3);
    fflush(stdout);

    write(socketfd, ".", 1);
    fflush(stdout);

    rcode = '\0';
    read(socketfd, &rcode, 1);

    if(rcode!= 250) {
        perror("Sending DATA command failed");
        exit(1);
    }

    write(socketfd, "QUIT", 5);
    fflush(stdout);

    rcode = '\0';
    read(socketfd, &rcode, 1);

    if(rcode!= 221) {
        perror("Sending QUIT command failed");
        exit(1);
    }
}