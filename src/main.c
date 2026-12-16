#include <stdio.h>
#include <libserialport.h>
#include <unistd.h>

#include "esp_usb_observer.h"
#include "esp_action.h"

int main(){
    struct esp_device *devices = NULL;

    if (get_device_list(&devices) != 0){
        fprintf(stderr, "Failed to retrieve device list\n");
        return 1;
    }

    if (devices->port != NULL){
        printf("%s\n", sp_get_port_name(devices->port));
    }

    while (devices->next != NULL) {
        printf("%s\n", sp_get_port_name(devices->port));
        devices = devices->next;
    }

    // dev, add error handling
    esp_led_action(devices->port, "on", 6);

    sleep(5);

    // dev
    esp_led_action(devices->port, "off", 6);

    sleep(2);

    // dev
    esp_sensor_action(devices->port, "get", "dht", "dht11", 5);

    return 0;
}