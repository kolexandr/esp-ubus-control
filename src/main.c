#include <stdio.h>
#include <libusb-1.0/libusb.h>

#include <esp_ubus_observer.h>

int main(){
    struct libusb_context *ctx = NULL;
    
    if (libusb_init(&ctx) != 0){
        fprintf(stderr, "Failed to init libusb\n");
        return 1;
    }

    if (get_device_list(ctx) != 0){
        fprintf(stderr, "Failed to retrieve device list\n");
        libusb_exit(ctx);
        return 1;
    }

    libusb_exit(ctx);
    return 0;
}