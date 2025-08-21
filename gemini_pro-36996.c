//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: random
// Virtual Remote Control Vehicle Simulator

#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_LEFT 75
#define KEY_RIGHT 77
#define KEY_QUIT 'q'

struct Vehicle {
    int x, y;
    char dir;
};

void moveVehicle(struct Vehicle *v, char dir) {
    switch (dir) {
    case 'W':
        v->y--;
        break;
    case 'S':
        v->y++;
        break;
    case 'A':
        v->x--;
        break;
    case 'D':
        v->x++;
        break;
    }
    v->dir = dir;
}

void printVehicle(struct Vehicle *v) {
    printf("Vehicle at (%d,%d), facing %c\n", v->x, v->y, v->dir);
}

int main() {
    struct Vehicle v = {0, 0, 'N'};
    char key;
    while ((key = getchar()) != KEY_QUIT) {
        switch (key) {
        case KEY_UP:
            moveVehicle(&v, 'W');
            break;
        case KEY_DOWN:
            moveVehicle(&v, 'S');
            break;
        case KEY_LEFT:
            moveVehicle(&v, 'A');
            break;
        case KEY_RIGHT:
            moveVehicle(&v, 'D');
            break;
        }
        printVehicle(&v);
    }
    return 0;
}