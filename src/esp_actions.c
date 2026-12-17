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
        return -1;
    }

    // if (!json_object_is_type(response, json_type_object)){
    //     fprintf(stderr, "Passed Non JSON to led action\n");
    //     return 1;
    // }

    struct sp_port *port = NULL;

    if (sp_get_port_by_name(port_name, &port) < 0){
        fprintf(stderr, "Couldn't find port by port name");
        return 1;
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


    // accept response and return message from esp
    if (esp_send_serial(port, msg, response) != 0){
        fprintf(stderr, "Failed to send message to esp\n");
        return 1;
    }

    printf("Sent message to esp successfully!\n");
    return 0;
}

int esp_sensor_action(const char *port_name, const char *action, const char *sensor, const char *model, int pin, struct json_object **response){
    if (!port_name || pin < 0 || pin > 8){
        fprintf(stderr, "NULL port or unsupported pin was passed to led action\n");
        return -1;
    }

    struct sp_port *port;


    if (sp_get_port_by_name(port_name, &port) < 0){
        fprintf(stderr, "Couldn't find port by port name");
        return 1;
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

    // dev, remove it
    puts(msg);

    // dev, move it
    // accept buffer and return it as well probably
    if (esp_send_serial(port, msg, response) != 0){
        fprintf(stderr, "Failed to send message to esp\n");
        return 1;
    }

    printf("Sent message to esp successfully!\n");
    return 0;
}