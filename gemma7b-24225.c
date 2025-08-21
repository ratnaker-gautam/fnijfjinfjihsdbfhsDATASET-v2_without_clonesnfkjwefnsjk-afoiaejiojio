//Gemma-7B DATASET v1.0 Category: Fractal Generation ; Style: decentralized
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

int main()
{
    int x, y, i, j, max_iter = 255;
    double zx, zy, cr, cy, r, g, b, hue, sat, val;
    FILE *fp;

    fp = fopen("fractal.txt", "w");
    fprintf(fp, "Generation Parameters:\n");
    fprintf(fp, "Maximum Iterations: %d\n", max_iter);
    fprintf(fp, "Color Palette:\n");
    fprintf(fp, "Red: %lf\n", r);
    fprintf(fp, "Green: %lf\n", g);
    fprintf(fp, "Blue: %lf\n", b);
    fprintf(fp, "Hue: %lf\n", hue);
    fprintf(fp, "Saturation: %lf\n", sat);
    fprintf(fp, "Value: %lf\n", val);

    for (x = 0; x < 1024; x++)
    {
        for (y = 0; y < 1024; y++)
        {
            zx = (x - 512.0) / 1024.0;
            zy = (y - 512.0) / 1024.0;
            cr = zx * max_iter;
            cy = zy * max_iter;
            for (i = 0; i < max_iter; i++)
            {
                r = (sin(cr) + sin(cy)) / 2.0 + 0.5;
                g = (sin(cr) - sin(cy)) / 2.0 + 0.5;
                b = (sin(cr) * sin(cy)) / 2.0 + 0.5;
                hue = fmod(sin(cr) * 6.0, 360.0);
                sat = sin(cy) * 2.0 + 50.0;
                val = 255.0 - i * 2.0;
                fprintf(fp, "%d, %d, %d, %f, %f, %f, %f\n", x, y, i, r, g, b, val);
                if (r > 1.0 || g > 1.0 || b > 1.0)
                    break;
                cr += 0.01;
                cy += 0.01;
            }
        }
    }

    fclose(fp);

    return 0;
}