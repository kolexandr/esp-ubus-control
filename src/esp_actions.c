#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <libserialport.h>

#include "esp_msg_converter.h"
#include "esp_serial_communication.h"
#include "esp_usb_observer.h"
#include "esp_action.h"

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

// maybe expose to other files as well
#define ARRAY_LEN(arr) (sizeof(arr) / sizeof(arr[0]))

static bool arr_contains(const char *const *arr, const char *action, size_t len){
    if (!action || !arr){
        return false;
    }

    for (size_t i = 0; i < len; i++){
        if (strcmp(arr[i], action) == 0){
            return true;
        }
    }

    return false;
}

int esp_led_action(struct sp_port *port, char *action, int pin){
    if (!port || pin < 0 || pin > 8){
        fprintf(stderr, "NULL port or unsupported pin was passed to led action\n");
        return -1;
    }

    if (!arr_contains(led_supported_actions, action, ARRAY_LEN(led_supported_actions))){
        fprintf(stderr, "Unsupported action is passed to led\n");
        return 0;
    }

    const char *msg = create_led_msg(action, pin);

    if (!msg){
        fprintf(stderr, "Failed to create led message\n");
        return 1;
    }

    // dev
    puts(msg);

    if (esp_send_msg(port, msg) != 0){
        fprintf(stderr, "Failed to send message to esp\n");
        return 1;
    }

    printf("Sent message to esp successfully!\n");
    return 0;
}

int esp_sensor_action(struct sp_port *port, const char *action, const char *sensor, const char *model, int pin){
    if (!port || pin < 0 || pin > 8){
        fprintf(stderr, "NULL port or unsupported pin was passed to led action\n");
        return -1;
    }

    if (!arr_contains(supported_sensors, sensor, ARRAY_LEN(supported_sensors))){
        fprintf(stderr, "Unsupported sensor is set for sensor");
        return 1;
    }

    if (!arr_contains(supported_models, model, ARRAY_LEN(supported_sensors))){
        fprintf(stderr, "Unsupported model is set for sensor");
        return 1;
    }

    if (!arr_contains(sensor_supported_actions, action, ARRAY_LEN(sensor_supported_actions))){
        fprintf(stderr, "Unsupported action is set for sensor");
        return 1;
    }

    const char *msg = create_sensor_msg(action, sensor, model, pin);

    if (!msg){
        fprintf(stderr, "Failed to create sensor msg");
        return 1;
    }

    puts(msg);

    // dev, move it
    if (esp_send_msg(port, msg) != 0){
        fprintf(stderr, "Failed to send message to esp\n");
        return 1;
    }

    printf("Sent message to esp successfully!\n");
    return 0;
}