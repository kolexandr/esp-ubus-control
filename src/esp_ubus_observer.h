#ifndef ESP_OBSERVER
#define ESP_OBSERVER

#include <libusb-1.0/libusb.h>

int get_device_list(struct libusb_context *ctx);

#endif