#include <json-c/json.h>
#include <stdio.h>
#include <string.h>

#include "esp_msg_converter.h"

// convert real pin to pin for the interface
static const esp_pin_t esp_ports_match[] = {
    {0, 16},
    {1, 5},
    {2, 4},
    {3, 0},
    {4, 2},
    {5, 14},
    {6, 12},
    {7, 13},
    {8, 15}
};

#define ESP_PORTS_MATCH_SIZE (sizeof(esp_ports_match)/sizeof(esp_ports_match[0]))

static int convert_pin(int pin){
    for (size_t i = 0; i < ESP_PORTS_MATCH_SIZE; i++){
        if (esp_ports_match[i].real_pin == pin){
            return esp_ports_match[i].interface_pin;
        }
    }

    return -1; 
}

const char *create_led_msg(char *action, int pin){
    if (pin < 0 || pin > 8 || !action){
        fprintf(stderr, "Unsupported pin or null action is passed to create_msg_on\n");
        return NULL;
    }

    pin = convert_pin(pin);

    if (pin < 0){
        fprintf(stderr, "Failed to convert pin\n");
        return NULL;
    }
    
    json_object *root = json_object_new_object();

    if (root == NULL){
        fprintf(stderr, "Failed to create empty root json object\n");
        return NULL;
    }

    //maybe error handling
    json_object *pin_json = json_object_new_int(pin);
    json_object *action_json = json_object_new_string(action);

    if (json_object_object_add(root, "action", action_json) !=0){
        goto error_create_on;
    }
    if (json_object_object_add(root, "pin", pin_json) != 0){
        goto error_create_on;
    }

    const char *payload = json_object_to_json_string(root);
    const char *response = strdup(payload); 

    if (!response){
        goto error_create_on;
    }

    json_object_put(root);
    return response;

error_create_on:
    json_object_put(root);
    return NULL;
}