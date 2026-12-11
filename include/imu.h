#ifndef HOVERCRAFT_IMU_H
#define HOVERCRAFT_IMU_H

extern float yaw_angle;

void initialize_i2c_at_100kHz(void);
void configure_mpu_for_gyro(void);
void calculate_gyro_z_offset(void);
void update_yaw_angle_from_gyro(void);
void reset_yaw_angle(void);

#endif