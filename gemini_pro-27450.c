//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: energetic
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_TURBULENCE 100
#define MAX_CLOUDS 100

typedef struct {
    int x;
    int y;
    int z;
} Vector3D;

typedef struct {
    Vector3D position;
    float speed;
    float direction;
    float size;
    int color;
} Cloud;

typedef struct {
    int intensity;
    int duration;
} Turbulence;

void createClouds(Cloud *clouds, int numClouds) {
    for (int i = 0; i < numClouds; i++) {
        clouds[i].position.x = rand() % 1000;
        clouds[i].position.y = rand() % 1000;
        clouds[i].position.z = rand() % 1000;
        clouds[i].speed = (rand() % 10) / 10.0f;
        clouds[i].direction = rand() % 360;
        clouds[i].size = (rand() % 10) / 10.0f;
        clouds[i].color = rand() % 0xFFFFFF;
    }
}

void createTurbulence(Turbulence *turbulence, int numTurbulence) {
    for (int i = 0; i < numTurbulence; i++) {
        turbulence[i].intensity = rand() % MAX_TURBULENCE;
        turbulence[i].duration = rand() % 100;
    }
}

void updateClouds(Cloud *clouds, int numClouds, float deltaTime) {
    for (int i = 0; i < numClouds; i++) {
        clouds[i].position.x += clouds[i].speed * deltaTime * cos(clouds[i].direction);
        clouds[i].position.y += clouds[i].speed * deltaTime * sin(clouds[i].direction);
        clouds[i].position.z += (rand() % 10) / 10.0f * deltaTime;
        if (clouds[i].position.x < 0) {
            clouds[i].position.x = 1000;
        } else if (clouds[i].position.x > 1000) {
            clouds[i].position.x = 0;
        }
        if (clouds[i].position.y < 0) {
            clouds[i].position.y = 1000;
        } else if (clouds[i].position.y > 1000) {
            clouds[i].position.y = 0;
        }
        if (clouds[i].position.z < 0) {
            clouds[i].position.z = 1000;
        } else if (clouds[i].position.z > 1000) {
            clouds[i].position.z = 0;
        }
    }
}

void updateTurbulence(Turbulence *turbulence, int numTurbulence, float deltaTime) {
    for (int i = 0; i < numTurbulence; i++) {
        turbulence[i].duration -= deltaTime;
        if (turbulence[i].duration <= 0) {
            turbulence[i].intensity = 0;
        }
    }
}

void drawClouds(Cloud *clouds, int numClouds) {
    for (int i = 0; i < numClouds; i++) {
        printf("Cloud %d:\n", i);
        printf("Position: (%d, %d, %d)\n", clouds[i].position.x, clouds[i].position.y, clouds[i].position.z);
        printf("Speed: %f\n", clouds[i].speed);
        printf("Direction: %f\n", clouds[i].direction);
        printf("Size: %f\n", clouds[i].size);
        printf("Color: %x\n", clouds[i].color);
        printf("\n");
    }
}

void drawTurbulence(Turbulence *turbulence, int numTurbulence) {
    for (int i = 0; i < numTurbulence; i++) {
        printf("Turbulence %d:\n", i);
        printf("Intensity: %d\n", turbulence[i].intensity);
        printf("Duration: %d\n", turbulence[i].duration);
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Cloud clouds[MAX_CLOUDS];
    Turbulence turbulence[MAX_TURBULENCE];

    createClouds(clouds, MAX_CLOUDS);
    createTurbulence(turbulence, MAX_TURBULENCE);

    float deltaTime = 1.0f / 60.0f;

    while (1) {
        updateClouds(clouds, MAX_CLOUDS, deltaTime);
        updateTurbulence(turbulence, MAX_TURBULENCE, deltaTime);
        drawClouds(clouds, MAX_CLOUDS);
        drawTurbulence(turbulence, MAX_TURBULENCE);
    }

    return 0;
}