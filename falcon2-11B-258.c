//Falcon2-11B DATASET v1.0 Category: Fractal Generation ; Style: post-apocalyptic
#include <stdio.h>
#include <math.h>

int main() {
    int n = 1000; // number of iterations
    int width = 1200; // width of the output image
    int height = 900; // height of the output image

    double scale = 1.0 / (double)width;

    FILE *outfile = fopen("fractal.ppm", "w");
    if (outfile == NULL) {
        printf("Error opening output file\n");
        return 1;
    }

    // Write header information to the output file
    fprintf(outfile, "P6 %d %d 255\n", width, height);

    // Initialize the background color
    fprintf(outfile, "255 255 255\n");

    // Iterate through each pixel in the output image
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Calculate the position of the new circle
            double cx = (x + 0.5) * scale;
            double cy = (y + 0.5) * scale;

            // Calculate the radius of the new circle
            double r = 0.5 * scale;

            // Iterate through each existing circle
            for (int i = 0; i < n; i++) {
                // Calculate the position and radius of the existing circles
                double cx0 = (i + 0.5) * scale;
                double cy0 = 0;
                double r0 = 0.5 * scale;

                // Calculate the distances between the new circle and the existing circles
                double dx = cx - cx0;
                double dy = cy - cy0;
                double d = sqrt(dx * dx + dy * dy);

                // If the distances are less than the sum of the radii, add the new circle to the list of circles
                if (d < r0 + r) {
                    fprintf(outfile, "255 255 255\n");
                } else {
                    fprintf(outfile, "0 0 0\n");
                }
            }
        }
    }

    // Close the output file
    fclose(outfile);

    printf("Fractal generated successfully!\n");

    return 0;
}