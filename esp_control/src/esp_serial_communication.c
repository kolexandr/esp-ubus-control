#include <libserialport.h>
#include <stdio.h>
#include <string.h>
#include <json-c/json.h>

#include "esp_usb_observer.h"
#include "data_utils.h"

#define TIMEOUT 2000
#define MAX_RESPONSE 1024

static int esp_configure_port(struct sp_port *port){
    if (!port){
        return -1;
    }

    if (sp_open(port, SP_MODE_READ_WRITE) != SP_OK){
        return 1;
    }

    sp_set_baudrate(port, 9600);
    sp_set_bits(port, 8);
    sp_set_parity(port, SP_PARITY_NONE);
    sp_set_stopbits(port, 1);
    sp_set_flowcontrol(port, SP_FLOWCONTROL_NONE);
    return 0;
}

static int esp_write_msg(struct sp_port *port, const char *msg){
    if (!port || !msg){
        return -1;
    }
    
    enum sp_return result;
    size_t msg_len = strlen(msg);

    result = sp_blocking_write(port, msg, msg_len, TIMEOUT);

    if (result < 0){
        return 1;
    } else if ((size_t)result < msg_len){
        return 1;
    }
    if (sp_drain(port)){
        return 1;
    }

    return ((size_t)result == msg_len ? 0 : 1);
}

static int esp_read_response(struct sp_port *port, struct json_object **response){
    if (!port){
        return -1;
    }

    char buffer[MAX_RESPONSE];
    int status = 1;
    size_t total = 0;

    struct json_tokener *tok = json_tokener_new();
    if (!tok){
        return 1;
    }

    int64_t start = current_time();

    if (start < 0){
        goto cleanup_read;
    }

    while(total < MAX_RESPONSE){
        int64_t now = current_time();
        
        if (now < 0){
            goto cleanup_read;
        }

        int64_t remaining_time = TIMEOUT - (now - start);

        if (remaining_time <= 0){
            goto cleanup_read;
        }

        size_t count = MAX_RESPONSE - total;

        if (count > sizeof(buffer)){
            count = sizeof(buffer);
        }

        int result = sp_blocking_read_next(port, buffer, count, (unsigned int) remaining_time);

        if (result < 0){
            goto cleanup_read;
        } else if (result == 0){
            goto cleanup_read;
        } 

        total += (size_t) result;

        *response = json_tokener_parse_ex(tok, buffer, result);

        enum json_tokener_error error = json_tokener_get_error(tok);

        if (error == json_tokener_continue){
            continue;
        }

        if (error != json_tokener_success){
            goto cleanup_read;
        }

        if (!json_object_is_type(*response, json_type_object)){
            goto cleanup_read;
        }

        status = 0;
        goto cleanup_read;
    }

cleanup_read:
    json_tokener_free(tok);
    return status;
}

int esp_send_serial(struct sp_port *port, const char *msg, struct json_object **response){
    if (!port || !msg){
        return -1;
    }
    
    int status = 1;

    if (esp_configure_port(port) != 0){
        return status;
    }

    if (esp_write_msg(port, msg) != 0){
        goto cleanup_send;
    }

    status = esp_read_response(port, response);
    if (status != 0){
        goto cleanup_send;
    }

cleanup_send:
    sp_close(port);
    return status;
}