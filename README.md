# ESP ubus serial control

Contains 2 packages - one is the main esp_control (exposes ubus methods and logic) and libserialport (library for port communication)

## Architecture

main.c - starting point of the program (creates ubus context and frees ubus and uloop)

esp_ubus_observer.c - observers ubs ports and their VID and PID, returns only ESP device in a struct

esp_msg_converter.c - creates json object (using libjson_c) to send via serial communication

data_utils.c - additional functions (for current time, array length and if array contains)

esp_serial_communication.c - opens port, write to port and reads response (uses tokenizer to read response in chunks and return valid json response)

esp_ubus_manager.c - esposes methods, creates policies and handlers

esp_actions.c - main orchestrator for led and sensor, accessing other functions (creating msg json, serial write, verifying if sensor, pin is valid, etc. )


## Additional

- The program converts D0, D1, D2, ... pins to embedded pins for ESP firmware. User can specify the real pin when calling in UBUS

- Each ubus call returns rc (response code) here are all codes:
    0 - successful operation
    1 - device not found
    2 - unsupported sensor
    3 - unsupported pin
    4 - unsupported action
    5 - failed action 
    6 - other error
