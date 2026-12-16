#ifndef MSG_CONVERTER_H
#define MSG_CONVERTER_H

#include <inttypes.h>

typedef struct{
    uint16_t real_pin;
    uint16_t interface_pin;
} esp_pin_t;


const char *create_sensor_msg(const char *action, const char *sensor, const char *model, int pin);

const char *create_led_msg(const char *action, int pin);

#endif
