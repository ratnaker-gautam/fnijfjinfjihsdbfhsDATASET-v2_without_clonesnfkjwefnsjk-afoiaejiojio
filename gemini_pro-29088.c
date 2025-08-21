//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 8192

#define POP3_PORT 110
#define POP3_USER "username"
#define POP3_PASS "password"
#define POP3_SERVER "host.example.com"

void die(const char *error) {
    perror(error);
    exit(EXIT_FAILURE);
}

int main() {
    // Let's get ready to rock! We're going to build a super cool POP3 client that will help us download those precious emails!

    // First, we need to make a socket connection to the POP3 server.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        die("socket()");
    }

    // Now, we need to connect to the POP3 server.
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(POP3_PORT);
    if (inet_pton(AF_INET, POP3_SERVER, &servaddr.sin_addr) <= 0) {
        die("inet_pton()");
    }
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        die("connect()");
    }

    // Yay! We're connected to the POP3 server. Now, let's greet it with a "HELO" command.
    char *helo = "HELO localhost\r\n";
    if (send(sockfd, helo, strlen(helo), 0) == -1) {
        die("send()");
    }

    // Time to authenticate ourselves. Let's send the USER command followed by our username.
    char *user = "USER " POP3_USER "\r\n";
    if (send(sockfd, user, strlen(user), 0) == -1) {
        die("send()");
    }

    // Next up, the PASS command with our password.
    char *pass = "PASS " POP3_PASS "\r\n";
    if (send(sockfd, pass, strlen(pass), 0) == -1) {
        die("send()");
    }

    // We're in! Now, let's see how many emails we have. The STAT command will tell us.
    char *stat = "STAT\r\n";
    if (send(sockfd, stat, strlen(stat), 0) == -1) {
        die("send()");
    }

    // The server will send us a response with the number of emails and their total size. Let's store it in a buffer.
    char buffer[BUFFER_SIZE];
    if (recv(sockfd, buffer, BUFFER_SIZE, 0) == -1) {
        die("recv()");
    }

    // We got the number of emails! Let's parse it out of the response.
    char *num_emails_str = strtok(buffer, " ");
    if (num_emails_str == NULL) {
        die("strtok()");
    }
    int num_emails = atoi(num_emails_str);

    // Now, let's loop through each email and download it.
    for (int i = 1; i <= num_emails; i++) {
        // First, we need the message size. The LIST command will give us that for a specific email.
        char list[BUFFER_SIZE];
        snprintf(list, BUFFER_SIZE, "LIST %d\r\n", i);
        if (send(sockfd, list, strlen(list), 0) == -1) {
            die("send()");
        }
        if (recv(sockfd, buffer, BUFFER_SIZE, 0) == -1) {
            die("recv()");
        }

        // We got the message size! Let's parse it out of the response.
        char *message_size_str = strtok(buffer, " ");
        if (message_size_str == NULL) {
            die("strtok()");
        }
        int message_size = atoi(message_size_str);

        // Finally, we can download the email with the RETR command.
        char retr[BUFFER_SIZE];
        snprintf(retr, BUFFER_SIZE, "RETR %d\r\n", i);
        if (send(sockfd, retr, strlen(retr), 0) == -1) {
            die("send()");
        }

        // The server will send us the email. Let's store it in a file.
        char filename[BUFFER_SIZE];
        snprintf(filename, BUFFER_SIZE, "email-%d.txt", i);
        FILE *fp = fopen(filename, "w");
        if (fp == NULL) {
            die("fopen()");
        }

        // Read the email data from the socket and write it to the file.
        size_t total_bytes_received = 0;
        while (total_bytes_received < message_size) {
            int bytes_received = recv(sockfd, buffer, BUFFER_SIZE, 0);
            if (bytes_received == -1) {
                die("recv()");
            }
            fwrite(buffer, 1, bytes_received, fp);
            total_bytes_received += bytes_received;
        }

        fclose(fp);
        printf("Downloaded email %d to file %s\n", i, filename);
    }

    // We're all done downloading emails! Let's say goodbye to the POP3 server with the QUIT command.
    char *quit = "QUIT\r\n";
    if (send(sockfd, quit, strlen(quit), 0) == -1) {
        die("send()");
    }

    // Close the socket and we're done!
    close(sockfd);
    return 0;
}