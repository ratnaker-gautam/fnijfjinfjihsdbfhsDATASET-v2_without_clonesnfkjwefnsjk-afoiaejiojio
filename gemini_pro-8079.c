//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: Dennis Ritchie
/* Building a SMTP Client */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

/* SMTP Port */
#define PORT 587

/* SMTP Server */
#define HOST "smtp.example.com"

/* Email Address */
#define FROM "user@example.com"

/* Recipient Email Address */
#define TO "recipient@example.com"

/* Email Subject */
#define SUBJECT "Test Email"

/* Email Body */
#define BODY "This is a test email from a SMTP client."

/* SMTP Commands */
#define HELO "HELO %s\r\n"
#define MAIL_FROM "MAIL FROM: <%s>\r\n"
#define RCPT_TO "RCPT TO: <%s>\r\n"
#define DATA "DATA\r\n"
#define SUBJECT_HEADER "Subject: %s\r\n"
#define BODY_HEADER "\r\n%s\r\n.\r\n"
#define QUIT "QUIT\r\n"

/* SMTP Response Codes */
#define OK "250"

int main(int argc, char ** argv) {

	/* Socket */
	int sock;

	/* Socket Address */
	struct sockaddr_in addr;

	/* SMTP Buffer */
	char buffer[1024];

	/* Create a socket */
	sock = socket(AF_INET, SOCK_STREAM, 0);
	if (sock == -1) {
		perror("socket");
		return EXIT_FAILURE;
	}

	/* Setup socket address */
	addr.sin_family = AF_INET;
	addr.sin_port = htons(PORT);
	addr.sin_addr.s_addr = inet_addr(HOST);

	/* Connect to the server */
	if (connect(sock, (struct sockaddr *) & addr, sizeof(addr)) == -1) {
		perror("connect");
		return EXIT_FAILURE;
	}

	/* Receive greeting from server */
	recv(sock, buffer, sizeof(buffer), 0);
	if (strstr(buffer, OK) == NULL) {
		fprintf(stderr, "Error: SMTP server greeting not received.\n");
		return EXIT_FAILURE;
	}

	/* Send HELO command */
	sprintf(buffer, HELO, HOST);
	send(sock, buffer, strlen(buffer), 0);
	recv(sock, buffer, sizeof(buffer), 0);
	if (strstr(buffer, OK) == NULL) {
		fprintf(stderr, "Error: SMTP server HELO not accepted.\n");
		return EXIT_FAILURE;
	}

	/* Send MAIL FROM command */
	sprintf(buffer, MAIL_FROM, FROM);
	send(sock, buffer, strlen(buffer), 0);
	recv(sock, buffer, sizeof(buffer), 0);
	if (strstr(buffer, OK) == NULL) {
		fprintf(stderr, "Error: SMTP server MAIL FROM not accepted.\n");
		return EXIT_FAILURE;
	}

	/* Send RCPT TO command */
	sprintf(buffer, RCPT_TO, TO);
	send(sock, buffer, strlen(buffer), 0);
	recv(sock, buffer, sizeof(buffer), 0);
	if (strstr(buffer, OK) == NULL) {
		fprintf(stderr, "Error: SMTP server RCPT TO not accepted.\n");
		return EXIT_FAILURE;
	}

	/* Send DATA command */
	send(sock, DATA, strlen(DATA), 0);
	recv(sock, buffer, sizeof(buffer), 0);
	if (strstr(buffer, OK) == NULL) {
		fprintf(stderr, "Error: SMTP server DATA not accepted.\n");
		return EXIT_FAILURE;
	}

	/* Send email header */
	sprintf(buffer, SUBJECT_HEADER, SUBJECT);
	send(sock, buffer, strlen(buffer), 0);

	/* Send email body */
	sprintf(buffer, BODY_HEADER, BODY);
	send(sock, buffer, strlen(buffer), 0);

	/* Send QUIT command */
	send(sock, QUIT, strlen(QUIT), 0);
	recv(sock, buffer, sizeof(buffer), 0);
	if (strstr(buffer, OK) == NULL) {
		fprintf(stderr, "Error: SMTP server QUIT not accepted.\n");
		return EXIT_FAILURE;
	}

	/* Close socket */
	close(sock);

	return EXIT_SUCCESS;
}