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

// change to exposed array_len
#define ESP_PORTS_MATCH_SIZE (sizeof(esp_ports_match)/sizeof(esp_ports_match[0]))

static int convert_pin(int pin){
    for (size_t i = 0; i < ESP_PORTS_MATCH_SIZE; i++){
        if (esp_ports_match[i].real_pin == pin){
            return esp_ports_match[i].interface_pin;
        }
    }

    return -1; 
}

const char *create_led_msg(const char *action, int pin){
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
    if (!root){
        fprintf(stderr, "Failed to create empty root json object\n");
        return NULL;
    }

    json_object *pin_json = json_object_new_int(pin);
    if (!pin_json){
        fprintf(stderr, "Failed to create pin json object\n");
        return NULL;
    }

    json_object *action_json = json_object_new_string(action);
    if (!action_json){
        fprintf(stderr, "Failed to create empty action json object\n");
        return NULL;
    }

    if (json_object_object_add(root, "action", action_json) !=0){
        goto error_create_led;
    }
    if (json_object_object_add(root, "pin", pin_json) != 0){
        goto error_create_led;
    }

    const char *payload = json_object_to_json_string(root);
    const char *response = strdup(payload); 

    if (!response){
        goto error_create_led;
    }

    json_object_put(root);
    return response;

error_create_led:
    json_object_put(root);
    return NULL;
}


const char *create_sensor_msg(const char *action, const char *sensor, const char *model, int pin){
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
    if (!root){
        fprintf(stderr, "Failed to create empty root json object\n");
        return NULL;
    }

    json_object *pin_json = json_object_new_int(pin);
    if (!pin_json){
        fprintf(stderr, "Failed to create empty pin json object\n");
        return NULL;
    }

    json_object *action_json = json_object_new_string(action);
    if (!action_json){
        fprintf(stderr, "Failed to create empty action json object\n");
        return NULL;
    }

    json_object *sensor_json = json_object_new_string(sensor);
    if (!sensor_json){
        fprintf(stderr, "Failed to create empty sensor json object\n");
        return NULL;
    }

    json_object *model_json = json_object_new_string(model);
    if (!model_json){
        fprintf(stderr, "Failed to create empty action json object\n");
        return NULL;
    }

     if (json_object_object_add(root, "action", action_json) !=0){
        goto error_create_sensor;
    }
    if (json_object_object_add(root, "pin", pin_json) != 0){
        goto error_create_sensor;
    }
    if (json_object_object_add(root, "sensor", sensor_json) != 0){
        goto error_create_sensor;
    }
    if (json_object_object_add(root, "model", model_json) != 0){
        goto error_create_sensor;
    }

    const char *payload = json_object_to_json_string(root);
    const char *response = strdup(payload); 

    if (!response){
        goto error_create_sensor;
    }

    json_object_put(root);
    return response;

error_create_sensor:
    json_object_put(root);
    return NULL;
}