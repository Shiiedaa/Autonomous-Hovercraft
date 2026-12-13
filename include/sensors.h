#ifndef HOVERCRAFT_SENSORS_H
#define HOVERCRAFT_SENSORS_H

#include <stdbool.h>

bool bar_detected(void);
void ir_adc_setup(void);
float read_ir_distance(void);

#endif