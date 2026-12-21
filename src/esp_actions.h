#ifndef ESP_ACTIONS_H
#define ESP_ACTIONS_H

#include <json-c/json.h>

enum {
    ESP_SUCCESS_ACTION,
    ESP_NOT_FOUND_ERROR,
    ESP_UNSUPPORTED_MODEL_ERROR,
    ESP_UNSUPPORTED_SENSOR_ERROR,
    ESP_UNSUPPORTED_PIN_ERROR,
    ESP_UNSUPPORTED_ACTION_ERROR,
    ESP_FAILED_ACTION_ERROR,
    ESP_OTHER_ERROR
};

int esp_led_action(const char *port_name, const char *action, int pin, struct json_object **response);

int esp_sensor_action(const char *port_name, const char *action, const char *sensor, const char *model, int pin, struct json_object **response);

#endif
