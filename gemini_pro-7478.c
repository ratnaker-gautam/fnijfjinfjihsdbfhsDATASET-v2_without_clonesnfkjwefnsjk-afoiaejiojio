//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <termios.h>

#define ESC "\033"
#define CUR_UP ESC "[A"
#define CUR_DOWN ESC "[B"
#define CUR_LEFT ESC "[D"
#define CUR_RIGHT ESC "[C"
#define CUR_HOME ESC "[H"
#define CUR_END ESC "[F"
#define CUR_CLEAR_SCREEN ESC "[2J"
#define CUR_CLEAR_LINE ESC "[K"

#define PLANET_COUNT 9

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
    double mass;
    char *name;
} Planet;

Planet planets[PLANET_COUNT];

void init_planets() {
    planets[0] = (Planet) {0, 0, 0, 0, 1e30, "Sun"};
    planets[1] = (Planet) {0.387e12, 0, 0, 12e3, 5.972e24, "Earth"};
    planets[2] = (Planet) {0.723e12, 0, 0, 3e3, 8.683e25, "Mars"};
    planets[3] = (Planet) {1.082e12, 0, 0, 10e3, 1.899e27, "Jupiter"};
    planets[4] = (Planet) {1.496e12, 0, 0, 6e3, 5.684e26, "Saturn"};
    planets[5] = (Planet) {1.833e12, 0, 0, 3e3, 8.683e25, "Uranus"};
    planets[6] = (Planet) {2.795e12, 0, 0, 1e3, 1.024e26, "Neptune"};
    planets[7] = (Planet) {3.954e12, 0, 0, 0.3e3, 1.303e23, "Pluto"};
    planets[8] = (Planet) {1.082e12, -1e12, 0, 10e3, 1.899e27, "Jupiter's Moon"};
}

void update_planets(double dt) {
    for (int i = 0; i < PLANET_COUNT; i++) {
        for (int j = i + 1; j < PLANET_COUNT; j++) {
            double dx = planets[i].x - planets[j].x;
            double dy = planets[i].y - planets[j].y;
            double dist = sqrt(dx * dx + dy * dy);
            double force = (6.67e-11 * planets[i].mass * planets[j].mass) / (dist * dist);
            double fdx = force * dx / dist;
            double fdy = force * dy / dist;
            planets[i].vx += fdx * dt / planets[i].mass;
            planets[i].vy += fdy * dt / planets[i].mass;
            planets[j].vx -= fdx * dt / planets[j].mass;
            planets[j].vy -= fdy * dt / planets[j].mass;
        }
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
    }
}

void draw_planets() {
    struct winsize size;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &size);
    double scale_x = size.ws_col / 2.e12;
    double scale_y = size.ws_row / 1.e12;
    printf(CUR_CLEAR_SCREEN);
    for (int i = 0; i < PLANET_COUNT; i++) {
        int x = (int) (planets[i].x * scale_x + size.ws_col / 2);
        int y = (int) (size.ws_row / 2 - planets[i].y * scale_y);
        printf(CUR_UP "%d;%dH%s", y, x, planets[i].name);
    }
    fflush(stdout);
}

int main() {
    struct termios old_term, new_term;
    tcgetattr(STDIN_FILENO, &old_term);
    new_term = old_term;
    new_term.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_term);
    srand(time(NULL));
    init_planets();
    double t = 0;
    double dt = 1e3;
    while (1) {
        update_planets(dt);
        draw_planets();
        usleep(1000);
        t += dt;
        char key = getchar();
        if (key == 'q') {
            break;
        } else if (key == '+') {
            dt *= 1.1;
        } else if (key == '-') {
            dt /= 1.1;
        }
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &old_term);
    return 0;
}