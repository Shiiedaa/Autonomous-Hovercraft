#ifndef HOVERCRAFT_LOGGER_H
#define HOVERCRAFT_LOGGER_H

#include <stdint.h>

#define LOG_BOOT 1
#define LOG_WALL_STOP 2
#define LOG_SCAN 3
#define LOG_DECISION 4
#define LOG_ADVANCE_END 5
#define LOG_TURN_END 6
#define LOG_BAR_PAUSE 7

void logger_init(void);
void logger_log_event(uint8_t event, int16_t value_a, int16_t value_b, uint8_t flags);

#endif