#ifndef HOVERCRAFT_CONFIG_H
#define HOVERCRAFT_CONFIG_H

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>

// Pin assignments
#define SERVO_SIGNAL_PIN PB1
#define THRUST_FAN_SIGNAL_PIN PD4
#define LIFT_FAN_SIGNAL_PIN PD7
#define DEBUG_LED_PIN PB5
#define ULTRASONIC_TRIGGER_PIN PB3
#define ULTRASONIC_ECHO_PIN PD2
#define IR_ADC_CHANNEL 0

// Maze dimensions CM
#define MAZE_WIDTH 61.0f
#define FRONT_WALL_STOP_DISTANCE 60.0f
#define BLOCKED_DISTANCE 15.0f
#define WALL_CLEARANCE 10.0f

// Fan settings PER
#define THRUST_FAN_STRAIGHT_DUTY 100
#define THRUST_FAN_TURN_DUTY 65
#define THRUST_FAN_SCAN_DUTY 0
#define LIFT_FAN_DUTY 100

// Servo positions DEG
#define SERVO_FULL_LEFT_ANGLE 0
#define SERVO_CENTER_ANGLE 90
#define SERVO_FULL_RIGHT_ANGLE 180
#define SERVO_LEFT_SCAN_ANGLE 20
#define SERVO_RIGHT_SCAN_ANGLE 160

// Timing MS
#define SCAN_WAIT_BEFORE_READING_TIME 600
#define SENSOR_CHECK_INTERVAL 60

// IR settings
#define IR_MAX_CM 80.0f
#define IR_SAMPLES 10

// Servo pulse widths MS
#define SERVO_CENTER_PULSE 1500
#define SERVO_MAX_OFFSET 400

// PID constants for yaw control
#define PID_YAW_KP 3.0f
#define PID_YAW_KI 0.1f
#define PID_YAW_KD 0.8f
#define PID_YAW_I_LIMIT 30.0f
#define DERIVATIVE_SMOOTHING_FACTOR 0.7f

// Up-bar (finish marker) detection with the ultrasonic sensor
#define BAR_CLEARANCE 25.0f
#define BAR_ACCEPTANCE_THRESHOLD 2
#define BAR_PAUSE_TIME 5000UL      // time fully stopped under the bar
#define BAR_LIFT_SPINUP_TIME 500UL // lift only, before thrust comes back
#define BAR_REARM_CLEAR_COUNT 3    // clear readings in a row before looking for the next bar

// Front wall check (the IR turns with the servo, so only trust it near centre)
#define FRONT_READING_MAX_SERVO_OFFSET 150 // us from centre (10 us = 1 deg, so ~15 deg)
#define FRONT_READING_MAX_SKIP_TIME 400UL  // ms; if the servo stays off-centre this long, read anyway
#define WALL_CONFIRM_COUNT 2               // readings in a row needed to accept a wall

// Turning settings
#define INTERSECTION_TURN_ANGLE 60.0f
#define GIVE_UP_TIME 3000UL

#define MPU_I2C_ADDRESS 0x68
#define GYRO_NOISE_THRESHOLD 0.05f
#define ECHO_TIMEOUT_US 30000L

#endif