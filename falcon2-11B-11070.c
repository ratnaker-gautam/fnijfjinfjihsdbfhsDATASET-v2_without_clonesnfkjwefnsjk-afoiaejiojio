//Falcon2-11B DATASET v1.0 Category: Color Code Converter ; Style: Sherlock Holmes
#include <stdio.h>

/* Function to convert color codes to RGB values */
void convertColor(int code) {
    /* If the input code is 0, return 0, 0, 0 */
    if (code == 0) {
        printf("The color is black (0, 0, 0)\n");
        return;
    }
    
    /* If the input code is 1, return 255, 0, 0 */
    if (code == 1) {
        printf("The color is red (255, 0, 0)\n");
        return;
    }
    
    /* If the input code is 2, return 0, 255, 0 */
    if (code == 2) {
        printf("The color is green (0, 255, 0)\n");
        return;
    }
    
    /* If the input code is 3, return 0, 0, 255 */
    if (code == 3) {
        printf("The color is blue (0, 0, 255)\n");
        return;
    }
    
    /* If the input code is 4, return 255, 255, 0 */
    if (code == 4) {
        printf("The color is yellow (255, 255, 0)\n");
        return;
    }
    
    /* If the input code is 5, return 255, 0, 255 */
    if (code == 5) {
        printf("The color is magenta (255, 0, 255)\n");
        return;
    }
    
    /* If the input code is 6, return 0, 255, 255 */
    if (code == 6) {
        printf("The color is cyan (0, 255, 255)\n");
        return;
    }
    
    /* If the input code is 7, return 255, 255, 255 */
    if (code == 7) {
        printf("The color is white (255, 255, 255)\n");
        return;
    }
    
    /* If none of the above conditions are met, return 0, 0, 0 */
    printf("Invalid color code\n");
}

/* Main function */
int main() {
    /* Test the convertColor function with different color codes */
    convertColor(0);
    convertColor(1);
    convertColor(2);
    convertColor(3);
    convertColor(4);
    convertColor(5);
    convertColor(6);
    convertColor(7);
    convertColor(8);
    convertColor(9);
    return 0;
}