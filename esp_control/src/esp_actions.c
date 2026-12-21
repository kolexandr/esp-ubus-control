#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <libserialport.h>
#include <json-c/json.h>

#include "esp_msg_converter.h"
#include "esp_serial_communication.h"
#include "esp_usb_observer.h"
#include "esp_actions.h"
#include "data_utils.h"

static const char *const led_supported_actions[] = {
    "on",
    "off"
};

static const char *const sensor_supported_actions[] = {
    "get"
};

struct sensor_pair {
    const char *sensor;
    const char *model;
};

static const struct sensor_pair supported_sensors[] = {
    {"dht", "dht11"}
};

static bool is_sensor_model(const char *sensor, const char *model){
    if (!sensor || !model){
        return false;
    }

    for (size_t i = 0; i < ARRAY_LEN(supported_sensors); i++){
        if (strcasecmp(supported_sensors[i].sensor, sensor) == 0 && strcasecmp(supported_sensors[i].model, model) == 0){
            return true;
        }
    }
    return false;
}

int esp_led_action(const char *port_name, const char *action, int pin, struct json_object **response){
    if (!port_name || pin < 0 || pin > 8){
        return ESP_UNSUPPORTED_PIN_ERROR;
    }

    struct sp_port *port = NULL;
    int result_action = ESP_OTHER_ERROR;

    if (sp_get_port_by_name(port_name, &port) < 0){
        result_action = ESP_NOT_FOUND_ERROR;
        goto cleanup_led; 
    }

    if (!arr_contains(led_supported_actions, action, ARRAY_LEN(led_supported_actions))){
        result_action = ESP_UNSUPPORTED_ACTION_ERROR;
        goto cleanup_led;
    }

    char *msg = create_led_msg(action, pin);

    if (!msg){
        result_action = ESP_FAILED_ACTION_ERROR;
        goto cleanup_led_msg;
    }

    if (esp_send_serial(port, msg, response) != 0){
        result_action = ESP_FAILED_ACTION_ERROR;
        goto cleanup_led_msg;
    } else {
        result_action = ESP_SUCCESS_ACTION;
    }

cleanup_led_msg:
    free(msg);
cleanup_led:
    sp_free_port(port);
    return result_action;
}

int esp_sensor_action(const char *port_name, const char *action, const char *sensor, const char *model, int pin, struct json_object **response){
    if (!port_name || pin < 0 || pin > 8){
        return ESP_UNSUPPORTED_PIN_ERROR;
    }

    struct sp_port *port;
    int result_action = ESP_OTHER_ERROR;

    if (sp_get_port_by_name(port_name, &port) < 0){
        result_action = ESP_NOT_FOUND_ERROR;
        goto cleanup_sensor;
    }

    if (!is_sensor_model(sensor, model)){
        result_action = ESP_UNSUPPORTED_SENSOR_ERROR;
        goto cleanup_sensor;
    }

    if (!arr_contains(sensor_supported_actions, action, ARRAY_LEN(sensor_supported_actions))){
        result_action = ESP_UNSUPPORTED_ACTION_ERROR;
        goto cleanup_sensor;
    }

    char *msg = create_sensor_msg(action, sensor, model, pin);

    if (!msg){
        result_action = ESP_FAILED_ACTION_ERROR;
        goto cleanup_sensor_msg;
    }
    
    if (esp_send_serial(port, msg, response) != 0){
        result_action = ESP_FAILED_ACTION_ERROR;
        goto cleanup_sensor_msg;
    } else {
        result_action = ESP_SUCCESS_ACTION;
    }

cleanup_sensor_msg:
    free(msg);

cleanup_sensor:
    sp_free_port(port);
    return result_action;
}