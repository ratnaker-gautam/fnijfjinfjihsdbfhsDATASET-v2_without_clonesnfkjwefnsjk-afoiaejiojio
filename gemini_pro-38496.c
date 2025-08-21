//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: Dennis Ritchie
#include <time.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct {
    double x, y, z;
} vec3;

typedef struct {
    vec3 pos;
    vec3 vel;
    double mass;
} body;

#define G 6.674e-11
#define DT 0.01

void init_body(body *b, double m, vec3 *p, vec3 *v) {
    b->mass = m;
    b->pos = *p;
    b->vel = *v;
}

void update_body(body *b) {
    b->pos.x += b->vel.x*DT;
    b->pos.y += b->vel.y*DT;
    b->pos.z += b->vel.z*DT;
}

void calc_force(body *a, body *b) {
    vec3 d = {b->pos.x-a->pos.x, b->pos.y-a->pos.y, b->pos.z-a->pos.z};
    double r = sqrt(d.x*d.x + d.y*d.y + d.z*d.z);
    double f = G *a->mass*b->mass / (r*r);
    a->vel.x += f*d.x / a->mass*DT;
    a->vel.y += f*d.y / a->mass*DT;
    a->vel.z += f*d.z / a->mass*DT;
}

int main() {
    srand(time(NULL));

    body b[1000];

    for (int i=0; i<1000; i++) {
        vec3 p = {rand()/(RAND_MAX+1.0), rand()/(RAND_MAX+1.0), rand()/(RAND_MAX+1.0)};
        vec3 v = {rand()/(RAND_MAX+1.0), rand()/(RAND_MAX+1.0), rand()/(RAND_MAX+1.0)};
        init_body(&b[i], rand()/(RAND_MAX+1.0), &p, &v);
    }

    while (1) {
        for (int i=0; i<1000; i++) {
            update_body(&b[i]);
            for (int j=i+1; j<1000; j++) {
                calc_force(&b[i], &b[j]);
            }
        }
    }

    return 0;
}