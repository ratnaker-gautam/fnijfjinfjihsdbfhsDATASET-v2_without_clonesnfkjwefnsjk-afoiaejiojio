//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: peaceful
#include <stdio.h>
#include <math.h>

int main() {
    // 1. Tranquil Triangle
    int a = 3, b = 4, c = 5;
    float s = (a + b + c) / 2.0;
    float area = sqrt(s * (s - a) * (s - b) * (s - c));
    printf("The serene triangle has an area of %.2f\n", area);

    // 2. Enchanting Ellipse
    float majorAxis = 10.0, minorAxis = 5.0;
    float circumference = 2 * M_PI * (sqrt(((majorAxis * majorAxis) + (minorAxis * minorAxis)) / 2));
    printf("The ethereal ellipse has a circumference of %.2f\n", circumference);

    // 3. Harmonious Hyperbola
    int vertices = 4, semiMajorAxis = 6, semiMinorAxis = 3;
    float eccentricity = sqrt((1 + (semiMajorAxis * semiMajorAxis) / (semiMinorAxis * semiMinorAxis)));
    printf("The harmonious hyperbola has an eccentricity of %.2f\n", eccentricity);

    // 4. Soothing Sinusoid
    float amplitude = 2.0, frequency = 1.0, phaseShift = M_PI / 4;
    int time = 10;
    printf("A moment of serenity with the soothing sinusoid:\n");
    for (int i = 0; i <= time; i++) {
        float y = amplitude * sin(2 * M_PI * frequency * i + phaseShift);
        printf("At time %d, the serene wave flows to %.2f\n", i, y);
    }

    // 5. Tranquil Trigonometric Identities
    float angle = 30.0;
    printf("Peaceful trigonometric identities:\n");
    printf("sin(%f)^2 + cos(%f)^2 = 1: %.2f\n", angle, angle, (sin(angle * M_PI / 180) * sin(angle * M_PI / 180) + cos(angle * M_PI / 180) * cos(angle * M_PI / 180)));
    printf("tan(%f) = sin(%f) / cos(%f): %.2f\n", angle, angle, angle, (sin(angle * M_PI / 180) / cos(angle * M_PI / 180)));

    // 6. Melodious Matrix Multiplications
    int matrix1[2][2] = {{1, 2}, {3, 4}}, matrix2[2][2] = {{5, 6}, {7, 8}};
    printf("Serene matrix multiplication:\n");
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            int element = 0;
            for (int k = 0; k < 2; k++) {
                element += matrix1[i][k] * matrix2[k][j];
            }
            printf("%d ", element);
        }
        printf("\n");
    }

    // 7. Calming Calculus
    float x = 2.0, y = 3.0;
    printf("A moment of peace with calculus:\n");
    printf("The derivative of x^2 + y^2 = 5 at (2, 3): %.2f\n", (2 * x + 2 * y));
    printf("The integral of sin(x) from 0 to pi/2: %.2f\n", (-cos(M_PI / 2) + 1));

    // 8. Tranquil Transformations
    float translationX = 5.0, translationY = 3.0, rotationAngle = M_PI / 6;
    printf("A serene transformation:\n");
    printf("Translate point (2, 3) by (5, 3) and rotate it by pi/6 radians: (%.2f, %.2f)\n",
           (2 * cos(rotationAngle) - 3 * sin(rotationAngle) + translationX),
           (2 * sin(rotationAngle) + 3 * cos(rotationAngle) + translationY));

    printf("May these serene mathematical exercises bring you peace and tranquility.\n");
    return 0;
}