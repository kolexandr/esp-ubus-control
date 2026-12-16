#ifndef MSG_CONVERTER_H
#define MSG_CONVERTER_H

int create_msg_on(int pin);

int create_msg_off(int pin);

int create_msg_get(int pin, const char *sensor, const char *model);

#endif
