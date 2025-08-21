//MISTRAL-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Dennis Ritchie
#define MAX_CARS 50
#define MAX_ROADS 4
#define LENGTH 10
#define WIDTH 5

typedef struct {
    int id;
    int x, y;
    int direction;
} Car;

typedef struct {
    int cars[MAX_CARS];
    int num_cars;
} Road;

Road roads[MAX_ROADS];
Car cars[MAX_CARS];

void simulate_step();
void print_cars();

int main() {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        roads[i].num_cars = 0;
    }

    for (i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].x = i % WIDTH;
        cars[i].y = i / WIDTH;
        cars[i].direction = 0;
        add_car_to_road(i, 0);
    }

    for (int step = 0; step < 100; step++) {
        simulate_step();
        print_cars();
        sleep(1);
    }

    return 0;
}

void simulate_step() {
    int i, j, k;
    for (i = 0; i < MAX_CARS; i++) {
        if (cars[i].x > 0 && cars[i].direction == 0) {
            cars[i].x--;
            cars[i].y++;
            if (roads[cars[i].y].num_cars < MAX_CARS) {
                add_car_to_road(i, cars[i].y);
                remove_car_from_road(i, cars[i].y - 1);
                cars[i].direction = 1;
            }
        } else if (cars[i].x < WIDTH - 1 && cars[i].direction == 1) {
            cars[i].x++;
            cars[i].y--;
            if (roads[cars[i].y].num_cars < MAX_CARS) {
                add_car_to_road(i, cars[i].y);
                remove_car_from_road(i, cars[i].y + 1);
                cars[i].direction = 0;
            }
        }
    }
}

void print_cars() {
    int i, j;
    for (i = 0; i < MAX_ROADS; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (roads[i].num_cars > j) {
                printf("%d ", cars[roads[i].cars[j]].id);
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

void add_car_to_road(int car_index, int road_index) {
    roads[road_index].cars[roads[road_index].num_cars] = car_index;
    roads[road_index].num_cars++;
}

void remove_car_from_road(int car_index, int road_index) {
    int i;
    for (i = car_index; i < roads[road_index].num_cars - 1; i--) {
        roads[road_index].cars[i] = roads[road_index].cars[i + 1];
    }
    roads[road_index].num_cars--;
}