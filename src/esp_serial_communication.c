#include <libserialport.h>
#include <stdio.h>
#include <string.h>

#include "esp_usb_observer.h"

#define TIMEOUT 2000

// maybe read until \n
int esp_read_response(struct sp_port *port){
    if (!port){
        fprintf(stderr, "NULL port was passed to esp_read_response\n");
        return -1;
    }

    // because buffer is more that returned data, this is why call is long (waits for timeout)
    char buffer[512];
    int result = sp_blocking_read(port, buffer, sizeof(buffer), TIMEOUT);
    
    if (result < 0){
        fprintf(stderr, "Failed to read response from esp\n");
        return 1;
    } else if (result == 0){
        fprintf(stderr, "Read response reached timeout\n");
        return 1;
    } 

    buffer[result] = '\0';
    printf("Successfully read response: %s\n", buffer);
    return 0;
}

int esp_send_msg(struct sp_port *port, const char *msg){
    if (!port || !msg){
        fprintf(stderr, "NULL arguments are passed to send_msg\n");
        return -1;
    }
    
    enum sp_return result;

    if (sp_open(port, SP_MODE_READ_WRITE) != SP_OK){
        fprintf(stderr, "Failed to open port\n");
        return 1;
    }

    sp_set_baudrate(port, 9600);
    sp_set_bits(port, 8);
    sp_set_parity(port, SP_PARITY_NONE);
    sp_set_stopbits(port, 1);
    sp_set_flowcontrol(port, SP_FLOWCONTROL_NONE);

    size_t msg_len = strlen(msg);

    result = sp_blocking_write(port, msg, msg_len, TIMEOUT);

    if (result < 0){
        fprintf(stderr, "Failed to write to port. Return code: %d\n", result);
    } else if ((size_t)result < msg_len){
        fprintf(stderr, "Wrote only %d bytes of %zu bytes\n", result, msg_len);
    } else {
        sp_drain(port);
        printf("Sent %d bytes successfully\n", result);
    }

    // dev, move it
    esp_read_response(port);

    sp_close(port);

    // free port
    return (result == (int)msg_len ? 0 : 1);
}