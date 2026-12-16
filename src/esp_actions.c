#include <stdio.h>
#include <string.h>
#include <libserialport.h>

#include "esp_msg_converter.h"
#include "esp_serial_communication.h"
#include "esp_usb_observer.h"
#include "esp_action.h"

static const char *led_actions[LED_ACTIONS_LEN] = {
    [OFF] = "off",
    [ON] = "on"
};

enum esp_led_supported_actions esp_parse_led_action(const char *action){
    if (!action){
        return -1;
    }

    for (int i = 0; i < LED_ACTIONS_LEN; i++){
        if (strcmp(led_actions[i], action)){
            return i;
        }
    }

    return -1;
}


static int esp_handle_led_action(struct sp_port *port, char *action, int pin){
    const char *msg = create_led_msg(action, pin);

    if (!msg){
        fprintf(stderr, "Failed to create led message\n");
        return 1;
    }

    puts(msg);

    if (esp_send_msg(port, msg) != 0){
        fprintf(stderr, "Failed to send message to esp\n");
        return 1;
    }

    printf("Send message to esp successfully!\n");
    return 0;
}

int esp_led_action(struct sp_port *port, char *action, int pin){
    if (!port || pin < 0 || pin > 8){
        fprintf(stderr, "NULL port or unsupported pin was passed to led action\n");
        return -1;
    }

    // check if each of the actions was done successfully
    // actions are reversed
    switch(esp_parse_led_action(action)){
        case OFF:
            esp_handle_led_action(port, "on", pin);
            break;
        case ON:
            esp_handle_led_action(port, "off", pin);
            break;
        default:
            fprintf(stderr, "Unsupported action was passed to esp action\n");
            break;
    }

    return 0;
}