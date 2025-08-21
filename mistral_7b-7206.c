//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: Ken Thompson
#include <stdio.h>

void draw_h(int y) {
    for (int x = 0; x < 5; x++)
        putchar(x < 3 ? 'H' : '-');
    putchar('\n');
    putchar(y > 4 ? '\n' : ' ');
}

void draw_e(int y) {
    putchar('e');
    for (int x = 0; x < 3; x++)
        putchar('o');
    putchar('\n');
}

void draw_l(int y) {
    for (int x = 0; x < 4; x++)
        putchar(x < 2 ? 'l' : '-');
    putchar('\n');
}

void draw_o(int y) {
    putchar('o');
    for (int x = 0; x < 3; x++)
        putchar('o');
    putchar('\n');
}

void draw_w(int y) {
    putchar('w');
    for (int x = 0; x < 4; x++)
        putchar('-');
    putchar('-\n');
}

void draw_r(int y) {
    putchar('r');
    for (int x = 0; x < 3; x++)
        putchar('r');
    putchar('\n');
}

void draw_l_reverse(int y) {
    putchar('\n');
    for (int x = 0; x < 4; x++)
        putchar('l');
    putchar('l');
}

void draw_d(int y) {
    putchar('d');
    for (int x = 0; x < 3; x++)
        putchar('-');
    putchar('\n');
}

void draw_h_reverse(int y) {
    for (int x = 0; x < 5; x++)
        putchar(x < 3 ? '-' : 'H');
    putchar('\n');
}

int main() {
    int y = 1;

    for (int i = 0; i < 7; i++) {
        switch (i) {
            case 0:
                draw_h(y);
                break;
            case 1:
                draw_e(y);
                break;
            case 2:
                draw_l(y);
                break;
            case 3:
                draw_o(y);
                break;
            case 4:
                draw_w(y);
                break;
            case 5:
                draw_r(y);
                break;
            case 6:
                draw_l_reverse(y);
                break;
        }
        y += 2;
    }

    for (int i = 0; i < 3; i++) {
        switch (i) {
            case 0:
                draw_h_reverse(0);
                break;
            case 1:
                draw_d(0);
                break;
            case 2:
                draw_d(1);
                break;
        }
    }

    return 0;
}