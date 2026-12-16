#ifndef ESP_SERIAL_COMMUNICATION_H
#define ESP_SERIAL_COMMUNICATION_H

int esp_send_msg(struct sp_port *port, const char *msg);

#endif