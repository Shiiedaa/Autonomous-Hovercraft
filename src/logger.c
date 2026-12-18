#include <avr/eeprom.h>
#include <stddef.h>
#include <stdint.h>

#include "clock.h"
#include "logger.h"

#define LOGGER_EEPROM_SIZE 1024
#define LOGGER_EMPTY_MARK 0xFF

typedef struct __attribute__((packed))
{
    uint16_t time_10ms;
    uint8_t flags;
    int16_t value_a;
    int16_t value_b;
    uint8_t event;
} log_record_t;

#define LOGGER_RECORD_SIZE ((uint16_t)sizeof(log_record_t))
#define LOGGER_MAX_RECORDS (LOGGER_EEPROM_SIZE / LOGGER_RECORD_SIZE)

static uint16_t next_record_index = 0;

void logger_init(void)
{
    next_record_index = 0;

    while (next_record_index < LOGGER_MAX_RECORDS)
    {
        uint16_t event_address = next_record_index * LOGGER_RECORD_SIZE + offsetof(log_record_t, event);
        if (eeprom_read_byte((const uint8_t *)event_address) == LOGGER_EMPTY_MARK)
            break;
        next_record_index++;
    }

    logger_log_event(LOG_BOOT, 0, 0, 0);
}

void logger_log_event(uint8_t event, int16_t value_a, int16_t value_b, uint8_t flags)
{
    if (next_record_index >= LOGGER_MAX_RECORDS)
        return;

    log_record_t record;
    record.time_10ms = (uint16_t)(get_ms_since_startup() / 10);
    record.flags = flags;
    record.value_a = value_a;
    record.value_b = value_b;
    record.event = event;

    eeprom_update_block(&record, (void *)(next_record_index * LOGGER_RECORD_SIZE), LOGGER_RECORD_SIZE);
    next_record_index++;
}