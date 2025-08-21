//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_LINE 256

void fatal(char *s)
{
	perror(s);
	exit(EXIT_FAILURE);
}

// Encrypt msg with Caesar cipher
char *encrypt(char *msg, int key) {
  static char encrypted[MAX_LINE];
  int msg_len = strlen(msg);

  for (int i = 0; i < msg_len; i++) {
    encrypted[i] = msg[i] + key;
  }
  encrypted[msg_len] = '\0';

  return encrypted;
}

int main(int argc, char *argv[])
{
	if (argc != 2) {
		printf("Usage: email-client <host>\n");
		return 1;
	}

	struct sockaddr_in servaddr;
	int sockfd;
	char buf[MAX_LINE];

	sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (sockfd == -1)
		fatal("socket");

	servaddr.sin_family = AF_INET;
	servaddr.sin_port = htons(3000);
	if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0)
		fatal("inet_pton");

	if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1)
		fatal("connect");

	while (1) {
		printf("> ");
		fgets(buf, MAX_LINE, stdin);

		if (!strcmp(buf, "quit\n"))
			break;

    // Encrypt msg
    char *encrypted = encrypt(buf, 3);

		if (send(sockfd, encrypted, strlen(encrypted), 0) == -1)
			fatal("send");
	}

	close(sockfd);
	return 0;
}