#ifndef ESP_OBSERVER
#define ESP_OBSERVER

#include <libserialport.h>
#include <inttypes.h>

typedef struct {
    uint16_t vid;
    uint16_t pid;
} usb_device_id_t;

struct esp_device {
    struct sp_port *port;
    struct esp_device *next;
};


void free_esp_device(struct esp_device *list_devices);

int esp_collect_devices(struct esp_device **devices);

#endif