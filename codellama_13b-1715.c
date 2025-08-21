//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_POINTS 1000
#define MIN_X 0
#define MAX_X 10
#define MIN_Y 0
#define MAX_Y 10
#define MIN_Z 0
#define MAX_Z 10

int main() {
    srand(time(NULL));

    int x, y, z;
    float points[NUM_POINTS][3];

    for (int i = 0; i < NUM_POINTS; i++) {
        x = rand() % (MAX_X - MIN_X + 1) + MIN_X;
        y = rand() % (MAX_Y - MIN_Y + 1) + MIN_Y;
        z = rand() % (MAX_Z - MIN_Z + 1) + MIN_Z;

        points[i][0] = x;
        points[i][1] = y;
        points[i][2] = z;
    }

    float mean_x = 0, mean_y = 0, mean_z = 0;
    for (int i = 0; i < NUM_POINTS; i++) {
        mean_x += points[i][0];
        mean_y += points[i][1];
        mean_z += points[i][2];
    }
    mean_x /= NUM_POINTS;
    mean_y /= NUM_POINTS;
    mean_z /= NUM_POINTS;

    float var_x = 0, var_y = 0, var_z = 0;
    for (int i = 0; i < NUM_POINTS; i++) {
        var_x += (points[i][0] - mean_x) * (points[i][0] - mean_x);
        var_y += (points[i][1] - mean_y) * (points[i][1] - mean_y);
        var_z += (points[i][2] - mean_z) * (points[i][2] - mean_z);
    }
    var_x /= NUM_POINTS;
    var_y /= NUM_POINTS;
    var_z /= NUM_POINTS;

    float cov_xy = 0, cov_xz = 0, cov_yz = 0;
    for (int i = 0; i < NUM_POINTS; i++) {
        cov_xy += (points[i][0] - mean_x) * (points[i][1] - mean_y);
        cov_xz += (points[i][0] - mean_x) * (points[i][2] - mean_z);
        cov_yz += (points[i][1] - mean_y) * (points[i][2] - mean_z);
    }
    cov_xy /= NUM_POINTS;
    cov_xz /= NUM_POINTS;
    cov_yz /= NUM_POINTS;

    float det = var_x * var_y * var_z - cov_xy * cov_xy - cov_xz * cov_xz - cov_yz * cov_yz;
    float inv_det = 1 / det;

    float A[3][3] = {{var_y * var_z - cov_yz * cov_yz, cov_yz * cov_xy - cov_xz * var_y, cov_xy * cov_xz - var_x * var_y},
                     {cov_xy * cov_yz - var_x * var_z, var_x * var_z - cov_xz * cov_xz, cov_xz * cov_xy - var_x * var_y},
                     {cov_xz * cov_xy - var_x * var_y, cov_xy * cov_xz - var_x * var_z, var_x * var_y - cov_xy * cov_xy}};

    float x_coords[NUM_POINTS], y_coords[NUM_POINTS], z_coords[NUM_POINTS];
    for (int i = 0; i < NUM_POINTS; i++) {
        x_coords[i] = rand() % (MAX_X - MIN_X + 1) + MIN_X;
        y_coords[i] = rand() % (MAX_Y - MIN_Y + 1) + MIN_Y;
        z_coords[i] = rand() % (MAX_Z - MIN_Z + 1) + MIN_Z;
    }

    for (int i = 0; i < NUM_POINTS; i++) {
        float point[3] = {x_coords[i], y_coords[i], z_coords[i]};
        float result[3] = {0, 0, 0};
        for (int j = 0; j < 3; j++) {
            for (int k = 0; k < 3; k++) {
                result[j] += A[j][k] * point[k];
            }
        }
        printf("%.3f, %.3f, %.3f\n", result[0], result[1], result[2]);
    }

    return 0;
}