//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: romantic
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y;
} Point;

Point midPoint(Point p1, Point p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;

    Point result;
    result.x = (dx + dy / 2) / 2;
    result.y = (dx / 2 + dy) / 2;

    return result;
}

double distance(Point p1, Point p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;

    return sqrt(dx * dx + dy * dy);
}

void drawCircle(Point center, double radius) {
    for (int i = 0; i < 360; ++i) {
        double angle = i * PI / 180;
        double x = center.x + radius * cos(angle);
        double y = center.y + radius * sin(angle);

        printf("(*),");
        printf(" %f, %f\n", x, y);
    }
}

int main() {
    Point MrDarcy = {10.0, 10.0};
    Point Elizabeth = {20.0, 20.0};

    double distanceBetweenHearts = distance(MrDarcy, Elizabeth);

    if (distanceBetweenHearts < 5.0) {
        Point midPointBetweenHearts = midPoint(MrDarcy, Elizabeth);

        printf("\nMr. Darcy: My dearest Elizabeth,\n");
        printf("         My heart beats only for you.\n");
        printf("         I have traveled far,\n");
        printf("         But my journey is now complete.\n");
        printf("         Behold, the center of my universe!\n");

        drawCircle(midPointBetweenHearts, 1.5);
        printf("\nElizabeth: My dear Mr. Darcy,\n");
        printf("          Your words bring me great joy.\n");
        printf("          I have long admired your noble character,\n");
        printf("          And now I see that my heart belongs to you.\n");
    } else {
        printf("Mr. Darcy: My dear Elizabeth,\n");
        printf("         My heart yearns for you,\n");
        printf("         But the distance between us is great.\n");
        printf("         I shall endeavor to bridge the gap,\n");
        printf("         And bring us closer together.\n");

        Point newMrDarcy = {Elizabeth.x, MrDarcy.y};
        MrDarcy = Elizabeth;
        Elizabeth = newMrDarcy;

        printf("\nAnd so they danced around the room,\n");
        printf("   Their hearts drawing ever closer,\n");
        printf("   Until they were once more united.\n");

        drawCircle(MrDarcy, 2.0);
        drawCircle(Elizabeth, 2.0);
    }

    return 0;
}