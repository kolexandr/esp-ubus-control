#ifndef ESP_ACTIONS_H
#define ESP_ACTIONS_H


int esp_led_action(const char *port_name, const char *action, int pin);

int esp_sensor_action(const char *port_name, const char *action, const char *sensor, const char *model, int pin);

#endif
