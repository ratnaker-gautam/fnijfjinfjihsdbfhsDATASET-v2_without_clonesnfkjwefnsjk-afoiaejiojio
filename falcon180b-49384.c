//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_POINTS 5

struct point {
    double lat;
    double lon;
    char* name;
};

void print_point(struct point* p) {
    printf("%.4f, %.4f - %s\n", p->lat, p->lon, p->name);
}

int main() {
    srand(time(NULL));

    struct point points[NUM_POINTS];

    for (int i = 0; i < NUM_POINTS; i++) {
        points[i].lat = rand() % 90 + 1;
        points[i].lon = rand() % 180 + 1;
        points[i].name = malloc(10 * sizeof(char));
        sprintf(points[i].name, "Point %d", i + 1);
    }

    int choice;
    do {
        printf("Cyberpunk GPS Navigation System\n");
        printf("1. View points of interest\n");
        printf("2. Navigate to a point\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                for (int i = 0; i < NUM_POINTS; i++) {
                    print_point(&points[i]);
                }
                break;
            case 2:
                int target_index;
                printf("Enter the number of the point you want to navigate to: ");
                scanf("%d", &target_index);

                double distance = hypot(points[target_index - 1].lat - points[0].lat,
                                         points[target_index - 1].lon - points[0].lon);

                printf("You are %.4f units away from Point %d.\n", distance, target_index);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}