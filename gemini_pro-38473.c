//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

int main() {
  int sock, port = 110;
  char ip[] = "127.0.0.1";
  struct sockaddr_in server;

  // Behold, the socket emerges!
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    printf("Socket creation failed! Alas!");
    exit(1);
  }

  // Now, let us unravel the server's abode.
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_port = htons(port);
  if (inet_pton(AF_INET, ip, &server.sin_addr) <= 0) {
    printf("Invalid server address! Cursed be thy Ethernet!");
    exit(1);
  }

  // We shall connect to the server, oh venerable one.
  if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    printf("Connection failed! Woe is me!");
    exit(1);
  }

  // Now, let us exchange pleasantries with the digital world.
  char buff[1024];
  memset(buff, 0, sizeof(buff));
  if (recv(sock, buff, sizeof(buff), 0) < 0) {
    printf("Oh, the horror! Reception failed!");
    exit(1);
  }

  // Let us decipher the server's greeting.
  if (strstr(buff, "+OK") == NULL) {
    printf("Server's welcome is devoid of joy! Curse thy mail provider!");
    exit(1);
  }

  printf("Huzzah! The server greets us with: %s", buff);

  // Now, let us identify ourselves, oh mighty user.
  char user_id[100];
  printf("Pray, what is thy user ID, O esteemed master?");
  scanf("%s", user_id);

  // Let us send our identity to the server.
  memset(buff, 0, sizeof(buff));
  sprintf(buff, "USER %s\r\n", user_id);
  if (send(sock, buff, strlen(buff), 0) < 0) {
    printf("Transmission of user ID failed! May thy fingers be swift!");
    exit(1);
  }

  // Behold, the server's verdict upon our identity.
  memset(buff, 0, sizeof(buff));
  if (recv(sock, buff, sizeof(buff), 0) < 0) {
    printf("Oh, the agony! Reception of server's response failed!");
    exit(1);
  }

  // Let us interpret the server's divine decree.
  if (strstr(buff, "+OK") == NULL) {
    printf("Alas, the server rejects our identity! Curse thy ISP!");
    exit(1);
  }

  printf("Welcome, %s! Thy identity is accepted: %s", user_id, buff);

  // Now, let us reveal thy password, O master of secrets.
  char password[100];
  printf("Pray, what is thy password, O keeper of wisdom?");
  scanf("%s", password);

  // Let us send our precious password to the server.
  memset(buff, 0, sizeof(buff));
  sprintf(buff, "PASS %s\r\n", password);
  if (send(sock, buff, strlen(buff), 0) < 0) {
    printf("Transmission of password failed! May thy keystrokes be accurate!");
    exit(1);
  }

  // Behold, the server's response to our password.
  memset(buff, 0, sizeof(buff));
  if (recv(sock, buff, sizeof(buff), 0) < 0) {
    printf("Oh, the torment! Reception of password confirmation failed!");
    exit(1);
  }

  // Let us unravel the server's verdict once more.
  if (strstr(buff, "+OK") == NULL) {
    printf("Alas, the server denies our password! May thy memory be refreshed!");
    exit(1);
  }

  printf("Thy password is accepted! Rejoice, O master of the virtual realm!");

  return 0;
}