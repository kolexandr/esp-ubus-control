#include <stdio.h>
#include <libserialport.h>

#include "esp_usb_observer.h"
#include "esp_serial_communication.h"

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
    }
    return 0;
}