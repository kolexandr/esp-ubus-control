#include <stdio.h>
#include <libubus.h>

#include "esp_ubus_manager.h"

int main(){
    struct ubus_context *ubus_ctx;

    uloop_init();

    ubus_ctx = ubus_connect(NULL);
    if (!ubus_ctx){
        fprintf(stderr, "Failed to connect to ubus\n");
        return 1;
    }

    ubus_add_uloop(ubus_ctx);
    if (declare_object_ubus(ubus_ctx) != 0){
        fprintf(stderr, "Failed to declare object in ubus\n");
        return 1;
    }
    uloop_run();

    ubus_free(ubus_ctx);
    uloop_done();

    return 0;
}