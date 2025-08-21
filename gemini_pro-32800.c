//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: ultraprecise
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define MAX_THROTTLE_PERCENTAGE 100
#define MAX_ROLL_PITCH_DEGREES 45
#define MAX_YAW_DEGREES 180

typedef struct {
  int8_t throttle_percentage;
  int8_t roll_degrees;
  int8_t pitch_degrees;
  int8_t yaw_degrees;
} ControlInputs;

typedef struct {
  int16_t left_motor_speed;
  int16_t right_motor_speed;
  int16_t tail_motor_speed;
} MotorOutputs;

ControlInputs get_control_inputs(uint8_t left_stick_y, uint8_t right_stick_x, uint8_t right_stick_y) {
  ControlInputs control_inputs;

  control_inputs.throttle_percentage = (int8_t)(MAX_THROTTLE_PERCENTAGE * (127 - left_stick_y) / 127);
  control_inputs.roll_degrees = (int8_t)(MAX_ROLL_PITCH_DEGREES * (right_stick_x - 127) / 127);
  control_inputs.pitch_degrees = (int8_t)(MAX_ROLL_PITCH_DEGREES * (127 - right_stick_y) / 127);
  control_inputs.yaw_degrees = (int8_t)(MAX_YAW_DEGREES * (127 - right_stick_x) / 127);

  return control_inputs;
}

MotorOutputs calculate_motor_outputs(ControlInputs control_inputs) {
  MotorOutputs motor_outputs;

  motor_outputs.left_motor_speed = (int16_t)(1000 + (control_inputs.throttle_percentage + control_inputs.roll_degrees) * 50);
  motor_outputs.right_motor_speed = (int16_t)(1000 + (control_inputs.throttle_percentage - control_inputs.roll_degrees) * 50);
  motor_outputs.tail_motor_speed = (int16_t)(1000 + control_inputs.yaw_degrees * 25);

  return motor_outputs;
}

void send_motor_outputs(MotorOutputs motor_outputs) {
  // Send the motor outputs to the drone's motors.
  printf("Left motor speed: %d\n", motor_outputs.left_motor_speed);
  printf("Right motor speed: %d\n", motor_outputs.right_motor_speed);
  printf("Tail motor speed: %d\n", motor_outputs.tail_motor_speed);
}

int main() {
  while (1) {
    uint8_t left_stick_y = 127;  // 0 -> 255, center is 127
    uint8_t right_stick_x = 127;  // 0 -> 255, center is 127
    uint8_t right_stick_y = 127;  // 0 -> 255, center is 127

    ControlInputs control_inputs = get_control_inputs(left_stick_y, right_stick_x, right_stick_y);
    MotorOutputs motor_outputs = calculate_motor_outputs(control_inputs);
    send_motor_outputs(motor_outputs);
  }

  return 0;
}