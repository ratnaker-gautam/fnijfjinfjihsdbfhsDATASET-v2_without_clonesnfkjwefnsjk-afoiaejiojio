//Falcon2-11B DATASET v1.0 Category: Math exercise ; Style: medieval
#include <stdio.h>
#include <math.h>

int main() {
    int a = 10;
    int b = 5;
    float c = 2.5;
    float d = 3.75;
    float e = 4.0;
    float f = 6.25;
    float g = 7.5;
    float h = 8.75;
    float i = 9.0;
    float j = 10.25;
    float k = 11.5;
    float l = 12.75;
    float m = 14.0;
    float n = 15.25;
    float o = 16.5;
    float p = 17.75;
    float q = 19.0;
    float r = 20.25;
    float s = 21.5;
    float t = 22.75;
    float u = 24.0;
    float v = 25.25;
    float w = 26.5;
    float x = 27.75;
    float y = 29.0;
    float z = 30.25;
    
    int sum = 0;
    int square = 0;
    int cube = 0;
    int fourth = 0;
    
    for (int i = 1; i <= 10; i++) {
        sum += a;
        square += b;
        cube += c;
        fourth += d;
        sum += e;
        square += f;
        cube += g;
        fourth += h;
        sum += i;
        square += j;
        cube += k;
        fourth += l;
        sum += m;
        square += n;
        cube += o;
        fourth += p;
        sum += q;
        square += r;
        cube += s;
        fourth += t;
        sum += u;
        square += v;
        cube += w;
        fourth += x;
        sum += y;
        square += z;
    }
    
    printf("The sum of the numbers from 1 to 10 is: %d\n", sum);
    printf("The sum of the squares of the numbers from 1 to 10 is: %d\n", square);
    printf("The sum of the cubes of the numbers from 1 to 10 is: %d\n", cube);
    printf("The sum of the fourth powers of the numbers from 1 to 10 is: %d\n", fourth);
}