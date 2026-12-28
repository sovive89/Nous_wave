#pragma once
#include <stdint.h>
#include <stdbool.h>
#include "nvs.h"
#include "esp_err.h"
typedef struct {
 uint32_t schema,revision,address;
 uint8_t installation_id[16],device_id[16],gateway_id[16];
 uint32_t geometry_revision;
} nous_install_config_t;
static inline bool nonzero_id(const uint8_t id[16]){
 for(unsigned i=0;i<16;i++)if(id[i])return true;
 return false;
}
static inline bool install_valid(const nous_install_config_t *c){
 return c&&c->schema==1&&c->revision&&c->address&&c->geometry_revision&&nonzero_id(c->installation_id)&&nonzero_id(c->device_id)&&nonzero_id(c->gateway_id);
}
static inline esp_err_t install_load(nous_install_config_t *c){
 if(!c)return ESP_ERR_INVALID_ARG;
 nvs_handle_t h;esp_err_t e=nvs_open("nous_install",NVS_READONLY,&h);if(e)return e;
 size_t n=sizeof(*c);e=nvs_get_blob(h,"config",c,&n);nvs_close(h);
 if(!e&&(n!=sizeof(*c)||!install_valid(c)))return ESP_ERR_INVALID_STATE;
 return e;
}
/* Caller must authenticate and verify device identity before invoking. */
static inline esp_err_t install_save(const nous_install_config_t *c,bool authorized){
 if(!authorized||!install_valid(c))return ESP_ERR_INVALID_ARG;
 nous_install_config_t old;esp_err_t e=install_load(&old);
 if(e==ESP_OK&&c->revision<=old.revision)return ESP_ERR_INVALID_STATE;
 if(e!=ESP_OK&&e!=ESP_ERR_NVS_NOT_FOUND)return e;
 nvs_handle_t h;e=nvs_open("nous_install",NVS_READWRITE,&h);if(e)return e;
 e=nvs_set_blob(h,"config",c,sizeof(*c));if(!e)e=nvs_commit(h);nvs_close(h);return e;
}
