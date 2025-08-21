//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define RED_TIME 5
#define YELLOW_TIME 2
#define GREEN_TIME 8

#define NORTH 0
#define SOUTH 1
#define EAST 2
#define WEST 3

enum light_color {
  RED,
  YELLOW,
  GREEN
};

typedef struct {
  enum light_color color;
  int time_left;
} light_state;

light_state lights[4] = {
  {RED, RED_TIME},
  {RED, RED_TIME},
  {RED, RED_TIME},
  {RED, RED_TIME}
};

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

void *traffic_light_controller(void *arg) {
  int direction = (int) arg;
  
  while (1) {
    pthread_mutex_lock(&mutex);
    while (lights[direction].color != RED) {
      pthread_cond_wait(&cond, &mutex);
    }
    
    lights[direction].color = YELLOW;
    lights[direction].time_left = YELLOW_TIME;
    
    printf("Light for direction %d turned yellow.\n", direction);
    
    sleep(YELLOW_TIME);
    
    lights[direction].color = GREEN;
    lights[direction].time_left = GREEN_TIME;
    
    printf("Light for direction %d turned green.\n", direction);
    
    sleep(GREEN_TIME);
    
    lights[direction].color = RED;
    lights[direction].time_left = RED_TIME;
    
    printf("Light for direction %d turned red.\n", direction);
    
    pthread_cond_broadcast(&cond);
    pthread_mutex_unlock(&mutex);
  }
  
  return NULL;
}

int main() {
  pthread_t threads[4];
  
  for (int i = 0; i < 4; i++) {
    pthread_create(&threads[i], NULL, traffic_light_controller, (void *) i);
  }
  
  for (int i = 0; i < 4; i++) {
    pthread_join(threads[i], NULL);
  }
  
  return 0;
}