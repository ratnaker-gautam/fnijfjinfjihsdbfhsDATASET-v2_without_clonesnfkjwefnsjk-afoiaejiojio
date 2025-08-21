//GEMINI-pro DATASET v1.0 Category: QR code reader ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include <inttypes.h>
#include <ctype.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <signal.h>

#define BOLD "\033[1m"
#define RESET "\033[0m"
#define CENTER printf("\n\n\n")

struct terminalConfig {
    int fd;
    struct termios old;
    struct termios new;
};

static struct terminalConfig term;

void ansi(char* seq) { printf("\033[%s", seq); }

void die(const char *s) {
    perror(s);
    exit(1);
}

void terminalInit(void) {
    term.fd = open("/dev/tty", O_RDWR);
    if (term.fd == -1) die("open(/dev/tty)");
    if (tcgetattr(term.fd, &(term.old)) == -1) die("tcgetattr");

    term.new = term.old;
    term.new.c_lflag &= ~(ICANON);
    term.new.c_cc[VMIN] = 0;
    term.new.c_cc[VTIME] = 1;

    if (tcsetattr(term.fd, TCSANOW, &(term.new)) == -1) die("tcsetattr");
}

void terminalRestore(void) {
    if (tcsetattr(term.fd, TCSANOW, &(term.old)) == -1) die("tcsetattr");
    close(term.fd);
}

bool getch(char* c) {
    int n;
    while(true) {
        n = read(term.fd, c, 1);
        if (n == -1) return false;
        if (n == 0) continue;
        break;
    }
    return true;
}

void drawBox(int x1, int y1, int x2, int y2) {
    int i, j;
    i = x1; j = y1;
    while (i++ != x2) ansi("C");
    i = x1; j = y1;
    while (j++ != y2) {
        gotoxy(x1, j);
        ansi("B");
    }
    i = x1; j = y1;
    while (i++ != x2) ansi("C");
    i = x1; j = y1;
    while (j++ != y2) {
        gotoxy(i, y2);
        ansi("B");
    }
}

void fillBox(int x1, int y1, int x2, int y2, char c) {
    for (int i = y1+1; i < y2; i++) {
        gotoxy(x1+1, i);
        for (int j = x1+1; j < x2; j++) printf("%c", c);
    }
}

void gotoxy(int x, int y) {
    printf("\033[%d;%dH", y, x);
}

int main(void) {
    int n, i, j, k;

    terminalInit();

    int cx, cy, cw, ch;
    cx = 12; cy = 7; cw = 32; ch = 16;

    drawBox(cx, cy, cx+cw, cy+ch);

    i = (cw-2)/2.0 - 9;
    ansi("32;47m");
    gotoxy(cx+1+i, cy+1); printf("QR code reader");
    ansi(RESET);

    fillBox(cx+1+i+14, cy+1, cx+1+i+14+6, cy+1+1, '*');
    fillBox(cx+1+i+16, cy+1, cx+1+i+16+6, cy+1+1, '*');

    i = ((cw-2)/2.0) - (cw-2)/4.0;

    while(true) {
        ansi("32;47m");
        gotoxy(cx+i-2, cy+3); printf("[F]");
        gotoxy(cx+i+12, cy+3); printf("[S]");
        ansi(RESET);

        gotoxy(cx+i, cy+5);
        if (getch(&k)) {
            if (k == 'q') break;
            else if (k == 'F' || k == 'f') fillBox(cx+1, cy+1, cx+cw, cy+ch, ' ');
            else if (k == 'S' || k == 's') { gotoxy(cx+1, cy+1); printf("Processing..."); }
        }
    }

    terminalRestore();
}