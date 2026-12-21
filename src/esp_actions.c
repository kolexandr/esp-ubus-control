#include <stdio.h>
#include <string.h>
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

//connect each sensor and its model with actions
static const char *const sensor_supported_actions[] = {
    "get"
};

static const char *const supported_sensors[] = {
    "dht"
};

static const char *const supported_models[] = {
    "dht11"
};

int esp_led_action(const char *port_name, const char *action, int pin, struct json_object **response){
    if (!port_name || pin < 0 || pin > 8){
        fprintf(stderr, "NULL port or unsupported pin was passed to led action\n");
        return ESP_UNSUPPORTED_PIN_ERROR;
    }

    struct sp_port *port = NULL;
    int result_action = ESP_OTHER_ERROR;

    if (sp_get_port_by_name(port_name, &port) < 0){
        fprintf(stderr, "Couldn't find port by port name");
        result_action = ESP_NOT_FOUND_ERROR;
        goto cleanup_led; 
    }

    if (!arr_contains(led_supported_actions, action, ARRAY_LEN(led_supported_actions))){
        fprintf(stderr, "Unsupported action is passed to led\n");
        result_action = ESP_UNSUPPORTED_ACTION_ERROR;
        goto cleanup_led;
    }

    char *msg = create_led_msg(action, pin);

    if (!msg){
        fprintf(stderr, "Failed to create led message\n");
        result_action = ESP_FAILED_ACTION_ERROR;
        goto cleanup_led_msg;
    }

    // dev
    puts(msg);

    if (esp_send_serial(port, msg, response) != 0){
        fprintf(stderr, "Failed to send message to esp\n");
        result_action = ESP_FAILED_ACTION_ERROR;
        goto cleanup_led_msg;
    } else {
        printf("Sent message to esp successfully!\n");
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
        fprintf(stderr, "NULL port or unsupported pin was passed to led action\n");
        return ESP_UNSUPPORTED_PIN_ERROR;
    }

    struct sp_port *port;
    int result_action = ESP_OTHER_ERROR;

    if (sp_get_port_by_name(port_name, &port) < 0){
        fprintf(stderr, "Couldn't find port by port name");
        result_action = ESP_NOT_FOUND_ERROR;
        goto cleanup_sensor;
    }

    if (!arr_contains(supported_sensors, sensor, ARRAY_LEN(supported_sensors))){
        fprintf(stderr, "Unsupported sensor is set for sensor");
        result_action = ESP_UNSUPPORTED_SENSOR_ERROR;
        goto cleanup_sensor;
    }

    if (!arr_contains(supported_models, model, ARRAY_LEN(supported_sensors))){
        fprintf(stderr, "Unsupported model is set for sensor");
        result_action = ESP_UNSUPPORTED_MODEL_ERROR;
        goto cleanup_sensor;
    }

    if (!arr_contains(sensor_supported_actions, action, ARRAY_LEN(sensor_supported_actions))){
        fprintf(stderr, "Unsupported action is set for sensor");
        result_action = ESP_UNSUPPORTED_ACTION_ERROR;
        goto cleanup_sensor;
    }

    char *msg = create_sensor_msg(action, sensor, model, pin);

    if (!msg){
        fprintf(stderr, "Failed to create sensor msg");
        result_action = ESP_FAILED_ACTION_ERROR;
        goto cleanup_sensor_msg;
    }

    // dev, remove it
    puts(msg);

    // dev, move it
    // accept buffer and return it as well probably
    if (esp_send_serial(port, msg, response) != 0){
        fprintf(stderr, "Failed to send message to esp\n");
        result_action = ESP_FAILED_ACTION_ERROR;
        goto cleanup_sensor_msg;
    } else {
        printf("Sent message to esp successfully!\n");
        result_action = ESP_SUCCESS_ACTION;
    }

cleanup_sensor_msg:
    free(msg);

cleanup_sensor:
    sp_free_port(port);
    return result_action;
}