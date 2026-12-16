#ifndef ESP_ACTIONS_H
#define ESP_ACTIONS_H

#include <libserialport.h>

int esp_led_action(struct sp_port *port, char *action, int pin);

int esp_sensor_action(struct sp_port *port, const char *action, const char *sensor, const char *model, int pin);

#endif
