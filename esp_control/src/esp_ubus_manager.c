#include <libubox/blobmsg.h>
#include <libubox/blobmsg_json.h>
#include <libubus.h>
#include <stdio.h>
#include <json-c/json.h>

#include "esp_usb_observer.h"
#include "esp_actions.h"

static int buffer_add_esp_devices(struct blob_buf *b){
    if (!b){
        return -1;
    }
    
    void *arr, *tbl;

    arr = blobmsg_open_array(b, "esp_devices");

    struct esp_device *head = NULL;
    struct esp_device *cur = NULL;

    if (esp_collect_devices(&head) != 0){
        return 1;
    }

    for (cur = head; cur != NULL; cur = cur->next){
        const char *port_name = sp_get_port_name(cur->port);
        int vid = 0;
        int pid = 0;
    
        tbl = blobmsg_open_table(b, NULL);

        if (port_name){
            blobmsg_add_string(b, "port", port_name);
        }
    
        if (sp_get_port_usb_vid_pid(cur->port, &vid, &pid) == SP_OK){
            char vid_str[7];
            char pid_str[7];
            
            snprintf(vid_str, sizeof(vid_str), "0x%04X", (unsigned int)vid);
            snprintf(pid_str, sizeof(pid_str), "0x%04X", (unsigned int)pid);
            
            blobmsg_add_string(b, "vid", vid_str);
            blobmsg_add_string(b, "pid", pid_str);
        }

        blobmsg_close_table(b, tbl);
    }

    blobmsg_close_array(b, arr);
    free_esp_device(head);
    return 0;
}

static int esp_devices_hadler(struct ubus_context *ctx, struct ubus_object *obj,
                        struct ubus_request_data *req, const char *method,
                        struct blob_attr *msg)
{
    (void) obj; 
    (void) method; 
    (void) msg;
    
    struct blob_buf b = {0};
    
    blob_buf_init(&b, 0);

    if (buffer_add_esp_devices(&b) != 0){
        goto error_esp_devices;
    }

    ubus_send_reply(ctx, req, b.head);
    blob_buf_free(&b);

    return UBUS_STATUS_OK;

error_esp_devices:
    blob_buf_free(&b);
    return UBUS_STATUS_NO_DATA;
}

enum {
    ESP_LED_PORT,
    ESP_LED_PIN,
    __ESP_LED_MAX
};

enum {
    ESP_SENSOR_PORT,
    ESP_SENSOR_PIN,
    ESP_SENSOR_MODEL,
    ESP_SENSOR_SENSOR,
    __ESP_SENSOR_MAX
};

static const struct blobmsg_policy pin_policy[] = {
    [ESP_LED_PORT] = {.name = "port", .type = BLOBMSG_TYPE_STRING},
    [ESP_LED_PIN] = {.name = "pin", .type = BLOBMSG_TYPE_INT32}
};

static const struct blobmsg_policy sensor_policy[] = {
    [ESP_SENSOR_PORT] = {.name = "port", .type = BLOBMSG_TYPE_STRING},
    [ESP_LED_PIN] = {.name = "pin", .type = BLOBMSG_TYPE_INT32},
    [ESP_SENSOR_MODEL] = {.name = "model", .type = BLOBMSG_TYPE_STRING},
    [ESP_SENSOR_SENSOR] = {.name = "sensor", .type = BLOBMSG_TYPE_STRING}
};


static int esp_led_handler(struct ubus_context *ctx, struct ubus_object *obj,
                            struct ubus_request_data *req, const char *method,
                            struct blob_attr *msg)
{
    (void)obj;


    struct blob_attr *tb[__ESP_LED_MAX];
    struct blob_buf b = {0};

    blobmsg_parse(pin_policy, __ESP_LED_MAX, tb, blob_data(msg), blob_len(msg));

    if (!tb[ESP_LED_PORT] || !tb[ESP_LED_PIN]){
        return UBUS_STATUS_INVALID_ARGUMENT;
    }

    char *port_name;
    int pin;
    int result_action, ubus_status;
    struct json_object *response = NULL;


    port_name = blobmsg_get_string(tb[ESP_LED_PORT]);
    pin = blobmsg_get_u32(tb[ESP_LED_PIN]);
    result_action = esp_led_action(port_name, method, pin, &response); 

    blob_buf_init(&b, 0);

    switch(result_action){
        case ESP_SUCCESS_ACTION:
            blobmsg_add_object(&b, response);
            ubus_status = UBUS_STATUS_OK;
            goto success_led;
        case ESP_NOT_FOUND_ERROR:
            blobmsg_add_string(&b, "msg", "Failed to find port");
            ubus_status = UBUS_STATUS_NOT_FOUND;
            break;
        case ESP_UNSUPPORTED_PIN_ERROR:
            blobmsg_add_string(&b, "msg", "Unsupported pin");
            ubus_status = UBUS_STATUS_NOT_SUPPORTED;
            break;
        case ESP_UNSUPPORTED_ACTION_ERROR:
            blobmsg_add_string(&b, "msg", "Unsupported action");
            ubus_status = UBUS_STATUS_NOT_SUPPORTED;
            break;
        case ESP_FAILED_ACTION_ERROR:
            blobmsg_add_string(&b, "msg", "Failed to perform action");
            ubus_status = UBUS_STATUS_UNKNOWN_ERROR;
            break;
        case ESP_OTHER_ERROR:
            blobmsg_add_string(&b, "msg", "Other error");
            ubus_status = UBUS_STATUS_UNKNOWN_ERROR;
            break;
        default:
            return UBUS_STATUS_UNKNOWN_ERROR;
    }
 
    blobmsg_add_u32(&b, "rc", result_action);

success_led:
    ubus_send_reply(ctx, req, b.head);
    blob_buf_free(&b);
    json_object_put(response);

    return ubus_status;
}

static int esp_sensor_handler(struct ubus_context *ctx, struct ubus_object *obj,
                                struct ubus_request_data *req, const char * method,
                                struct blob_attr *msg)
{
    (void)obj;

    struct blob_attr *tb[__ESP_SENSOR_MAX];
    struct blob_buf b = {0};

    blobmsg_parse(sensor_policy, __ESP_SENSOR_MAX, tb, blob_data(msg), blob_len(msg));

    if (!tb[ESP_SENSOR_PORT] || !tb[ESP_SENSOR_PIN] || !tb[ESP_SENSOR_MODEL] || !tb[ESP_SENSOR_SENSOR]){
        return UBUS_STATUS_INVALID_ARGUMENT;
    }

    char *port_name, *model_name, *sensor_name;
    int pin;
    int result_action, ubus_status;

    port_name = blobmsg_get_string(tb[ESP_SENSOR_PORT]);
    model_name = blobmsg_get_string(tb[ESP_SENSOR_MODEL]);
    sensor_name = blobmsg_get_string(tb[ESP_SENSOR_SENSOR]);
    pin = blobmsg_get_u32(tb[ESP_SENSOR_PIN]);

    struct json_object *response = NULL;
    result_action = esp_sensor_action(port_name, method, sensor_name, model_name, pin, &response);
    blob_buf_init(&b, 0);

    switch(result_action){
        case ESP_SUCCESS_ACTION:
            blobmsg_add_object(&b, response);
            ubus_status = UBUS_STATUS_OK;
            goto success_sensor;
        case ESP_NOT_FOUND_ERROR:
            blobmsg_add_string(&b, "msg", "Failed to find port");
            blobmsg_add_u32(&b, "rc", 1);
            ubus_status = UBUS_STATUS_NOT_FOUND;
            break;
        case ESP_UNSUPPORTED_SENSOR_ERROR:
            blobmsg_add_string(&b, "msg", "Unsupported sensor");
            ubus_status = UBUS_STATUS_NOT_SUPPORTED;
            break;
        case ESP_UNSUPPORTED_PIN_ERROR:
            blobmsg_add_string(&b, "msg", "Unsupported pin");
            ubus_status = UBUS_STATUS_NOT_SUPPORTED;
            break;
        case ESP_UNSUPPORTED_ACTION_ERROR:
            blobmsg_add_string(&b, "msg", "Unsupported action");
            ubus_status = UBUS_STATUS_NOT_SUPPORTED;
            break;
        case ESP_FAILED_ACTION_ERROR:
            blobmsg_add_string(&b, "msg", "Failed to perform action");
            ubus_status = UBUS_STATUS_UNKNOWN_ERROR;
            break;
        case ESP_OTHER_ERROR:
        default:
            blobmsg_add_string(&b, "msg", "Other error");
            ubus_status = UBUS_STATUS_UNKNOWN_ERROR;
            break;
    }

    blobmsg_add_u32(&b, "rc", result_action);
success_sensor:
    ubus_send_reply(ctx, req, b.head);
    blob_buf_free(&b);
    if (response){
        json_object_put(response);
    }
    return ubus_status;
}

static const struct ubus_method esp_methods[] = {
    UBUS_METHOD_NOARG("devices", esp_devices_hadler),
    UBUS_METHOD("on", esp_led_handler, pin_policy),
    UBUS_METHOD("off", esp_led_handler, pin_policy),
    UBUS_METHOD("get", esp_sensor_handler, sensor_policy)
}; 

static struct ubus_object_type esp_object_type = UBUS_OBJECT_TYPE("esp_device", esp_methods); 

static struct ubus_object esp_object = {
    .name = "esp_device",
    .type = &esp_object_type,
    .methods = esp_methods,
    .n_methods = ARRAY_SIZE(esp_methods)
};

int declare_object_ubus(struct ubus_context *ctx){
    if (!ctx){
        return -1;
    }

    int result = ubus_add_object(ctx, &esp_object);
    if (result != UBUS_STATUS_OK){
        return result;
    }

    return 0;
}

