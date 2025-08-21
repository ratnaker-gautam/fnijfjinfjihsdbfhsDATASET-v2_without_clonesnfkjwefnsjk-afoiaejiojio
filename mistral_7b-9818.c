//MISTRAL-7B DATASET v1.0 Category: File system simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_SHAPES 10
#define SHAPE_SIZE 100

typedef struct {
    char name[20];
    char data[SHAPE_SIZE];
    mode_t permissions;
} Shape;

Shape shapes[MAX_SHAPES];
int num_shapes = 0;

int create_shape(const char *name, const char *data, mode_t permissions) {
    if (num_shapes >= MAX_SHAPES) {
        perror("Max number of shapes reached");
        return -1;
    }

    strcpy(shapes[num_shapes].name, name);
    strncpy(shapes[num_shapes].data, data, SHAPE_SIZE);
    shapes[num_shapes].permissions = permissions;

    num_shapes++;

    return num_shapes - 1;
}

int delete_shape(int shape_index) {
    if (shape_index < 0 || shape_index >= num_shapes) {
        perror("Invalid shape index");
        return -1;
    }

    memmove(&shapes[shape_index], &shapes[shape_index + 1], (num_shapes - shape_index - 1) * sizeof(Shape));

    num_shapes--;

    return num_shapes;
}

int transform_shape(int shape_index, const char *new_name, mode_t new_permissions) {
    if (shape_index < 0 || shape_index >= num_shapes) {
        perror("Invalid shape index");
        return -1;
    }

    strcpy(shapes[shape_index].name, new_name);
    shapes[shape_index].permissions = new_permissions;

    return 0;
}

int read_shape(int shape_index, char *buffer, size_t size) {
    if (shape_index < 0 || shape_index >= num_shapes) {
        perror("Invalid shape index");
        return -1;
    }

    if (size > SHAPE_SIZE) {
        fprintf(stderr, "Buffer too small to read entire shape\n");
        return -1;
    }

    strncpy(buffer, shapes[shape_index].data, size);

    return 0;
}

int main() {
    int i, shape_index;
    char name[20], data[SHAPE_SIZE], buffer[SHAPE_SIZE];
    mode_t permissions = S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH;

    create_shape("triangle", "This is a triangle shape\n", permissions);
    create_shape("square", "This is a square shape\n", permissions);
    create_shape("circle", "This is a circle shape\n", permissions);

    shape_index = create_shape("star", "This is a star shape\n", permissions);

    printf("Created %d shapes\n", num_shapes);

    transform_shape(0, "circle", S_IXUSR | S_IXGRP | S_IXOTH);

    read_shape(2, buffer, SHAPE_SIZE);
    printf("%s", buffer);

    delete_shape(1);
    printf("Deleted square shape\n");

    for (i = 0; i < num_shapes; i++) {
        printf("Shape %d: %s\n", i, shapes[i].name);
    }

    return 0;
}