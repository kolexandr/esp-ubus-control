#ifndef ESP_ACTIONS_H
#define ESP_ACTIONS_H

#include <json-c/json.h>

int esp_led_action(const char *port_name, const char *action, int pin, struct json_object **response);

int esp_sensor_action(const char *port_name, const char *action, const char *sensor, const char *model, int pin, struct json_object **response);

#endif
