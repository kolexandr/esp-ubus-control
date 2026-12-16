#include <stdio.h>
#include <libusb-1.0/libusb.h>


int get_device_list(struct libusb_context *ctx){
    if (!ctx){
        fprintf(stderr, "Null context passed to get_device_list\n");
        return -1;
    }

    struct libusb_device **devices;
    
    ssize_t count_devices = libusb_get_device_list(ctx, &devices);

    if (count_devices < 0){
        fprintf(stderr, "Failed to indentify devices\n");
        return 1;
    }

    for (ssize_t i = 0; i < count_devices; i++){
        struct libusb_device_descriptor device_info;
        
        if (libusb_get_device_descriptor(devices[i], &device_info) != 0){
            continue;
        }

        printf("Port: %04x, PID: %04x, BUS: %u, Address: %u, Port: %u\n", device_info.idVendor, device_info.idProduct, libusb_get_bus_number(devices[i]), libusb_get_device_address(devices[i]), libusb_get_port_number(devices[i]));
    }

    libusb_free_device_list(devices, 0);
    return 0;
}