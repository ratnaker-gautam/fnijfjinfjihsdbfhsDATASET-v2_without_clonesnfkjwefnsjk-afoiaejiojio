//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"
#define BUFSIZE 1024

int fd;
struct termios oldtio, newtio;

void ctrl_c_handler(int s) {
  printf("\nCaught SIGINT\n");
  tcsetattr(fd, TCSANOW, &oldtio);
  exit(0);
}

void setup() {
  fd = open(DEVICE, O_RDWR | O_NOCTTY);
  if (fd < 0) {
    perror(DEVICE);
    exit(-1);
  }

  tcgetattr(fd, &oldtio);
  newtio = oldtio;
  newtio.c_cflag = BAUDRATE | CS8 | CLOCAL | CREAD;
  newtio.c_iflag = IGNPAR;
  newtio.c_oflag = 0;
  newtio.c_lflag = 0;
  tcflush(fd, TCIFLUSH);
  tcsetattr(fd, TCSANOW, &newtio);
}

void cleanup() {
  tcsetattr(fd, TCSANOW, &oldtio);
  close(fd);
}

void send_command(const char *cmd) {
  int len = strlen(cmd);
  write(fd, cmd, len);
  write(fd, "\n", 1);
}

int main() {
  char buf[BUFSIZE];
  int bytes_read;

  signal(SIGINT, ctrl_c_handler);

  setup();

  send_command("init");

  while (1) {
    printf("Enter a command (q to quit): ");
    fgets(buf, BUFSIZE, stdin);
    if (buf[0] == 'q') break;

    send_command(buf);

    bytes_read = read(fd, buf, BUFSIZE);
    if (bytes_read > 0) {
      buf[bytes_read] = 0;
      printf("%s", buf);
    }
  }

  cleanup();

  return 0;
}