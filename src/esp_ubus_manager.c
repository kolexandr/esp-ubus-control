#include <libubox/blobmsg.h>
#include <libubus.h>
#include <stdio.h>

#include "esp_usb_observer.h"

// Initialize context and connect to the daemon
static int esp_devices_hadler(struct ubus_context *ctx, struct ubus_object *obj,
                        struct ubus_request_data *req, const char *method,
                        struct blob_attr *msg)
{
    void *arr, *tbl;
    
    struct blob_buf b = {0};
    
    blob_buf_init(&b, 0);

    arr = blobmsg_open_array(&b, "esp_devices");

    struct esp_device *head, *cur;

    if (esp_collect_devices(&head) != 0){
        goto error_esp_devices;
    }

    for (cur = head; cur != NULL; cur = cur->next){
        const char *port_name = sp_get_port_name(cur->port);
        int vid = 0;
        int pid = 0;
    
        tbl = blobmsg_open_table(&b, NULL);

        if (port_name){
            blobmsg_add_string(&b, "port", port_name);
        }
    
        if (sp_get_port_usb_vid_pid(cur->port, &vid, &pid) == SP_OK){
            char vid_str[7];
            char pid_str[7];
            
            snprintf(vid_str, sizeof(vid_str), "0x%04X", (unsigned int)vid);
            snprintf(pid_str, sizeof(pid_str), "0x%04X", (unsigned int)pid);
            
            blobmsg_add_string(&b, "vid", vid_str);
            blobmsg_add_string(&b, "pid", pid_str);
        }

        blobmsg_close_table(&b, tbl);
    }

    blobmsg_close_array(&b, arr);

    ubus_send_reply(ctx, req, b.head);
    blob_buf_free(&b);
    free_esp_device(head);

    return UBUS_STATUS_OK;

error_esp_devices:
    free_esp_device(head);
    blob_buf_free(&b);
    return UBUS_STATUS_NO_DATA;
}


static const struct ubus_method esp_methods[] = {
    UBUS_METHOD_NOARG("devices", esp_devices_hadler)
}; 

static struct ubus_object_type esp_object_type = UBUS_OBJECT_TYPE("esp_devices", esp_methods); 

static struct ubus_object esp_object = {
    .name = "esp_devices",
    .type = &esp_object_type,
    .methods = esp_methods,
    .n_methods = ARRAY_SIZE(esp_methods)
};

int declare_object_ubus(struct ubus_context *ctx){
    if (!ctx){
        fprintf(stderr, "NULL ubus context was passed to declare object\n");
        return -1;
    }

    int result = ubus_add_object(ctx, &esp_object);
    if (result != UBUS_STATUS_OK){
        fprintf(stderr, "Failed to register object: %s\n", ubus_strerror(result));
        return result;
    }

    printf("Successfully register object: %s", esp_object.name);

    return 0;
}

