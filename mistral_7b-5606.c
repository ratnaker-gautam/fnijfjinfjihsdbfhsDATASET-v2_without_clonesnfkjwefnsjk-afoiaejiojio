//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define WIDTH 50
#define HEIGHT 10
#define FONT_SIZE 2
#define DELAY 50000

typedef struct {
    int x, y;
} Point;

char *messages[] = {
    "Hello World!",
    "Welcome to C Programming!",
    "C is awesome!",
    "Programming is fun!",
    "Let's code!"
};

void print_char(int x, int y, char c) {
    FILE *fp;
    int i, j;

    fp = fopen("/dev/tty", "w");

    for (i = 0; i < y; i++)
        putchar('\n');

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (j == x && i == y) {
                fprintf(fp, "%c", c);
                fflush(fp);
                usleep(DELAY);
            } else {
                fprintf(fp, "%c", ' ');
                fflush(fp);
            }
        }
        putchar('\n');
    }

    fclose(fp);
}

void print_message(int x, int y, char *message) {
    int len = strlen(message);
    int i;

    for (i = 0; i < len; i++) {
        print_char(x + i, y, message[i]);
    }
}

int main() {
    int i, j;
    Point pos;

    mkdir("./images", 0777);
    chdir("./images");

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            pos.x = j;
            pos.y = i;
            print_char(pos.x, pos.y, ' ');
            sleep(1);
        }
        printf("\n");
    }

    for (i = 0; i < 5; i++) {
        pos.x = WIDTH / 2;
        pos.y = HEIGHT / 2 + i;
        print_message(pos.x, pos.y, messages[i]);
        sleep(2);

        for (j = 0; j < WIDTH; j++) {
            pos.x = j;
            pos.y = pos.y;
            print_char(pos.x, pos.y, ' ');
            sleep(1);
        }
        printf("\n");
    }

    chdir("..");
    rmdir("./images");

    return 0;
}