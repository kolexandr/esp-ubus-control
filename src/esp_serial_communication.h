#include <libserialport.h>
#include <stdio.h>

#include "esp_usb_observer.h"

int send_msg(struct esp_device *device){
    enum sp_return result;
    
    if (sp_open(device->port, SP_MODE_READ_WRITE) != SP_OK){
        fprintf(stderr, "Failed to open port\n");
        return 1;
    }

    sp_set_baudrate(device, 9600);
    sp_set_bits(device, 8);
    sp_set_parity(device, SP_PARITY_NONE);
    sp_set_stopbits(device, 1);
    sp_set_flowcontrol(device, SP_FLOWCONTROL_NONE);

    int timeout = 1000

    result = sp_blocking_write()
}