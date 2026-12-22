#define NAPI_VERSION 3
#include <node_api.h>

#include <cstdint>
#include <cstring>

extern "C" {
int kotax_ghostrider_hash(const unsigned char* input, size_t len, unsigned char* output);

void yespower_hash(const char* input, char* output);
void yespower_0_5_R8_hash(const char* input, char* output);
void yespower_0_5_R8G_hash(const char* input, size_t inputlen, char* output);
void yespower_0_5_R16_hash(const char* input, char* output);
void yespower_0_5_R24_hash(const char* input, char* output);
void yespower_0_5_R32_hash(const char* input, char* output);
void yespower_sugar_hash(const char* input, char* output, uint32_t len);
void yespower_ltncg_hash(const char* input, char* output);
void yespower_tide_hash(const char* input, char* output);
void yespower_r16_hash(const char* input, char* output);
}

namespace {

bool GetInputBuffer(napi_env env, napi_callback_info info, const uint8_t** data, size_t* len) {
    size_t argc = 1;
    napi_value argv[1];
    napi_status status = napi_get_cb_info(env, info, &argc, argv, nullptr, nullptr);
    if (status != napi_ok || argc < 1) {
        napi_throw_type_error(env, nullptr, "Expected a Buffer argument");
        return false;
    }
    bool is_buf = false;
    napi_is_buffer(env, argv[0], &is_buf);
    if (!is_buf) {
        napi_throw_type_error(env, nullptr, "Argument must be a Buffer");
        return false;
    }
    void* raw = nullptr;
    status = napi_get_buffer_info(env, argv[0], &raw, len);
    if (status != napi_ok) {
        napi_throw_error(env, nullptr, "Failed to read Buffer info");
        return false;
    }
    *data = static_cast<const uint8_t*>(raw);
    return true;
}

napi_value MakeOutputBuffer(napi_env env, const uint8_t out[32]) {
    void* dst = nullptr;
    napi_value result = nullptr;
    napi_status status = napi_create_buffer_copy(env, 32, out, &dst, &result);
    if (status != napi_ok) {
        napi_throw_error(env, nullptr, "Failed to allocate output Buffer");
        return nullptr;
    }
    return result;
}

napi_value FnGhostRider(napi_env env, napi_callback_info info) {
    const uint8_t* data = nullptr;
    size_t len = 0;
    if (!GetInputBuffer(env, info, &data, &len)) return nullptr;
    if (len < 80) {
        napi_throw_range_error(env, nullptr, "GhostRider input Buffer must be at least 80 bytes");
        return nullptr;
    }
    uint8_t out[32] = {0};
    if (kotax_ghostrider_hash(data, len, out) != 0) {
        napi_throw_error(env, nullptr, "kotax_ghostrider_hash failed");
        return nullptr;
    }
    return MakeOutputBuffer(env, out);
}

template <void (*HashFn)(const char*, char*)>
napi_value FnYespowerFixed80(napi_env env, napi_callback_info info) {
    const uint8_t* data = nullptr;
    size_t len = 0;
    if (!GetInputBuffer(env, info, &data, &len)) return nullptr;
    if (len < 80) {
        napi_throw_range_error(env, nullptr, "yespower input Buffer must be at least 80 bytes");
        return nullptr;
    }
    uint8_t out[32] = {0};
    HashFn(reinterpret_cast<const char*>(data), reinterpret_cast<char*>(out));
    return MakeOutputBuffer(env, out);
}

napi_value FnYespowerR8G(napi_env env, napi_callback_info info) {
    const uint8_t* data = nullptr;
    size_t len = 0;
    if (!GetInputBuffer(env, info, &data, &len)) return nullptr;
    uint8_t out[32] = {0};
    yespower_0_5_R8G_hash(reinterpret_cast<const char*>(data), len, reinterpret_cast<char*>(out));
    return MakeOutputBuffer(env, out);
}

napi_value FnYespowerSugar(napi_env env, napi_callback_info info) {
    const uint8_t* data = nullptr;
    size_t len = 0;
    if (!GetInputBuffer(env, info, &data, &len)) return nullptr;
    uint8_t out[32] = {0};
    yespower_sugar_hash(reinterpret_cast<const char*>(data), reinterpret_cast<char*>(out), static_cast<uint32_t>(len));
    return MakeOutputBuffer(env, out);
}

void ExportFn(napi_env env, napi_value exports, const char* name, napi_callback cb) {
    napi_value fn = nullptr;
    napi_create_function(env, name, NAPI_AUTO_LENGTH, cb, nullptr, &fn);
    napi_set_named_property(env, exports, name, fn);
}

} // namespace

static napi_value Init(napi_env env, napi_value exports) {
    ExportFn(env, exports, "ghostrider", FnGhostRider);
    ExportFn(env, exports, "yespower", FnYespowerFixed80<yespower_hash>);
    ExportFn(env, exports, "yespower_0_5_R8", FnYespowerFixed80<yespower_0_5_R8_hash>);
    ExportFn(env, exports, "yespower_0_5_R8G", FnYespowerR8G);
    ExportFn(env, exports, "yespower_0_5_R16", FnYespowerFixed80<yespower_0_5_R16_hash>);
    ExportFn(env, exports, "yespower_0_5_R24", FnYespowerFixed80<yespower_0_5_R24_hash>);
    ExportFn(env, exports, "yespower_0_5_R32", FnYespowerFixed80<yespower_0_5_R32_hash>);
    ExportFn(env, exports, "yespower_sugar", FnYespowerSugar);
    ExportFn(env, exports, "yespower_ltncg", FnYespowerFixed80<yespower_ltncg_hash>);
    ExportFn(env, exports, "yespower_tide", FnYespowerFixed80<yespower_tide_hash>);
    ExportFn(env, exports, "yespower_r16", FnYespowerFixed80<yespower_r16_hash>);
    return exports;
}

NAPI_MODULE(NODE_GYP_MODULE_NAME, Init)
