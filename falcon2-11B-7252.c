//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: rigorous
#include <stdio.h>
#include <math.h>

const double PI = 3.14159265358979323846;
const double GRAV_CONSTANT = 6.67430 * pow(10, -11);
const double MASS_EARTH = 5.97219 * pow(10, 24);
const double MASS_SUN = 1.98855 * pow(10, 30);

struct planet {
    double x, y, z;
    double vx, vy, vz;
    double mx, my, mz;
};

struct planet sun = {
    0, 0, 0,
    0, 0, 0,
    1, 0, 0
};

struct planet earth = {
    0, 0, 0,
    0, 0, 0,
    MASS_SUN / (MASS_SUN + MASS_EARTH),
    MASS_SUN / (MASS_SUN + MASS_EARTH),
    MASS_SUN / (MASS_SUN + MASS_EARTH)
};

struct planet jupiter = {
    5.203e8, -3.477e8, -3.633e8,
    6.773e-4, -1.043e-3, -1.460e-3,
    -1.166e-6, -2.282e-6, -2.372e-6
};

struct planet saturn = {
    1.433e9, -3.688e8, -3.520e8,
    2.255e-4, -1.208e-3, -1.471e-3,
    -1.631e-6, -2.854e-6, -2.901e-6
};

struct planet uranus = {
    2.877e9, -5.149e8, -3.553e8,
    1.354e-4, -5.569e-4, -6.301e-4,
    -2.187e-6, -5.318e-6, -5.184e-6
};

struct planet neptune = {
    4.503e9, -7.047e8, -3.063e8,
    1.919e-4, -6.482e-4, -7.485e-4,
    -2.456e-6, -5.767e-6, -5.567e-6
};

void update_planets() {
    sun.x += earth.mx * sun.x / (sun.mx * sun.x + sun.my * sun.y + sun.mz * sun.z);
    sun.y += earth.my * sun.y / (sun.mx * sun.x + sun.my * sun.y + sun.mz * sun.z);
    sun.z += earth.mz * sun.z / (sun.mx * sun.x + sun.my * sun.y + sun.mz * sun.z);

    earth.x += jupiter.mx * earth.x / (earth.mx * earth.x + earth.my * earth.y + earth.mz * earth.z);
    earth.y += jupiter.my * earth.y / (earth.mx * earth.x + earth.my * earth.y + earth.mz * earth.z);
    earth.z += jupiter.mz * earth.z / (earth.mx * earth.x + earth.my * earth.y + earth.mz * earth.z);

    jupiter.x += saturn.mx * jupiter.x / (jupiter.mx * jupiter.x + jupiter.my * jupiter.y + jupiter.mz * jupiter.z);
    jupiter.y += saturn.my * jupiter.y / (jupiter.mx * jupiter.x + jupiter.my * jupiter.y + jupiter.mz * jupiter.z);
    jupiter.z += saturn.mz * jupiter.z / (jupiter.mx * jupiter.x + jupiter.my * jupiter.y + jupiter.mz * jupiter.z);

    saturn.x += uranus.mx * saturn.x / (saturn.mx * saturn.x + saturn.my * saturn.y + saturn.mz * saturn.z);
    saturn.y += uranus.my * saturn.y / (saturn.mx * saturn.x + saturn.my * saturn.y + saturn.mz * saturn.z);
    saturn.z += uranus.mz * saturn.z / (saturn.mx * saturn.x + saturn.my * saturn.y + saturn.mz * saturn.z);

    uranus.x += neptune.mx * uranus.x / (uranus.mx * uranus.x + uranus.my * uranus.y + uranus.mz * uranus.z);
    uranus.y += neptune.my * uranus.y / (uranus.mx * uranus.x + uranus.my * uranus.y + uranus.mz * uranus.z);
    uranus.z += neptune.mz * uranus.z / (uranus.mx * uranus.x + uranus.my * uranus.y + uranus.mz * uranus.z);

    neptune.x += sun.mx * neptune.x / (sun.mx * sun.x + sun.my * sun.y + sun.mz * sun.z);
    neptune.y += sun.my * neptune.y / (sun.mx * sun.x + sun.my * sun.y + sun.mz * sun.z);
    neptune.z += sun.mz * neptune.z / (sun.mx * sun.x + sun.my * sun.y + sun.mz * sun.z);
}

int main() {
    printf("Sun x: %.10f, y: %.10f, z: %.10f\n", sun.x, sun.y, sun.z);
    printf("Earth x: %.10f, y: %.10f, z: %.10f\n", earth.x, earth.y, earth.z);
    printf("Jupiter x: %.10f, y: %.10f, z: %.10f\n", jupiter.x, jupiter.y, jupiter.z);
    printf("Saturn x: %.10f, y: %.10f, z: %.10f\n", saturn.x, saturn.y, saturn.z);
    printf("Uranus x: %.10f, y: %.10f, z: %.10f\n", uranus.x, uranus.y, uranus.z);
    printf("Neptune x: %.10f, y: %.10f, z: %.10f\n", neptune.x, neptune.y, neptune.z);
    printf("\n");

    for (int i = 0; i < 10; i++) {
        update_planets();
        printf("Sun x: %.10f, y: %.10f, z: %.10f\n", sun.x, sun.y, sun.z);
        printf("Earth x: %.10f, y: %.10f, z: %.10f\n", earth.x, earth.y, earth.z);
        printf("Jupiter x: %.10f, y: %.10f, z: %.10f\n", jupiter.x, jupiter.y, jupiter.z);
        printf("Saturn x: %.10f, y: %.10f, z: %.10f\n", saturn.x, saturn.y, saturn.z);
        printf("Uranus x: %.10f, y: %.10f, z: %.10f\n", uranus.x, uranus.y, uranus.z);
        printf("Neptune x: %.10f, y: %.10f, z: %.10f\n", neptune.x, neptune.y, neptune.z);
        printf("\n");
    }

    return 0;
}