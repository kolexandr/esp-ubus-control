#ifndef ESP_SERIAL_COMMUNICATION_H
#define ESP_SERIAL_COMMUNICATION_H

#include <json-c/json.h>

int esp_send_serial(struct sp_port *port, const char *msg, struct json_object **response);


#endif