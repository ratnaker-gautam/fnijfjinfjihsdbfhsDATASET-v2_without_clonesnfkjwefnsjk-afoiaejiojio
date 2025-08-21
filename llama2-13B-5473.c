//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_EMAIL_LENGTH 512
#define MAX_SUBJECT_LENGTH 256

struct email {
    char *from;
    char *to;
    char *subject;
    char *message;
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct email email;

    printf("Welcome to the C Email Client!\n");

    while (1) {
        printf("Enter the email address of the sender: ");
        scanf("%s", email.from);
        printf("Enter the email address of the recipient: ");
        scanf("%s", email.to);
        printf("Enter the subject of the email: ");
        scanf("%s", email.subject);
        printf("Enter the message of the email: ");
        scanf("%s", email.message);

        send_email(sock, email.from, email.to, email.subject, email.message);

        printf("Email sent successfully! \n");
    }

    return 0;
}

void send_email(int sock, char *from, char *to, char *subject, char *message) {
    struct sockaddr_in server_addr;
    char buffer[1024];

    // Initialize the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(25);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Create the email message
    char *message_buf = malloc(strlen(message) + 1);
    strcpy(message_buf, message);

    // Send the email
    sendto(sock, message_buf, strlen(message_buf), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));

    free(message_buf);
}