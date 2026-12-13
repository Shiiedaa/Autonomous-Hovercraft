#include <util/delay.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#include "hovercraft_settings.h"
#include "sensors.h"

bool bar_detected(void)
{
    static uint8_t hit_count = 0;
    static uint8_t clear_count = 0;
    static bool armed = true;

    float d = bar_distance();
    bool bar_seen = (d > 0 && d <= BAR_CLEARANCE);

    // After a detection we stay disarmed until we've actually left the bar,
    // otherwise we'd re-detect the same bar right after resuming.
    if (!armed)
    {
        if (bar_seen)
        {
            clear_count = 0;
        }
        else
        {
            clear_count++;
            if (clear_count >= BAR_REARM_CLEAR_COUNT)
            {
                armed = true;
                clear_count = 0;
            }
        }
        return false;
    }

    if (bar_seen)
    {
        hit_count++;
        if (hit_count >= BAR_ACCEPTANCE_THRESHOLD)
        {
            hit_count = 0;
            clear_count = 0;
            armed = false;
            return true;
        }
    }
    else
    {
        hit_count = 0;
    }

    return false;
}

void ir_adc_setup(void)
{
    ADMUX = (1 << REFS0);
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

static uint16_t ir_adc_read_channel(uint8_t ch)
{
    ADMUX = (ADMUX & 0xF0) | (ch & 0x0F);
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC))
        ;
    return ADC;
}

float read_ir_distance(void)
{
    uint32_t sum = 0;
    ir_adc_read_channel(IR_ADC_CHANNEL); // Discard first reading

    for (uint8_t i = 0; i < IR_SAMPLES; i++)
    {
        sum += ir_adc_read_channel(IR_ADC_CHANNEL);
        _delay_us(500);
    }

    float avg_adc = (float)sum / (float)IR_SAMPLES;
    float volts = avg_adc * (5.0f / 1023.0f);

    if (volts < 0.1f)
        return IR_MAX_CM;

    float d = 27.86f / (volts - 0.05f);
    if (d < 0)
        d = IR_MAX_CM;
    if (d > IR_MAX_CM)
        d = IR_MAX_CM;

    return d;
}

static void ultrasonic_trigger(void)
{
    DDRB |= (1 << ULTRASONIC_TRIGGER_PIN);
    PORTB &= ~(1 << ULTRASONIC_TRIGGER_PIN);
    _delay_us(2);
    PORTB |= (1 << ULTRASONIC_TRIGGER_PIN);
    _delay_us(10);
    PORTB &= ~(1 << ULTRASONIC_TRIGGER_PIN);
}

static long time_echo_pin_at_level_us(bool is_high)
{
    long elapsed_us = 0;
    while (((PIND & (1 << ULTRASONIC_ECHO_PIN)) != 0) == is_high)
    {
        if (elapsed_us >= ECHO_TIMEOUT_US)
        {
            return -1;
        }
        _delay_us(1);
        elapsed_us++;
    }
    return elapsed_us;
}

static long wait_for_time_echo(void)
{
    DDRD &= ~(1 << ULTRASONIC_ECHO_PIN);

    time_echo_pin_at_level_us(true);

    if (time_echo_pin_at_level_us(false) < 0)
    {
        return -1;
    }

    return time_echo_pin_at_level_us(true);
}

static float bar_distance(void)
{
    float minimum_distance = 9999.0f;

    for (uint8_t i = 0; i < 3; i++)
    {
        ultrasonic_trigger();
        long us = wait_for_time_echo();
        if (us < 0)
            continue;

        float d = (us * 0.0343f) / 2.0f;
        if (d < minimum_distance)
        {
            minimum_distance = d;
        }

        _delay_ms(5);
    }

    if (minimum_distance == 9999.0f)
    {
        return -1.0f;
    }
    return minimum_distance;
}
