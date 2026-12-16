#ifndef MSG_CONVERTER_H
#define MSG_CONVERTER_H

#include <inttypes.h>

typedef struct{
    uint16_t real_pin;
    uint16_t interface_pin;
} esp_pin_t;

const char *create_led_msg(char *action, int pin);

int create_msg_get(int pin, const char *sensor, const char *model);

#endif
