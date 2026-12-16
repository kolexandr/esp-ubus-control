#include <stdio.h>
#include <libserialport.h>
#include <stdbool.h>
#include <inttypes.h>
#include <stdlib.h>

#include "esp_usb_observer.h"


static const usb_device_id_t esp_supported_ids[] = {
    {0x10C4, 0xEA60}
};

#define ESP_IDS_COUNT (sizeof(esp_supported_ids) / sizeof(esp_supported_ids[0]))

bool is_esp_device(uint16_t vid, uint16_t pid){
    for (size_t i = 0; i < ESP_IDS_COUNT; i++){
        if (esp_supported_ids[i].vid == vid && esp_supported_ids[i].pid == pid){
            return true;
        }
    }

    return false;
}

void free_esp_device(struct esp_device *list_devices){
    if (list_devices == NULL){
        return;
    }

    struct esp_device *temp;
    while(list_devices != NULL){
        temp = list_devices->next;
        free(list_devices);
        list_devices = temp;
    }

    list_devices = NULL;
}

int get_device_list(struct esp_device **list_devices){
    if (list_devices == NULL){
        return -1;
    }

    struct esp_device *tail;

    struct sp_port **ports;
    if (sp_list_ports(&ports) != SP_OK){
        return 1;
    }

    for (int i = 0; ports[i] != NULL; i++){
        struct sp_port *port = ports[i];

        printf("Port: %s (%s)\n", sp_get_port_name(port), sp_get_port_description(port));

        if (sp_get_port_transport(port) != SP_TRANSPORT_USB){
            continue;
        }

        int vid, pid;

        if (sp_get_port_usb_vid_pid(port, &vid, &pid) != SP_OK){
            continue;
        }

        printf("VID: 0x%04X, PID: 0x%04X\n", vid, pid);
        if (is_esp_device(vid, pid)){
            struct esp_device *device = malloc(sizeof(struct esp_device));
            if (!device){
                fprintf(stderr, "Failed to malloc esp_device struct");
                goto error_retrieve_devices;
            }
            device->port = port;
            device->next = NULL;

            if (*list_devices == NULL){
                *list_devices = device;
            } else {
                tail->next = device;
            }

            tail = device;
        } else {
            printf("NOT ESP DEVICE\n");
        }
    }

    // sp_free_port_list(ports); free port list but first send it to serial communication
    return 0;

error_retrieve_devices:
    sp_free_port_list(ports);
    free_esp_device(*list_devices);
    return 1;
}