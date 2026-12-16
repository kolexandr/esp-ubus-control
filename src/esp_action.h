#ifndef ESP_ACTIONS_H
#define ESP_ACTIONS_H

#include <libserialport.h>

enum esp_led_supported_actions {
    OFF,
    ON,
    LED_ACTIONS_LEN
};

int esp_led_action(struct sp_port *port, char *action, int pin);

#endif
