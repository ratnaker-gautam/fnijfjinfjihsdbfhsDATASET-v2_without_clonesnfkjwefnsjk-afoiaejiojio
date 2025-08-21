//Code Llama-13B DATASET v1.0 Category: Smart home light control ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

// Define constants
#define MAX_LIGHTS 10
#define MIN_BRIGHTNESS 0
#define MAX_BRIGHTNESS 100

// Define structure for light bulb
typedef struct {
  int id;
  int brightness;
} LightBulb;

// Define structure for light group
typedef struct {
  int id;
  int num_lights;
  LightBulb lights[MAX_LIGHTS];
} LightGroup;

// Define structure for smart home
typedef struct {
  int num_groups;
  LightGroup groups[MAX_LIGHTS];
} SmartHome;

// Initialize smart home
SmartHome smart_home = {
  .num_groups = 0,
  .groups = {
    {
      .id = 1,
      .num_lights = 2,
      .lights = {
        {
          .id = 1,
          .brightness = MIN_BRIGHTNESS,
        },
        {
          .id = 2,
          .brightness = MIN_BRIGHTNESS,
        },
      },
    },
    {
      .id = 2,
      .num_lights = 3,
      .lights = {
        {
          .id = 3,
          .brightness = MIN_BRIGHTNESS,
        },
        {
          .id = 4,
          .brightness = MIN_BRIGHTNESS,
        },
        {
          .id = 5,
          .brightness = MIN_BRIGHTNESS,
        },
      },
    },
  },
};

// Define functions
void init_smart_home(SmartHome *smart_home) {
  for (int i = 0; i < smart_home->num_groups; i++) {
    for (int j = 0; j < smart_home->groups[i].num_lights; j++) {
      smart_home->groups[i].lights[j].brightness = MIN_BRIGHTNESS;
    }
  }
}

void turn_on_light(SmartHome *smart_home, int group_id, int light_id) {
  for (int i = 0; i < smart_home->num_groups; i++) {
    if (smart_home->groups[i].id == group_id) {
      for (int j = 0; j < smart_home->groups[i].num_lights; j++) {
        if (smart_home->groups[i].lights[j].id == light_id) {
          smart_home->groups[i].lights[j].brightness = MAX_BRIGHTNESS;
        }
      }
    }
  }
}

void turn_off_light(SmartHome *smart_home, int group_id, int light_id) {
  for (int i = 0; i < smart_home->num_groups; i++) {
    if (smart_home->groups[i].id == group_id) {
      for (int j = 0; j < smart_home->groups[i].num_lights; j++) {
        if (smart_home->groups[i].lights[j].id == light_id) {
          smart_home->groups[i].lights[j].brightness = MIN_BRIGHTNESS;
        }
      }
    }
  }
}

void turn_on_group(SmartHome *smart_home, int group_id) {
  for (int i = 0; i < smart_home->num_groups; i++) {
    if (smart_home->groups[i].id == group_id) {
      for (int j = 0; j < smart_home->groups[i].num_lights; j++) {
        smart_home->groups[i].lights[j].brightness = MAX_BRIGHTNESS;
      }
    }
  }
}

void turn_off_group(SmartHome *smart_home, int group_id) {
  for (int i = 0; i < smart_home->num_groups; i++) {
    if (smart_home->groups[i].id == group_id) {
      for (int j = 0; j < smart_home->groups[i].num_lights; j++) {
        smart_home->groups[i].lights[j].brightness = MIN_BRIGHTNESS;
      }
    }
  }
}

void change_brightness(SmartHome *smart_home, int group_id, int light_id, int brightness) {
  for (int i = 0; i < smart_home->num_groups; i++) {
    if (smart_home->groups[i].id == group_id) {
      for (int j = 0; j < smart_home->groups[i].num_lights; j++) {
        if (smart_home->groups[i].lights[j].id == light_id) {
          smart_home->groups[i].lights[j].brightness = brightness;
        }
      }
    }
  }
}

int main(void) {
  init_smart_home(&smart_home);

  turn_on_light(&smart_home, 1, 1);
  turn_off_light(&smart_home, 1, 2);
  turn_on_group(&smart_home, 2);
  turn_off_group(&smart_home, 1);
  change_brightness(&smart_home, 2, 3, 50);

  return 0;
}