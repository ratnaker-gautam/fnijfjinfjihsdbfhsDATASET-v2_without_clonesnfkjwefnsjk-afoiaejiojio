//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define BUF_SIZE 1024

struct termios orig_termios;

void reset_termios()
{
  tcsetattr(0, TCSANOW, &orig_termios);
}

void set_nonblocking_mode()
{
  struct termios new_termios;
  tcgetattr(0, &orig_termios);
  tcgetattr(0, &new_termios);

  new_termios.c_lflag &= ~(ICANON | ECHO);
  new_termios.c_cc[VTIME] = 0;
  new_termios.c_cc[VMIN] = 1;

  tcsetattr(0, TCSANOW, &new_termios);
}

int main()
{
  char buf[BUF_SIZE];
  int fd;
  int i;
  int start_time;
  int end_time;
  int cpm;
  int wpm;

  fd = open("/dev/tty", O_RDONLY | O_NONBLOCK);

  set_nonblocking_mode();

  printf("Press enter to start the test.\n");
  getchar();

  start_time = time(NULL);

  while (1)
  {
    int nread = read(fd, buf, BUF_SIZE);

    if (nread > 0)
    {
      for (i = 0; i < nread; i++)
      {
        if (buf[i] == '\n')
        {
          end_time = time(NULL);
          cpm = (i * 60) / (end_time - start_time);
          wpm = cpm / 5;
          printf("Your typing speed is %d cpm or %d wpm.\n", cpm, wpm);
          reset_termios();
          exit(0);
        }
      }
    }
  }

  return 0;
}