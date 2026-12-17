#include <stdio.h>
#include <libserialport.h>
#include <unistd.h>
#include <libubus.h>

#include "esp_usb_observer.h"
#include "esp_actions.h"
#include "esp_ubus_manager.h"

int main(){
    struct ubus_context *ubus_ctx;
    // struct esp_device *devices = NULL;

    uloop_init();

    ubus_ctx = ubus_connect(NULL);
    if (!ubus_ctx){
        fprintf(stderr, "Failed to connect to ubus\n");
        return 1;
    }

    ubus_add_uloop(ubus_ctx);
    if (declare_object_ubus(ubus_ctx) != 0){
        fprintf(stderr, "Failed to declare object in ubus\n");
        return 1;
    }
    uloop_run();


    // if (esp_collect_devices(&devices) != 0){
    //     fprintf(stderr, "Failed to retrieve device list\n");
    //     return 1;
    // }

    // if (devices->port != NULL){
    //     printf("%s\n", sp_get_port_name(devices->port));
    // }

    // while (devices->next != NULL) {
    //     printf("%s\n", sp_get_port_name(devices->port));
    //     devices = devices->next;
    // }

    // dev, add error handling
    // esp_led_action(devices->port, "on", 6);

    // sleep(5);

    // dev
    // esp_led_action(devices->port, "off", 6);

    // sleep(2);

    // dev
    // esp_sensor_action(devices->port, "get", "dht", "dht11", 5);

    ubus_free(ubus_ctx);
    uloop_done();

    return 0;
}