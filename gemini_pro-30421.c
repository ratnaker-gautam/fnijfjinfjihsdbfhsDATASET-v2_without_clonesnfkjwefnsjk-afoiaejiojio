//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VEHICLES 100
#define MAX_ROAD_SEGMENTS 100
#define MAX_SPEED 100
#define MIN_SPEED 10

typedef struct {
  int id;
  int speed;
  int position;
  int destination;
} Vehicle;

typedef struct {
  int id;
  int length;
  int num_vehicles;
  Vehicle vehicles[MAX_VEHICLES];
} RoadSegment;

// Create a new vehicle
Vehicle create_vehicle(int id, int speed, int position, int destination) {
  Vehicle vehicle;
  vehicle.id = id;
  vehicle.speed = speed;
  vehicle.position = position;
  vehicle.destination = destination;
  return vehicle;
}

// Create a new road segment
RoadSegment create_road_segment(int id, int length) {
  RoadSegment road_segment;
  road_segment.id = id;
  road_segment.length = length;
  road_segment.num_vehicles = 0;
  return road_segment;
}

// Add a vehicle to a road segment
void add_vehicle_to_road_segment(RoadSegment *road_segment, Vehicle vehicle) {
  road_segment->vehicles[road_segment->num_vehicles] = vehicle;
  road_segment->num_vehicles++;
}

// Update the position of a vehicle
void update_vehicle_position(Vehicle *vehicle) {
  vehicle->position += vehicle->speed;
}

// Check if a vehicle has reached its destination
int has_vehicle_reached_destination(Vehicle vehicle) {
  return vehicle.position >= vehicle.destination;
}

// Remove a vehicle from a road segment
void remove_vehicle_from_road_segment(RoadSegment *road_segment, Vehicle vehicle) {
  int i;
  for (i = 0; i < road_segment->num_vehicles; i++) {
    if (road_segment->vehicles[i].id == vehicle.id) {
      road_segment->vehicles[i] = road_segment->vehicles[road_segment->num_vehicles - 1];
      road_segment->num_vehicles--;
      break;
    }
  }
}

// Simulate traffic flow
void simulate_traffic_flow(RoadSegment *road_segments, int num_road_segments, int num_vehicles) {
  int i, j;

  // Create vehicles
  Vehicle vehicles[num_vehicles];
  for (i = 0; i < num_vehicles; i++) {
    vehicles[i] = create_vehicle(i, rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED, 0, rand() % 100);
  }

  // Add vehicles to road segments
  for (i = 0; i < num_vehicles; i++) {
    add_vehicle_to_road_segment(&road_segments[vehicles[i].position / 10], vehicles[i]);
  }

  // Simulate traffic flow
  while (1) {
    // Update the position of each vehicle
    for (i = 0; i < num_vehicles; i++) {
      update_vehicle_position(&vehicles[i]);
    }

    // Check if any vehicles have reached their destination
    for (i = 0; i < num_vehicles; i++) {
      if (has_vehicle_reached_destination(vehicles[i])) {
        remove_vehicle_from_road_segment(&road_segments[vehicles[i].position / 10], vehicles[i]);
      }
    }

    // Print the state of the traffic flow
    for (i = 0; i < num_road_segments; i++) {
      printf("Road segment %d: ", road_segments[i].id);
      for (j = 0; j < road_segments[i].num_vehicles; j++) {
        printf("Vehicle %d, speed: %d, position: %d, destination: %d\n", road_segments[i].vehicles[j].id, road_segments[i].vehicles[j].speed, road_segments[i].vehicles[j].position, road_segments[i].vehicles[j].destination);
      }
    }
  }
}

int main() {
  // Create road segments
  RoadSegment road_segments[MAX_ROAD_SEGMENTS];
  for (int i = 0; i < MAX_ROAD_SEGMENTS; i++) {
    road_segments[i] = create_road_segment(i, 100);
  }

  // Simulate traffic flow
  simulate_traffic_flow(road_segments, MAX_ROAD_SEGMENTS, MAX_VEHICLES);

  return 0;
}