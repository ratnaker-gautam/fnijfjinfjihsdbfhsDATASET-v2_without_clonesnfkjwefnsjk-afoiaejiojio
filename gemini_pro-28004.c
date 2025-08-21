//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <GL/glut.h>

typedef struct _POS {
	int x;
	int y;
} POS;

typedef struct _CAR {
	POS pos;
	float angle;
	float speed;
	int shape;
} CAR;

CAR car;
int screen_width, screen_height;
float delta_t = 0.01;

void draw_car(CAR car) {
	glPushMatrix();
	glTranslatef(car.pos.x, car.pos.y, 0);
	glRotatef(car.angle, 0, 0, 1);
	switch (car.shape) {
	case 0:
		// Rectangle
		glBegin(GL_QUADS);
			glVertex3f(-0.5, -0.5, 0);
			glVertex3f(-0.5, 0.5, 0);
			glVertex3f(0.5, 0.5, 0);
			glVertex3f(0.5, -0.5, 0);
		glEnd();
		break;
	case 1:
		// Circle
		glBegin(GL_TRIANGLE_FAN);
			glVertex3f(0, 0, 0);
			for (float i = 0; i <= 2 * M_PI; i += M_PI / 12) {
				glVertex3f(cos(i) * 0.5, sin(i) * 0.5, 0);
			}
		glEnd();
		break;
	case 2:
		// Triangle
		glBegin(GL_TRIANGLES);
			glVertex3f(-0.5, -0.5, 0);
			glVertex3f(0.5, -0.5, 0);
			glVertex3f(0, 0.5, 0);
		glEnd();
		break;
	}
	glPopMatrix();
}

void move_car(CAR *car, int direction) {
	switch (direction) {
	case 0:
		// Forward
		car->pos.x += car->speed * cos(car->angle) * delta_t;
		car->pos.y += car->speed * sin(car->angle) * delta_t;
		break;
	case 1:
		// Backward
		car->pos.x -= car->speed * cos(car->angle) * delta_t;
		car->pos.y -= car->speed * sin(car->angle) * delta_t;
		break;
	case 2:
		// Left
		car->angle -= car->speed * delta_t;
		break;
	case 3:
		// Right
		car->angle += car->speed * delta_t;
		break;
	case 4:
		// Shape shift
		car->shape = (car->shape + 1) % 3;
		break;
	}
}

void display() {
	glClear(GL_COLOR_BUFFER_BIT);
	draw_car(car);
	glutSwapBuffers();
}

void reshape(int width, int height) {
	screen_width = width;
	screen_height = height;
	glViewport(0, 0, width, height);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0, width, 0, height);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

void keyboard(unsigned char key, int x, int y) {
	switch (key) {
	case 'w':
		move_car(&car, 0);
		break;
	case 's':
		move_car(&car, 1);
		break;
	case 'a':
		move_car(&car, 2);
		break;
	case 'd':
		move_car(&car, 3);
		break;
	case 'c':
		move_car(&car, 4);
		break;
	}
}

void idle() {
	glutPostRedisplay();
}

int main(int argc, char **argv) {
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
	glutInitWindowSize(500, 500);
	glutInitWindowPosition(100, 100);
	glutCreateWindow("Remote Control Vehicle Simulation");
	glutDisplayFunc(display);
	glutReshapeFunc(reshape);
	glutKeyboardFunc(keyboard);
	glutIdleFunc(idle);

	car.pos.x = screen_width / 2;
	car.pos.y = screen_height / 2;
	car.angle = 0;
	car.speed = 5;
	car.shape = 0;

	glutMainLoop();
	return 0;
}