//Gemma-7B DATASET v1.0 Category: Benchmarking ; Style: portable
#include <stdio.h>
#include <time.h>

void foo()
{
    int i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;
    for (i = 0; i < 100000; i++)
    {
        for (j = 0; j < 100000; j++)
        {
            for (k = 0; k < 100000; k++)
            {
                for (l = 0; l < 100000; l++)
                {
                    for (m = 0; m < 100000; m++)
                    {
                        for (n = 0; n < 100000; n++)
                        {
                            for (o = 0; o < 100000; o++)
                            {
                                for (p = 0; p < 100000; p++)
                                {
                                    for (q = 0; q < 100000; q++)
                                    {
                                        for (r = 0; r < 100000; r++)
                                        {
                                            for (s = 0; s < 100000; s++)
                                            {
                                                for (t = 0; t < 100000; t++)
                                                {
                                                    for (u = 0; u < 100000; u++)
                                                    {
                                                        for (v = 0; v < 100000; v++)
                                                        {
                                                            for (w = 0; w < 100000; w++)
                                                            {
                                                                for (x = 0; x < 100000; x++)
                                                                {
                                                                    for (y = 0; y < 100000; y++)
                                                                    {
                                                                        for (z = 0; z < 100000; z++)
                                                                        {
                                                                            printf("Hello, world!\n");
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

int main()
{
    clock_t start, end;
    start = clock();
    foo();
    end = clock();
    printf("Time taken: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);
    return 0;
}