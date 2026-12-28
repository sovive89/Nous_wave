#pragma once
#include <stdint.h>
#include <stddef.h>
#include "mbedtls/gcm.h"
#include "mbedtls/platform_util.h"
#define NOUS_KEY_BYTES 16
#define NOUS_NONCE_BYTES 12
#define NOUS_TAG_BYTES 16
/* Caller must supply a unique nonce per key, including across resets.
 * Use distinct directional session keys. Never use unauthenticated plaintext.
 * Buffers must not overlap. */
static inline int nous_seal(const uint8_t key[16],const uint8_t nonce[12],
 const uint8_t *aad,size_t aad_len,const uint8_t *plain,size_t n,uint8_t *cipher,uint8_t tag[16]) {
    mbedtls_gcm_context ctx; mbedtls_gcm_init(&ctx);
    int rc=mbedtls_gcm_setkey(&ctx,MBEDTLS_CIPHER_ID_AES,key,128);
    if(!rc) rc=mbedtls_gcm_crypt_and_tag(&ctx,MBEDTLS_GCM_ENCRYPT,n,nonce,12,aad,aad_len,plain,cipher,16,tag);
    mbedtls_gcm_free(&ctx); return rc;
}
static inline int nous_open(const uint8_t key[16],const uint8_t nonce[12],
 const uint8_t *aad,size_t aad_len,const uint8_t *cipher,size_t n,const uint8_t tag[16],uint8_t *plain) {
    mbedtls_gcm_context ctx; mbedtls_gcm_init(&ctx);
    int rc=mbedtls_gcm_setkey(&ctx,MBEDTLS_CIPHER_ID_AES,key,128);
    if(!rc) rc=mbedtls_gcm_auth_decrypt(&ctx,n,nonce,12,aad,aad_len,tag,16,cipher,plain);
    if(rc && n) mbedtls_platform_zeroize(plain,n);
    mbedtls_gcm_free(&ctx); return rc;
}
