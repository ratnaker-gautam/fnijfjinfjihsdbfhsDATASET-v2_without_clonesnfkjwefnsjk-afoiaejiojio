//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Shannon's entropy function
double entropy(double p) {
    if (p == 0 || p == 1) {
        return 0;
    } else {
        return -p * log2(p) - (1 - p) * log2(1 - p);
    }
}

// Shannon's mutual information function
double mutual_information(double p_xy, double p_x, double p_y) {
    if (p_xy == 0) {
        return 0;
    } else {
        return p_xy * log2(p_xy / (p_x * p_y));
    }
}

int main() {
    // Let's say we have two random variables, X and Y, with the following joint probability distribution:
    
    double p_xy[2][2] = {
        {0.25, 0.25},
        {0.25, 0.25}
    };
    
    // We can calculate the marginal probability distributions of X and Y:
    
    double p_x[2] = {0.5, 0.5};
    double p_y[2] = {0.5, 0.5};
    
    // We can now calculate the entropy of X and Y:
    
    double h_x = entropy(p_x[0]);
    double h_y = entropy(p_y[0]);
    
    // We can also calculate the mutual information between X and Y:
    
    double i_xy = mutual_information(p_xy[0][0], p_x[0], p_y[0]);
    
    // Let's say we make the random variable X dependent on Y
    p_xy[0][0]=0.45;
    p_xy[0][1]=0.1;
    p_xy[1][0]=0.45;
    p_xy[1][1]=0.1;
    
    //We recalculate the new X and Y distributions
    
    p_x[0]=p_xy[0][0]+p_xy[0][1];
    p_x[1]=p_xy[1][0]+p_xy[1][1];
    
    p_y[0]=p_xy[0][0]+p_xy[1][0];
    p_y[1]=p_xy[0][1]+p_xy[1][1];
    
    //We recalculate the new entropy and mutual information
    
    h_x=entropy(p_x[0]);
    h_y=entropy(p_y[0]);
    
    i_xy=mutual_information(p_xy[0][0], p_x[0], p_y[0]);
    
    // Print the results
    printf("Entropy of X: %.4f\n", h_x);
    printf("Entropy of Y: %.4f\n", h_y);
    printf("Mutual information between X and Y: %.4f\n", i_xy);
    
    return 0;
}