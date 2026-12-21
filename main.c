#define MINIAUDIO_IMPLEMENTATION
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <wincrypt.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <wininet.h>
#include <wincrypt.h>
#include <winreg.h>
#include <process.h>
#include <locale.h>
#include <shellapi.h>
#include <pthread.h>
#include <commdlg.h>
#include <initguid.h>
#include <shlobj.h>
#include <wchar.h>
#include <knownfolders.h>

// #define SystemFunction036 NTAPI SystemFunction036
// #define RtlGenRandom SystemFunction036
BOOLEAN WINAPI RtlGenRandom(PVOID RandomBuffer, ULONG RandomBufferLength);


typedef void* wolfSSL_custom_ext_add_cb;
typedef void* wolfSSL_custom_ext_free_cb;
typedef void* wolfSSL_custom_ext_parse_cb;

#include "wolfssl/options.h"
#include "wolfssl/ssl.h"
#include "wolfssl/wolfcrypt/ecc.h"
#include "wolfssl/wolfcrypt/sha512.h"
#include "wolfssl/wolfcrypt/sha256.h"
#include "wolfssl/wolfcrypt/asn.h"

// #define MINIAUDIO_IMPLEMENTATION
// #include "kal/curl.h"


#include "zlib/zlib.h"
#include "zlib/zconf.h"

#include "opus/opus.h"
#include "other/miniaudio.h"

#include "other/sqlite3.h"

#include "other/uthash.h"

#include "argon2.h"

#define COBJMACROS
#include <d3d11.h>      
#include <d3dcompiler.h>

#include "dcimgui/dcimgui.h"
#include "dcimgui/dcimgui_impl_win32.h"
#include "dcimgui/dcimgui_impl_dx11.h"

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <math.h>
#include <tchar.h>
#include <string.h>


#define JSMN_IMPLEMENTATION
#define JSMN_HEADER
#include "other/jsmn.h"

// #include "wrslog.h"

#include "zipcord2.h"

#define STB_IMAGE_IMPLEMENTATION
#include "other/stb_image.h"

#include "icons.h"
#include "vector.h"

#include "main.h"

#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "crypt32.lib")

#define NICK_LEN 32
const char* BLOB_PATH = "C:\\Klei\\DoNotOpen";
const wchar_t* WCHART_PATH = L"C:\\Klei\\DoNotOpen";

#ifndef MAX_PATH
#define MAX_PATH 1024
#endif
#define ITID ImTextureRef
#define ImVec2(x, y) ((ImVec2){x, y})
#define imu32(r, g, b, a) ((ImU32){r, g, b, a})
#define ImVec4(x, y, a, b) ((ImVec4){x, y, a, b})
#define IT(x) ((ImTextureRef){ ._TexID = (ImTextureID)x, ._TexData = NULL })
#define YA_LINK "https://disk.yandex.ru/i/cvgt2udewF2JiQ"

#define TO_IMGUI_COLOR(R, G, B, A) \
		(((ImU32)((A)*255.0f)) << 24) | \
		(((ImU32)((B)*255.0f)) << 16) | \
		(((ImU32)((G)*255.0f)) << 8)  | \
		((ImU32)((R)*255.0f))

static ID3D11Device*            g_pd3dDevice           = NULL;
static ID3D11DeviceContext*     g_pd3dDeviceContext    = NULL;
static IDXGISwapChain*          g_pSwapChain           = NULL;
static ID3D11RenderTargetView*  g_mainRenderTargetView = NULL;
bool CreateDeviceD3D(HWND hWnd);
void CleanupDeviceD3D();
void CreateRenderTarget();
void CleanupRenderTarget();
LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
extern LRESULT cImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
typedef enum { CB_TEXT, CB_NONE, CB_IMAGE, CB_FILE } CBType;
extern char _binary_museo_ttf_start[];
extern char _binary_museo_ttf_end[];

extern char _binary_md3_ttf_start[];
extern char _binary_md3_ttf_end[];

extern char* _sas(char from[], unsigned short s);
extern char* _sis(char from[], unsigned short s);

typedef struct {
    sqlite3_stmt *save_me;
    sqlite3_stmt *save_user;
    sqlite3_stmt *save_chat;
    sqlite3_stmt *save_msg;

    sqlite3_stmt *get_me;
    sqlite3_stmt *get_user_by_uid;
    sqlite3_stmt *get_user_by_name;
    sqlite3_stmt *get_chat_by_cid;
    sqlite3_stmt *get_chat_by_name;
    sqlite3_stmt *get_msgs_by_cid;
    sqlite3_stmt *get_msgs_by_name;
	
    sqlite3_stmt *delete_msg_by_mid;
    sqlite3_stmt *delete_msgs_by_cid;
    sqlite3_stmt *delete_user_by_uid;	
} STMTS;
STMTS stmts;

typedef enum {MT_TEXT, MT_PHOTO, MT_DOC, MT_VIDEO} MT_T;

typedef struct {
	uint32_t mid;        // айди сообщения
	uint32_t cid;        // айди чата
	uint32_t uid;        // айди юзера
	bool dost;           // доставлено ли сообщение
	char time[32];       // время с датой (ISO timestamp помещается целиком)
	union{               // тут может быть только одна из трех строк, шоб меньше памяти жрало
		char* text;      // текст до 4кб 
		struct{
			ITID img_ptr;// указатель на фото
			double w, h;
		} image;
	} ctnt;
	MT_T type;           // тип сообщения, чтобы правильно и быстро извлекать содержимое 
} msg;

typedef struct {
	uint32_t cid;        // айди чата
	char name[NICK_LEN]; // название чата
	ITID ava_ptr;       // указатель на аватарку чата
	uint32_t* usrs;      // айди юзеров, кроме своего vec_free()
	uint32_t uc;         // колво юзеров
	size_t ns;           // кол-во непрочитанных
	char buf[4096];      // буффер для ввода сообщения (шоб сохранялось между чатами)
	uint32_t lmid;	     // айди последнего сообщения
	float offset;
	bool ls;             // это лс?
	UT_hash_handle hh;   // для хэштаблицы
	char obn[16];        // obn
} chat;

typedef struct {
	char name[NICK_LEN]; // имя юзера
	uint32_t uid;        // айди юзера
	bool ver;            // важный бумажный
	ITID ava_ptr;       //	указатель на аватарку
	UT_hash_handle hh;   // для хэштаблицы
	char obn[16];        // obn
} user; 

typedef enum { SOCK_TEXT, SOCK_SYSTEM, SOCK_MEDIA, SOCK_AUDIO, SOCK_MAX } SocketType;

typedef struct {
	char name[NICK_LEN]; // имя
	uint32_t uid;        // айди юзера
	unsigned char* hash; // хэш пароля / Argon2 encoded string
    size_t hash_len;     // фактическая длина PASSW в БД
	float r;             // углы
	ITID  ava_ptr;       // указатель на аватарку
	bool ver;            // важный бумажный
	char obn[16];        // дата и время синхронизации с сервером
	bool reg;            // в реге?
	bool set;            // в настройках?
	bool con;            // в консоли?
	STMTS stmts;         // запросы в бд
	sqlite3* db;         // сама бд
	int w,h;             // размеры фото
	char* bdu_uuid;      // uuid
} me;

me gm = {0};

static char* dup_cstr_n(const char* src, size_t len) {
    if (!src) return NULL;
    if (len == SIZE_MAX) return NULL;
    char* dst = (char*)malloc(len + 1);
    if (!dst) return NULL;
    memcpy(dst, src, len);
    dst[len] = '\0';
    return dst;
}

static ID3D11ShaderResourceView* srv_from_tex(ImTextureRef tex) {
    return (ID3D11ShaderResourceView*)(uintptr_t)tex._TexID;
}


void zcbeui_adduser(user* u, user* us){ // добавить юзера в хэштаблицу юзеров чата для быстрого поиска и использования аватарок
	HASH_ADD(hh, us, uid, sizeof(size_t), u);
}

user* zcbeui_finduser(user* u, user* us, size_t* uid){ // найти юзера в эхтаблице по айди
	HASH_FIND(hh, us, uid, sizeof(size_t), u);
	return u;
}

// надо сделать удаление юзеров из хэштаблицы

unsigned char* V_gffp(void) { /* TODO: implement file loading; no data is returned yet. */
    return NULL;
}

char* str_replace(const char* orig, const char* rep, const char* with) {
    if (!orig || !rep) return NULL;
    if (!with) with = "";
    
    size_t len_rep = strlen(rep);
    if (len_rep == 0) return NULL;
    size_t len_with = strlen(with);
    
    // Считаем количество вхождений
    int count = 0;
    const char* ins = orig;
    while ((ins = strstr(ins, rep)) != NULL) {
        count++;
        ins += len_rep;
    }
    
    // Безопасный расчет новой длины (без ухода size_t в минус)
    size_t new_len = strlen(orig);
    if (len_with >= len_rep) {
        new_len += (len_with - len_rep) * (size_t)count;
    } else {
        new_len -= (len_rep - len_with) * (size_t)count;
    }
    
    char* result = malloc(new_len + 1);
    if (!result) return NULL;
    
    char* tmp = result;
    const char* p = orig;
    while (count--) {
        ins = strstr(p, rep);
        size_t len_front = ins - p;
        
        // Копируем текст до вхождения тега
        memcpy(tmp, p, len_front);
        tmp += len_front;
        
        // Копируем заменяющую строку
        strcpy(tmp, with);
        tmp += len_with;
        
        p = ins + len_rep;
    }
    // Копируем оставшуюся часть строки
    strcpy(tmp, p);
    
    return result;
}

char* V_lj(const char* filepath, const char* server, const char* uuid, uint32_t uid) {
    if (!filepath || !server || !uuid) return NULL;

    FILE* file = fopen(filepath, "rb");
    if (!file) return NULL;

    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);

    if (length <= 0) {
        fclose(file);
        return NULL;
    }

    char* template_buf = (char*)malloc(length + 1);
    if (!template_buf) { 
        fclose(file); 
        return NULL; 
    }

    size_t read_bytes = fread(template_buf, 1, length, file);
    template_buf[read_bytes] = '\0';
    fclose(file);

    char uid_str[32];
    snprintf(uid_str, sizeof(uid_str), "%u", uid);

    // Шаг 1: замена SERVER
    char* s1 = str_replace(template_buf, "-=SERVER=-", server);
    char* base1 = s1 ? s1 : template_buf;

    // Шаг 2: замена UUID (работаем с тем, что получилось на шаге 1)
    char* s2 = str_replace(base1, "-=UUID=-", uuid);
    char* base2 = s2 ? s2 : base1;

    // Шаг 3: замена UID
    char* result_json = str_replace(base2, "-=UID=-", uid_str);

    // Корректная очистка временной памяти
    if (s1) free(s1);
    if (s2) free(s2);
    free(template_buf);

    return result_json; // Внимание: вызывающий код должен сделать free(result_json)
}

static int gr(BYTE *buffer, ULONG size) {
    return RtlGenRandom(buffer, size) ? 0 : 1;
}

char* argn(const char *password) {
    if (password == NULL) return NULL;

    // Настройки Argon2id
    uint32_t t_cost = 3;        // 3 итерации
    uint32_t m_cost = 65536;    // 64 MB памяти
    uint32_t parallelism = 2;   // 2 потока
    size_t salt_len = 16;
    size_t hash_len = 32;

    // Генерация соли
    unsigned char salt[16];
    if (gr(salt, sizeof(salt)) != 0) {
        fprintf(stderr, "WINAPI gen rand error\n");
        return NULL;
    }

    // Расчет длины и выделение памяти под хэш
    size_t encoded_len = argon2_encodedlen(t_cost, m_cost, parallelism, salt_len, hash_len, Argon2_id);
    char *encoded_hash = (char*)malloc(encoded_len);
    if (encoded_hash == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return NULL;
    }

    // Хэширование
    int rc = argon2id_hash_encoded(t_cost, m_cost, parallelism, 
                                  password, strlen(password), 
                                  salt, salt_len, 
                                  hash_len, encoded_hash, encoded_len);
    
    if (rc != ARGON2_OK) {
        fprintf(stderr, "Argon2 error: %s\n", argon2_error_message(rc));
        free(encoded_hash);
        return NULL;
    }

    return encoded_hash;
}

wchar_t* V_c2w(const char* a) {
    if (!a) return NULL;
    
    int size = MultiByteToWideChar(CP_UTF8, 0, a, -1, NULL, 0);
    if (size <= 0) return NULL;
    
    wchar_t* aa = (wchar_t*)malloc(size * sizeof(wchar_t));
    if (!aa) return NULL;
    
    MultiByteToWideChar(CP_UTF8, 0, a, -1, aa, size);
    return aa;
} // free()

wchar_t* V_cibp(const uint32_t a, bool user) {
    // 11 байт под максимальный uint32 (10 знаков + '\0') + 2 байта под "\\u" или "\\c"
    size_t buf_size = strlen(BLOB_PATH) + 13; 
    char* b = (char*)malloc(buf_size);
    if (!b) return NULL;

    if (user) {
        snprintf(b, buf_size, "%s\\u%u", BLOB_PATH, a);
    } else {
        snprintf(b, buf_size, "%s\\c%u", BLOB_PATH, a);
    }

    wchar_t* bb = V_c2w(b);
    free(b); // Исправлено: освобождаем временный clean-text буфер
    return bb;
} // обязательно free()

wchar_t* V_cmc(const uint32_t a, bool image) {
    HRESULT cohr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    bool must_uninitialize = SUCCEEDED(cohr); /* S_OK and S_FALSE both require CoUninitialize. */
    if (FAILED(cohr) && cohr != RPC_E_CHANGED_MODE) return NULL;

    PWSTR path = NULL;
    HRESULT hr = SHGetKnownFolderPath(&FOLDERID_Downloads, 0, NULL, &path);
    if (FAILED(hr) || !path) {
        if (path) CoTaskMemFree(path);
        if (must_uninitialize) CoUninitialize();
        return NULL;
    }

    size_t path_len = wcslen(path);
    if (path_len > SIZE_MAX - 13) {
        CoTaskMemFree(path);
        if (must_uninitialize) CoUninitialize();
        return NULL;
    }

    size_t capacity = path_len + 13; /* slash + prefix + up to 10 digits + NUL */
    wchar_t* result = (wchar_t*)malloc(capacity * sizeof(wchar_t));
    if (result) {
        int written = swprintf(result, capacity, L"%ls\\%lc%u", path, image ? L'i' : L'd', a);
        if (written < 0 || (size_t)written >= capacity) {
            free(result);
            result = NULL;
        }
    }

    CoTaskMemFree(path);
    if (must_uninitialize) CoUninitialize();
    return result; /* caller owns the buffer and must free it */
} // free()

unsigned char* V_i2b(void* texture_handle, int* out_width, int* out_height, size_t* out_size) {
    if (out_width) *out_width = 0;
    if (out_height) *out_height = 0;
    if (out_size) *out_size = 0;
    if (!texture_handle || !out_width || !out_height || !out_size ||
        !g_pd3dDevice || !g_pd3dDeviceContext) return NULL;

    ID3D11ShaderResourceView* srv = (ID3D11ShaderResourceView*)texture_handle;
    ID3D11Resource* resource = NULL;
    ID3D11ShaderResourceView_GetResource(srv, &resource); /* COM method returns void. */
    if (!resource) return NULL;

    ID3D11Texture2D* texture = NULL;
    HRESULT hr = ID3D11Resource_QueryInterface(resource, &IID_ID3D11Texture2D, (void**)&texture);
    ID3D11Resource_Release(resource);
    if (FAILED(hr) || !texture) return NULL;

    D3D11_TEXTURE2D_DESC desc;
    ID3D11Texture2D_GetDesc(texture, &desc);
    if (desc.Width == 0 || desc.Height == 0 ||
        desc.Format != DXGI_FORMAT_R8G8B8A8_UNORM || desc.SampleDesc.Count != 1 ||
        (size_t)desc.Width > SIZE_MAX / 4u ||
        (size_t)desc.Height > SIZE_MAX / ((size_t)desc.Width * 4u)) {
        ID3D11Texture2D_Release(texture);
        return NULL;
    }

    size_t row_bytes = (size_t)desc.Width * 4u;
    size_t total_bytes = row_bytes * (size_t)desc.Height;

    D3D11_TEXTURE2D_DESC staging_desc = desc;
    staging_desc.Usage = D3D11_USAGE_STAGING;
    staging_desc.BindFlags = 0;
    staging_desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    staging_desc.MiscFlags = 0;

    ID3D11Texture2D* staging = NULL;
    hr = ID3D11Device_CreateTexture2D(g_pd3dDevice, &staging_desc, NULL, &staging);
    if (FAILED(hr) || !staging) {
        ID3D11Texture2D_Release(texture);
        return NULL;
    }

    ID3D11DeviceContext_CopyResource(g_pd3dDeviceContext,
        (ID3D11Resource*)staging, (ID3D11Resource*)texture);

    D3D11_MAPPED_SUBRESOURCE mapped;
    hr = ID3D11DeviceContext_Map(g_pd3dDeviceContext, (ID3D11Resource*)staging,
        0, D3D11_MAP_READ, 0, &mapped);

    unsigned char* pixels = NULL;
    if (SUCCEEDED(hr)) {
        pixels = (unsigned char*)malloc(total_bytes);
        if (pixels) {
            const unsigned char* src = (const unsigned char*)mapped.pData;
            for (UINT y = 0; y < desc.Height; ++y) {
                memcpy(pixels + (size_t)y * row_bytes,
                       src + (size_t)y * mapped.RowPitch, row_bytes);
            }
            *out_width = (int)desc.Width;
            *out_height = (int)desc.Height;
            *out_size = total_bytes;
        }
        ID3D11DeviceContext_Unmap(g_pd3dDeviceContext, (ID3D11Resource*)staging, 0);
    }

    ID3D11Texture2D_Release(staging);
    ID3D11Texture2D_Release(texture);
    return pixels;
}

// надо на wchar_t  переверсти + stbi_load_from_file сделать, чтобы киррилицу воспринимал
bool V_liff(const wchar_t* filename, ID3D11ShaderResourceView** out_srv,
            int* out_width, int* out_height) {
    if (out_srv) *out_srv = NULL;
    if (out_width) *out_width = 0;
    if (out_height) *out_height = 0;
    if (!filename || !out_srv || !out_width || !out_height || !g_pd3dDevice) return false;

    FILE* file = _wfopen(filename, L"rb");
    if (!file) return false;

    int image_width = 0, image_height = 0;
    unsigned char* image_data = stbi_load_from_file(file, &image_width, &image_height, NULL, 4);
    fclose(file); /* stbi_load_from_file does not close the FILE* supplied by caller. */
    if (!image_data || image_width <= 0 || image_height <= 0 ||
        image_width > (int)D3D11_REQ_TEXTURE2D_U_OR_V_DIMENSION ||
        image_height > (int)D3D11_REQ_TEXTURE2D_U_OR_V_DIMENSION ||
        image_width > INT_MAX / 4) {
        if (image_data) stbi_image_free(image_data);
        return false;
    }

    D3D11_TEXTURE2D_DESC desc = {0};
    desc.Width = (UINT)image_width;
    desc.Height = (UINT)image_height;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

    D3D11_SUBRESOURCE_DATA data = {0};
    data.pSysMem = image_data;
    data.SysMemPitch = (UINT)(image_width * 4);

    ID3D11Texture2D* texture = NULL;
    HRESULT hr = ID3D11Device_CreateTexture2D(g_pd3dDevice, &desc, &data, &texture);
    stbi_image_free(image_data);
    if (FAILED(hr) || !texture) return false;

    D3D11_SHADER_RESOURCE_VIEW_DESC srv_desc = {0};
    srv_desc.Format = desc.Format;
    srv_desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    srv_desc.Texture2D.MipLevels = 1;

    hr = ID3D11Device_CreateShaderResourceView(g_pd3dDevice,
        (ID3D11Resource*)texture, &srv_desc, out_srv);
    ID3D11Texture2D_Release(texture);
    if (FAILED(hr)) {
        *out_srv = NULL;
        return false;
    }

    *out_width = image_width;
    *out_height = image_height;
    return true;
}

bool V_lifm(const unsigned char* data, size_t len, ID3D11ShaderResourceView** out_srv,
            int* out_width, int* out_height) {
    if (out_srv) *out_srv = NULL;
    if (out_width) *out_width = 0;
    if (out_height) *out_height = 0;
    if (!data || len == 0 || len > INT_MAX || !out_srv || !out_width ||
        !out_height || !g_pd3dDevice) return false;

    int image_width = 0, image_height = 0;
    unsigned char* image_data = stbi_load_from_memory(data, (int)len,
        &image_width, &image_height, NULL, 4);
    if (!image_data || image_width <= 0 || image_height <= 0 ||
        image_width > (int)D3D11_REQ_TEXTURE2D_U_OR_V_DIMENSION ||
        image_height > (int)D3D11_REQ_TEXTURE2D_U_OR_V_DIMENSION ||
        image_width > INT_MAX / 4) {
        if (image_data) stbi_image_free(image_data);
        return false;
    }

    D3D11_TEXTURE2D_DESC desc = {0};
    desc.Width = (UINT)image_width;
    desc.Height = (UINT)image_height;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

    D3D11_SUBRESOURCE_DATA data_desc = {0};
    data_desc.pSysMem = image_data;
    data_desc.SysMemPitch = (UINT)(image_width * 4);

    ID3D11Texture2D* texture = NULL;
    HRESULT hr = ID3D11Device_CreateTexture2D(g_pd3dDevice, &desc, &data_desc, &texture);
    stbi_image_free(image_data);
    if (FAILED(hr) || !texture) return false;

    D3D11_SHADER_RESOURCE_VIEW_DESC srv_desc = {0};
    srv_desc.Format = desc.Format;
    srv_desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    srv_desc.Texture2D.MipLevels = 1;

    hr = ID3D11Device_CreateShaderResourceView(g_pd3dDevice,
        (ID3D11Resource*)texture, &srv_desc, out_srv);
    ID3D11Texture2D_Release(texture);
    if (FAILED(hr)) {
        *out_srv = NULL;
        return false;
    }

    *out_width = image_width;
    *out_height = image_height;
    return true;
}


char* V_rf(const char* filepath) {
	printf("v_rf nachalo");
    FILE* file = fopen(filepath, "rb");
    if (!file) {
        printf("Ошибка: не удалось открыть файл %s\n", filepath);
        return NULL;
    }

    // Определяем размер файла
    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return NULL;
    }
    long length = ftell(file);
    if (length < 0) {
        fclose(file);
        return NULL;
    }
    if (fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);
        return NULL;
    }

    // Выделяем память под размер файла + 1 для '\0'
    char* buffer = (char*)malloc(length + 1);
    if (!buffer) {
        printf("Ошибка: не удалось выделить память\n");
        fclose(file);
        return NULL;
    }

    // Считываем строго не больше, чем размер буфера
    size_t bytes_read = fread(buffer, 1, length, file);
    
    // Гарантируем нуль-терминатор в конце реально прочитанных данных
    buffer[bytes_read] = '\0'; 

    fclose(file);
    return buffer;
}

char* V_b64e(const unsigned char* src_bytes, size_t src_len, size_t* out_str_len) {
    if (!src_bytes || src_len == 0) return NULL;

    DWORD dest_ch_count = 0;
    
    // Флаг CRYPT_STRING_BASE64 гарантирует чистый Base64 без переносов строк (\r\n)
    DWORD flags = CRYPT_STRING_BASE64 | CRYPT_STRING_NOCRLF;

    // 1. Первый вызов: узнаем необходимый размер буфера (в символах)
    if (!CryptBinaryToStringA(src_bytes, (DWORD)src_len, flags, NULL, &dest_ch_count)) {
        return NULL;
    }

    // 2. Выделяем память под строку (размер в байтах равен числу символов для ASCII)
    char* b64_str = (char*)malloc(dest_ch_count);
    if (!b64_str) return NULL;

    // 3. Второй вызов: кодируем данные в выделенный буфер
    if (!CryptBinaryToStringA(src_bytes, (DWORD)src_len, flags, b64_str, &dest_ch_count)) {
        free(b64_str);
        return NULL;
    }

    if (out_str_len) {
        *out_str_len = (size_t)dest_ch_count; // Минус завершающий '\0'
    }

    return b64_str;
} //free()

unsigned char* V_b64d(const char* b64_str, size_t* out_bytes_len) {
    if (!b64_str) return NULL;

    DWORD dest_byte_count = 0;
    DWORD skip_chars = 0;
    DWORD out_flags = 0;

    // 1. Первый вызов: узнаем необходимый размер бинарного буфера (в байтах)
    if (!CryptStringToBinaryA(b64_str, 0, CRYPT_STRING_BASE64, NULL, &dest_byte_count, &skip_chars, &out_flags)) {
        return NULL;
    }

    // 2. Выделяем память под сырые байты
    unsigned char* raw_bytes = (unsigned char*)malloc(dest_byte_count);
    if (!raw_bytes) return NULL;

    // 3. Второй вызов: декодируем строку в байты
    if (!CryptStringToBinaryA(b64_str, 0, CRYPT_STRING_BASE64, raw_bytes, &dest_byte_count, &skip_chars, &out_flags)) {
        free(raw_bytes);
        return NULL;
    }

    if (out_bytes_len) {
        *out_bytes_len = (size_t)dest_byte_count;
    }

    return raw_bytes;
} // free()

unsigned char* V_cu2c(chat* c) {
    if (!c) return NULL;
    size_t count = c->usrs ? vec_size(c->usrs) : 0;
    if (count > (SIZE_MAX - 1) / 11) return NULL;

    size_t capacity = count * 11 + 1; /* 10 decimal digits + optional '=' + NUL */
    unsigned char* result = (unsigned char*)malloc(capacity);
    if (!result) return NULL;

    size_t used = 0;
    result[0] = '\0';
    for (size_t i = 0; i < count; ++i) {
        int written = snprintf((char*)result + used, capacity - used,
            i == 0 ? "%u" : "=%u", (unsigned)c->usrs[i]);
        if (written < 0 || (size_t)written >= capacity - used) {
            free(result);
            return NULL;
        }
        used += (size_t)written;
    }
    return result;
} // free()

uint32_t* V_luim(const char* in, size_t* count_out) {
    if (count_out) *count_out = 0;
    if (!in || !count_out || !*in) return NULL;

    size_t count = 1;
    for (const char* p = in; *p; ++p) {
        if (*p == '=') {
            if (count == SIZE_MAX) return NULL;
            ++count;
        }
    }
    if (count > SIZE_MAX / sizeof(uint32_t)) return NULL;

    uint32_t* values = (uint32_t*)malloc(count * sizeof(uint32_t));
    if (!values) return NULL;

    const char* p = in;
    for (size_t i = 0; i < count; ++i) {
        if (*p < '0' || *p > '9') { free(values); return NULL; }
        char* end = NULL;
        unsigned long long value = strtoull(p, &end, 10);
        if (end == p || value > UINT32_MAX || (*end != '=' && *end != '\0')) {
            free(values);
            return NULL;
        }
        values[i] = (uint32_t)value;
        if (i + 1 < count) {
            if (*end != '=') { free(values); return NULL; }
            p = end + 1;
            if (!*p) { free(values); return NULL; }
        } else if (*end != '\0') {
            free(values);
            return NULL;
        }
    }

    *count_out = count;
    return values;
} // free()

// size_t Inet::curl_write_cb(void* contents, size_t size, size_t nmemb, std::string* out) {
//     size_t total = size * nmemb;
//     out->append(static_cast<char*>(contents), total);
//     return total;
// }

// std::string Inet::fetch_server_address() {
//     CURL* curl = curl_easy_init();
//     if (!curl) return "";
//     std::string response;
//     curl_easy_setopt(curl, CURLOPT_URL, "https://api.jsonbin.io/v3/b/698b3111ae596e708f20064a");
//     curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, curl_write_cb);
//     curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
//     curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5L);

//     struct curl_slist* headers = nullptr;
//     headers = curl_slist_append(headers, "x-access-key: $2a$10$h5aritiqbmvxqzitousr0e8t3zcpl.10zhkcarhjc26ju7xazkody");
//     curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

//     CURLcode res = curl_easy_perform(curl);
//     curl_slist_free_all(headers);
//     curl_easy_cleanup(curl);

//     if (res != CURLE_OK) return "";
//     try {
//         json j = json::parse(response);
//         return j["record"]["s"].get<std::string>();
//     }
//     catch (...) {
//         return "";
//     }
// }


static char* http_get(const char* url) {
    HINTERNET hInternet = InternetOpenA("ZipcordClient/1.0", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
    if (!hInternet) return NULL;

    DWORD flags = INTERNET_FLAG_RELOAD | INTERNET_FLAG_SECURE | INTERNET_FLAG_NO_CACHE_WRITE;
    HINTERNET hConnect = InternetOpenUrlA(hInternet, url, NULL, 0, flags, 0);
    if (!hConnect) {
        InternetCloseHandle(hInternet);
        return NULL;
    }

    size_t capacity = 2048;
    size_t total_read = 0;
    char* buffer = (char*)malloc(capacity);
    if (!buffer) {
        InternetCloseHandle(hConnect);
        InternetCloseHandle(hInternet);
        return NULL;
    }

    DWORD bytes_read = 0;
    char chunk[512];

    while (InternetReadFile(hConnect, chunk, sizeof(chunk), &bytes_read) && bytes_read > 0) {
        if (total_read + bytes_read + 1 > capacity) {
            capacity *= 2;
            char* new_buf = (char*)realloc(buffer, capacity);
            if (!new_buf) {
                free(buffer);
                InternetCloseHandle(hConnect);
                InternetCloseHandle(hInternet);
                return NULL;
            }
            buffer = new_buf;
        }
        memcpy(buffer + total_read, chunk, bytes_read);
        total_read += bytes_read;
    }

    buffer[total_read] = '\0';

    InternetCloseHandle(hConnect);
    InternetCloseHandle(hInternet);

    return buffer; // Требует free()
}
 
char* V_gsip(const char* public_link) {
    char api_url[1024];
    snprintf(api_url, sizeof(api_url), 
             "https://cloud-api.yandex.net/v1/disk/public/resources/download?public_key=%s", 
             public_link);

    char* api_response = http_get(api_url);
    if (!api_response) return NULL;

    char* href_start = strstr(api_response, "\"href\":\"");
    if (!href_start) {
        free(api_response);
        return NULL;
    }
    href_start += 8;

    char* href_end = strchr(href_start, '"');

    if (!href_end) {
        free(api_response);
        return NULL;
    }

    size_t raw_len = href_end - href_start;
    char* download_url = (char*)malloc(raw_len + 1);
    if (!download_url) {
        free(api_response);
        return NULL;
    }

    // Заменяем '\/' на '/' для корректного URL
    size_t j = 0;
    for (size_t i = 0; i < raw_len; i++) {
        if (href_start[i] == '\\' && href_start[i + 1] == '/') {
            continue; // Пропускаем обратный слеш
        }
        download_url[j++] = href_start[i];
    }
    download_url[j] = '\0';
    free(api_response);

    char* config_json = http_get(download_url);
    free(download_url);

    return config_json;
}


void process_tcp_data(const unsigned char* data, int length){
	
}

void process_udp_data(const unsigned char* data, int length){
	
}


int BD_init(sqlite3* db) {
    int rc;
    sqlite3_exec(db, "PRAGMA page_size = 4096;", NULL, NULL, NULL);
    sqlite3_exec(db, "PRAGMA journal_mode = WAL;", NULL, NULL, NULL);
    sqlite3_exec(db, "PRAGMA synchronous = 1;", NULL, NULL, NULL); 
    sqlite3_exec(db, "PRAGMA temp_store = MEMORY;", NULL, NULL, NULL);
    sqlite3_exec(db, "PRAGMA foreign_keys = ON;", NULL, NULL, NULL);
    sqlite3_busy_timeout(db, 3000);

    sqlite3_exec(db, "CREATE TABLE IF NOT EXISTS ME(NAME TEXT DEFAULT 'zc user', PASSW BLOB, UID INTEGER DEFAULT 0, VER BOOLEAN, OBN TEXT, AVA BLOB, BDU_UUID TEXT);", NULL, NULL, NULL);
    /* Migrate an older local DB. Duplicate-column error is harmless for an already migrated DB. */
    sqlite3_exec(db, "ALTER TABLE ME ADD COLUMN BDU_UUID TEXT;", NULL, NULL, NULL);
    sqlite3_exec(db, "CREATE TABLE IF NOT EXISTS USERS(NAME TEXT, UID INTEGER, VER BOOLEAN, AVA_PATH TEXT, OBN TEXT);", NULL, NULL, NULL);
    sqlite3_exec(db, "CREATE TABLE IF NOT EXISTS CHATS(NAME TEXT, CID INTEGER, MMBRS TEXT, LID INTEGER, AVA_PATH TEXT, OBN TEXT, LS BOOLEAN);", NULL, NULL, NULL);
    sqlite3_exec(db, "CREATE INDEX IF NOT EXISTS idx_users_uid ON USERS(UID);", NULL, NULL, NULL);
    sqlite3_exec(db, "CREATE INDEX IF NOT EXISTS idx_users_name ON USERS(NAME);", NULL, NULL, NULL);
    sqlite3_exec(db, "CREATE INDEX IF NOT EXISTS idx_chats_cid ON CHATS(CID);", NULL, NULL, NULL);
    sqlite3_exec(db, "CREATE INDEX IF NOT EXISTS idx_chats_name ON CHATS(NAME);", NULL, NULL, NULL);

	sqlite3_exec(db, "INSERT INTO ME (NAME, UID, VER) SELECT 'zc user', 0, 0 WHERE NOT EXISTS (SELECT 1 FROM ME);", NULL, NULL, NULL);

    // В MSGS вместо TEXT и MEDIA делим на CONTENT (текст или путь к файлу)
    sqlite3_exec(db, "CREATE TABLE IF NOT EXISTS MSGS("
                     "MID INTEGER, "
                     "UID INTEGER, "
                     "CID INTEGER, "
                     "CONTENT TEXT, "   // Текст сообщения ИЛИ путь к медиафайлу
                     "TYPE INTEGER, "  // 0 - текст, 1 - фото, 2 - файл, 3 - док
                     "TIME TEXT"
                     ");", NULL, NULL, NULL);

    // Составной индекс для эффективного скролла и сортировки
    sqlite3_exec(db, "CREATE INDEX IF NOT EXISTS idx_msgs_cid_mid ON MSGS(CID, MID);", NULL, NULL, NULL);

    // === СОХРАНЕНИЕ ===
    rc = sqlite3_prepare_v2(db, "UPDATE ME SET NAME=?, PASSW=?, UID=?, VER=?, OBN=?, AVA=?, BDU_UUID=? WHERE rowid=(SELECT rowid FROM ME LIMIT 1);", -1, &stmts.save_me, NULL);
    if (rc != SQLITE_OK) return rc;

    rc = sqlite3_prepare_v2(db, "INSERT OR REPLACE INTO USERS (NAME, UID, VER, OBN) VALUES (?, ?, ?, ?);", -1, &stmts.save_user, NULL);
    if (rc != SQLITE_OK) return rc;

    rc = sqlite3_prepare_v2(db, "INSERT OR REPLACE INTO CHATS (NAME, CID, MMBRS, LID, OBN, LS) VALUES (?, ?, ?, ?, ?, ?);", -1, &stmts.save_chat, NULL);
    if (rc != SQLITE_OK) return rc;

    rc = sqlite3_prepare_v2(db, "INSERT OR REPLACE INTO MSGS (MID, UID, CID, CONTENT, TYPE, TIME) VALUES (?, ?, ?, ?, ?, ?);", -1, &stmts.save_msg, NULL);
    if (rc != SQLITE_OK) return rc;

    // === ИЗВЛЕЧЕНИЕ ===
    rc = sqlite3_prepare_v2(db, "SELECT NAME, PASSW, UID, VER, OBN, AVA, BDU_UUID FROM ME LIMIT 1;", -1, &stmts.get_me, NULL);
    if (rc != SQLITE_OK) return rc;

    rc = sqlite3_prepare_v2(db, "SELECT NAME, VER, OBN FROM USERS WHERE UID = ?;", -1, &stmts.get_user_by_uid, NULL);
    if (rc != SQLITE_OK) return rc;

    rc = sqlite3_prepare_v2(db, "SELECT UID, VER, OBN FROM USERS WHERE NAME = ?;", -1, &stmts.get_user_by_name, NULL);
    if (rc != SQLITE_OK) return rc;

    rc = sqlite3_prepare_v2(db, "SELECT NAME, MMBRS, LID, OBN, LS FROM CHATS WHERE CID = ?;", -1, &stmts.get_chat_by_cid, NULL);
    if (rc != SQLITE_OK) return rc;

    rc = sqlite3_prepare_v2(db, "SELECT CID, MMBRS, LID, OBN, LS FROM CHATS WHERE NAME = ?;", -1, &stmts.get_chat_by_name, NULL);
    if (rc != SQLITE_OK) return rc;
    
    rc = sqlite3_prepare_v2(db, "SELECT MID, UID, CONTENT, TYPE, TIME FROM MSGS WHERE CID = ? ORDER BY MID ASC;", -1, &stmts.get_msgs_by_cid, NULL);
    if (rc != SQLITE_OK) return rc;

    // === УДАЛЕНИЕ ===
    rc = sqlite3_prepare_v2(db, "DELETE FROM MSGS WHERE MID = ?;", -1, &stmts.delete_msg_by_mid, NULL);
    if (rc != SQLITE_OK) return rc;

    rc = sqlite3_prepare_v2(db, "DELETE FROM MSGS WHERE CID = ?;", -1, &stmts.delete_msgs_by_cid, NULL);
    if (rc != SQLITE_OK) return rc;

    rc = sqlite3_prepare_v2(db, "DELETE FROM USERS WHERE UID = ?;", -1, &stmts.delete_user_by_uid, NULL);
    if (rc != SQLITE_OK) return rc;

    return SQLITE_OK;
}

void BD_off() {
    if (stmts.save_me) sqlite3_finalize(stmts.save_me);
    if (stmts.save_user) sqlite3_finalize(stmts.save_user);
    if (stmts.save_chat) sqlite3_finalize(stmts.save_chat);
    if (stmts.save_msg) sqlite3_finalize(stmts.save_msg);

    if (stmts.get_me) sqlite3_finalize(stmts.get_me);
    if (stmts.get_user_by_uid) sqlite3_finalize(stmts.get_user_by_uid);
    if (stmts.get_user_by_name) sqlite3_finalize(stmts.get_user_by_name);
    if (stmts.get_chat_by_cid) sqlite3_finalize(stmts.get_chat_by_cid);
    if (stmts.get_chat_by_name) sqlite3_finalize(stmts.get_chat_by_name);
    if (stmts.get_msgs_by_cid) sqlite3_finalize(stmts.get_msgs_by_cid);

    if (stmts.delete_msg_by_mid) sqlite3_finalize(stmts.delete_msg_by_mid);
    if (stmts.delete_msgs_by_cid) sqlite3_finalize(stmts.delete_msgs_by_cid);
    if (stmts.delete_user_by_uid) sqlite3_finalize(stmts.delete_user_by_uid);
    memset(&stmts, 0, sizeof(stmts));
}

void build_full_path(char* out_buf, size_t buf_size, const char* base_dir, const char* relative_path) {
    snprintf(out_buf, buf_size, "%s/%s", base_dir, relative_path);
}

int bd_save_me(const me* m) {
    if (!m || !stmts.save_me) return -1;

    int width = 0, height = 0;
    size_t image_size = 0;
    ID3D11ShaderResourceView* avatar_srv = srv_from_tex(m->ava_ptr);
    unsigned char* avatar_bytes = avatar_srv
        ? V_i2b(avatar_srv, &width, &height, &image_size) : NULL;

    if (m->hash_len > INT_MAX || image_size > INT_MAX) {
        free(avatar_bytes);
        return -1;
    }

    sqlite3_bind_text(stmts.save_me, 1, m->name, -1, SQLITE_TRANSIENT);
    sqlite3_bind_blob(stmts.save_me, 2, m->hash, (int)m->hash_len, SQLITE_TRANSIENT);
    sqlite3_bind_int64(stmts.save_me, 3, (sqlite3_int64)m->uid);
    sqlite3_bind_int(stmts.save_me, 4, m->ver ? 1 : 0);
    sqlite3_bind_text(stmts.save_me, 5, m->obn, -1, SQLITE_TRANSIENT);
    if (avatar_bytes) sqlite3_bind_blob(stmts.save_me, 6, avatar_bytes, (int)image_size, SQLITE_TRANSIENT);
    else sqlite3_bind_null(stmts.save_me, 6);
    sqlite3_bind_text(stmts.save_me, 7, m->bdu_uuid, -1, SQLITE_TRANSIENT);

    int rc = sqlite3_step(stmts.save_me);
    sqlite3_reset(stmts.save_me);
    sqlite3_clear_bindings(stmts.save_me);
    free(avatar_bytes);
    return rc == SQLITE_DONE ? 0 : -1;
}

int bd_save_user(const user* u){
    sqlite3_bind_text(stmts.save_user, 1, u->name, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmts.save_user, 2, u->uid);
    sqlite3_bind_int(stmts.save_user, 3, u->ver ? 1:0);
    sqlite3_bind_text(stmts.save_user, 4, u->obn , -1, SQLITE_TRANSIENT);  
    
    int rc = sqlite3_step(stmts.save_user);
    sqlite3_reset(stmts.save_user);
    sqlite3_clear_bindings(stmts.save_user);
    return (rc == SQLITE_DONE) ? 0 : -1;
}

int bd_save_msg(const msg* m) {
    if (!m || !stmts.save_msg) return -1;
    sqlite3_bind_int64(stmts.save_msg, 1, (sqlite3_int64)m->mid);
    sqlite3_bind_int64(stmts.save_msg, 2, (sqlite3_int64)m->uid);
    sqlite3_bind_int64(stmts.save_msg, 3, (sqlite3_int64)m->cid);

    wchar_t* media_path = NULL;
    if (m->type == MT_TEXT) {
        sqlite3_bind_text(stmts.save_msg, 4, m->ctnt.text ? m->ctnt.text : "", -1, SQLITE_TRANSIENT);
    } else {
        media_path = V_cmc(m->mid, m->type == MT_PHOTO);
        if (!media_path) {
            sqlite3_reset(stmts.save_msg);
            sqlite3_clear_bindings(stmts.save_msg);
            return -1;
        }
        sqlite3_bind_text16(stmts.save_msg, 4, media_path, -1, SQLITE_TRANSIENT);
    }

    sqlite3_bind_int(stmts.save_msg, 5, (int)m->type);
    sqlite3_bind_text(stmts.save_msg, 6, m->time, -1, SQLITE_TRANSIENT);
    int rc = sqlite3_step(stmts.save_msg);
    sqlite3_reset(stmts.save_msg);
    sqlite3_clear_bindings(stmts.save_msg);
    free(media_path);
    return rc == SQLITE_DONE ? 0 : -1;
}

int bd_save_chat(const chat* c) {
    if (!c || !stmts.save_chat) return -1;
    char* members = (char*)V_cu2c((chat*)c);
    if (!members) return -1;

    sqlite3_bind_text(stmts.save_chat, 1, c->name, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(stmts.save_chat, 2, (sqlite3_int64)c->cid);
    sqlite3_bind_text(stmts.save_chat, 3, members, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(stmts.save_chat, 4, (sqlite3_int64)c->lmid);
    sqlite3_bind_text(stmts.save_chat, 5, c->obn, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmts.save_chat, 6, c->ls ? 1 : 0);

    int rc = sqlite3_step(stmts.save_chat);
    sqlite3_reset(stmts.save_chat);
    sqlite3_clear_bindings(stmts.save_chat);
    free(members);
    return rc == SQLITE_DONE ? 0 : -1;
}

me bd_get_me(me* out_me) {
    me result = {0};
    if (!stmts.get_me) {
        if (out_me) *out_me = result;
        return result;
    }

    if (sqlite3_step(stmts.get_me) != SQLITE_ROW) {
        sqlite3_reset(stmts.get_me);
        sqlite3_clear_bindings(stmts.get_me);
        if (out_me) *out_me = result;
        return result;
    }

    const char* name = (const char*)sqlite3_column_text(stmts.get_me, 0);
    if (name) strncpy(result.name, name, NICK_LEN - 1);
    result.name[NICK_LEN - 1] = '\0';

    const void* hash = sqlite3_column_blob(stmts.get_me, 1);
    int hash_bytes = sqlite3_column_bytes(stmts.get_me, 1);
    if (hash && hash_bytes > 0) {
        result.hash = (unsigned char*)malloc((size_t)hash_bytes);
        if (result.hash) {
            memcpy(result.hash, hash, (size_t)hash_bytes);
            result.hash_len = (size_t)hash_bytes;
        }
    }

    result.uid = (uint32_t)sqlite3_column_int64(stmts.get_me, 2);
    result.ver = sqlite3_column_int(stmts.get_me, 3) != 0;

    const char* obn = (const char*)sqlite3_column_text(stmts.get_me, 4);
    if (obn) strncpy(result.obn, obn, sizeof(result.obn) - 1);
    result.obn[sizeof(result.obn) - 1] = '\0';

    const void* avatar_blob = sqlite3_column_blob(stmts.get_me, 5);
    int avatar_bytes = sqlite3_column_bytes(stmts.get_me, 5);
    if (avatar_blob && avatar_bytes > 0) {
        ID3D11ShaderResourceView* srv = NULL;
        if (V_lifm((const unsigned char*)avatar_blob, (size_t)avatar_bytes,
                   &srv, &result.w, &result.h)) {
            result.ava_ptr = IT(srv);
        }
    }

    const char* uuid = (const char*)sqlite3_column_text(stmts.get_me, 6);
    if (uuid) result.bdu_uuid = dup_cstr_n(uuid, strlen(uuid));

    sqlite3_reset(stmts.get_me);
    sqlite3_clear_bindings(stmts.get_me);
    if (out_me) *out_me = result;
    return result;
}

user bd_get_user_uid(uint32_t uid, user* uu){
    user u = {0};
    memset(&u, 0, sizeof(user));
    sqlite3_bind_int(stmts.get_user_by_uid, 1, uid);
        
    if (sqlite3_step(stmts.get_user_by_uid) != SQLITE_ROW) {
        sqlite3_reset(stmts.get_user_by_uid);
        sqlite3_clear_bindings(stmts.get_user_by_uid);
        if (uu) *uu = u;
        return u;
    }

    u.uid = uid;
    
    const char* name_txt = (const char*)sqlite3_column_text(stmts.get_user_by_uid, 0);
    if (name_txt) strncpy(u.name, name_txt, NICK_LEN - 1);
    u.name[NICK_LEN - 1] = '\0';
    
    u.ver = (sqlite3_column_int(stmts.get_user_by_uid, 1) == 1);
    
    const char* obn_txt = (const char*)sqlite3_column_text(stmts.get_user_by_uid, 2);
    if (obn_txt) strncpy(u.obn, obn_txt, 15);
    u.obn[15] = '\0';
    
    int w = 0, h = 0;
    wchar_t* a = V_cibp(uid, true);
    if (a) {
        ID3D11ShaderResourceView* srv = NULL;
        if (V_liff(a, &srv, &w, &h)) u.ava_ptr = IT(srv);
        free(a);
    }

    if (uu) *uu = u;
    
    sqlite3_reset(stmts.get_user_by_uid);
    sqlite3_clear_bindings(stmts.get_user_by_uid);
    return u;
}


user bd_get_user_name(char* name, user* uu){
    user u = {0};
    memset(&u, 0, sizeof(user));
    
    if (!name) return u; // Защита от передачи NULL-имени

    sqlite3_bind_text(stmts.get_user_by_name, 1, name, -1, SQLITE_TRANSIENT);
        
    if (sqlite3_step(stmts.get_user_by_name) != SQLITE_ROW) {
        sqlite3_reset(stmts.get_user_by_name);
        sqlite3_clear_bindings(stmts.get_user_by_name);
        if (uu) *uu = u;
        return u;
    }

    u.uid = sqlite3_column_int(stmts.get_user_by_name, 0);
    
    strncpy(u.name, name, NICK_LEN - 1);
    u.name[NICK_LEN - 1] = '\0';   
    
    u.ver = (sqlite3_column_int(stmts.get_user_by_name, 1) == 1);
    
    const char* obn_txt = (const char*)sqlite3_column_text(stmts.get_user_by_name, 2);
    if (obn_txt) strncpy(u.obn, obn_txt, 15);
    u.obn[15] = '\0';
    
    int w = 0, h = 0;
    wchar_t* a = V_cibp(u.uid, true);
    if (a) {
        ID3D11ShaderResourceView* srv = NULL;
        if (V_liff(a, &srv, &w, &h)) u.ava_ptr = IT(srv);
        free(a);
    }

    if (uu) *uu = u;
    
    sqlite3_reset(stmts.get_user_by_name);
    sqlite3_clear_bindings(stmts.get_user_by_name);
    return u;
}

chat bd_get_chat_cid(uint32_t cid, chat* cc){
    chat c = {0};
    memset(&c, 0, sizeof(chat));

    // ИСПРАВЛЕНО: Был ошибочно указан stmts.get_msgs_by_cid вместо get_chat_by_cid
    sqlite3_bind_int(stmts.get_chat_by_cid, 1, cid);
    
    if (sqlite3_step(stmts.get_chat_by_cid) != SQLITE_ROW) {
        sqlite3_reset(stmts.get_chat_by_cid);
        sqlite3_clear_bindings(stmts.get_chat_by_cid);
        if (cc) *cc = c;
        return c;
    }

    const char* name_txt = (const char*)sqlite3_column_text(stmts.get_chat_by_cid, 0);
    if (name_txt) strncpy(c.name, name_txt, NICK_LEN - 1);
    c.name[NICK_LEN - 1] = '\0';
    
    c.cid = cid;
    
    size_t ccc = 0;
    const char* mmbrs_txt = (const char*)sqlite3_column_text(stmts.get_chat_by_cid, 1);
    if (mmbrs_txt) c.usrs = V_luim((char*)mmbrs_txt, &ccc);
    c.uc = (uint32_t)ccc;
    
    c.lmid = sqlite3_column_int(stmts.get_chat_by_cid, 2);
    
    const char* obn_txt = (const char*)sqlite3_column_text(stmts.get_chat_by_cid, 3);
    if (obn_txt) strncpy(c.obn, obn_txt, 15);
    c.obn[15] = '\0';
    
    c.ls = (sqlite3_column_int(stmts.get_chat_by_cid, 4) == 1);
    
    wchar_t* a = V_cibp(c.cid, c.ls);
    if (a) {
        int w = 0, h = 0;
        ID3D11ShaderResourceView* srv = NULL;
        if (V_liff(a, &srv, &w, &h)) c.ava_ptr = IT(srv);
        free(a);
    }
    
    sqlite3_reset(stmts.get_chat_by_cid);
    sqlite3_clear_bindings(stmts.get_chat_by_cid);
    
    if (cc) *cc = c;
    return c;
}

chat bd_get_chat_name(char* name, chat* cc){
    chat c = {0};
    memset(&c, 0, sizeof(chat));
    
    if (!name) return c;

    // ИСПРАВЛЕНО: Был ошибочно указан stmts.get_msgs_by_name вместо get_chat_by_name
    sqlite3_bind_text(stmts.get_chat_by_name, 1, name, -1, SQLITE_TRANSIENT);
    
    if (sqlite3_step(stmts.get_chat_by_name) != SQLITE_ROW) {
        sqlite3_reset(stmts.get_chat_by_name);
        sqlite3_clear_bindings(stmts.get_chat_by_name);
        if (cc) *cc = c;
        return c;
    }

    strncpy(c.name, name, NICK_LEN - 1);
    c.name[NICK_LEN - 1] = '\0';
    
    c.cid = sqlite3_column_int(stmts.get_chat_by_name, 0);
    
    size_t ccc = 0;
    const char* mmbrs_txt = (const char*)sqlite3_column_text(stmts.get_chat_by_name, 1);
    if (mmbrs_txt) c.usrs = V_luim((char*)mmbrs_txt, &ccc);
    c.uc = (uint32_t)ccc;
    
    c.lmid = sqlite3_column_int(stmts.get_chat_by_name, 2);
    
    const char* obn_txt = (const char*)sqlite3_column_text(stmts.get_chat_by_name, 3);
    if (obn_txt) strncpy(c.obn, obn_txt, 15);
    c.obn[15] = '\0';
    
    c.ls = (sqlite3_column_int(stmts.get_chat_by_name, 4) == 1);
    
    wchar_t* a = V_cibp(c.cid, c.ls);
    if (a) {
        int w = 0, h = 0;
        ID3D11ShaderResourceView* srv = NULL;
        if (V_liff(a, &srv, &w, &h)) c.ava_ptr = IT(srv);
        free(a);
    }
    
    sqlite3_reset(stmts.get_chat_by_name);
    sqlite3_clear_bindings(stmts.get_chat_by_name);
    
    if (cc) *cc = c;
    return c;
}

int bd_get_msgs(sqlite3_stmt* stmt, uint32_t cid, msg* out_array,
                size_t max_count, size_t* out_count, const char* base_blob_dir) {
    (void)base_blob_dir; /* media files currently use V_cmc() naming */
    if (out_count) *out_count = 0;
    if (!stmt || !out_array || !out_count || max_count == 0) return -1;

    sqlite3_bind_int64(stmt, 1, (sqlite3_int64)cid);
    size_t count = 0;
    int step_rc = SQLITE_DONE;

    while (count < max_count && (step_rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        msg* item = &out_array[count];
        memset(item, 0, sizeof(*item));

        item->mid = (uint32_t)sqlite3_column_int64(stmt, 0);
        item->uid = (uint32_t)sqlite3_column_int64(stmt, 1);
        item->cid = cid;
        item->dost = true;
        item->type = (MT_T)sqlite3_column_int(stmt, 3);

        const unsigned char* content = sqlite3_column_text(stmt, 2);
        int content_bytes = sqlite3_column_bytes(stmt, 2);

        if (item->type == MT_PHOTO) {
            wchar_t* path = V_cmc(item->mid, true);
            if (path) {
                ID3D11ShaderResourceView* srv = NULL;
                int width = 0, height = 0;
                if (V_liff(path, &srv, &width, &height)) {
                    item->ctnt.image.img_ptr = IT(srv);
                    item->ctnt.image.w = (double)width;
                    item->ctnt.image.h = (double)height;
                }
                free(path);
            }
        } else {
            size_t bytes = content && content_bytes > 0 ? (size_t)content_bytes : 0;
            item->ctnt.text = dup_cstr_n(content ? (const char*)content : "", bytes);
            if (!item->ctnt.text) {
                *out_count = count;
                sqlite3_reset(stmt);
                sqlite3_clear_bindings(stmt);
                return -1;
            }
        }

        const char* time_text = (const char*)sqlite3_column_text(stmt, 4);
        if (time_text) {
            strncpy(item->time, time_text, sizeof(item->time) - 1);
            item->time[sizeof(item->time) - 1] = '\0';
        }
        ++count;
    }

    *out_count = count;
    sqlite3_reset(stmt);
    sqlite3_clear_bindings(stmt);
    return (step_rc == SQLITE_DONE || count == max_count) ? 0 : -1;
}

void bd_free_msgs(msg* items, size_t count) {
    if (!items) return;
    for (size_t i = 0; i < count; ++i) {
        if (items[i].type == MT_PHOTO) {
            ID3D11ShaderResourceView* srv = srv_from_tex(items[i].ctnt.image.img_ptr);
            if (srv) ID3D11ShaderResourceView_Release(srv);
        } else {
            free(items[i].ctnt.text);
        }
        memset(&items[i], 0, sizeof(items[i]));
    }
}

unsigned char* v_gii(void) {
    /* TODO: implement clipboard-image extraction. */
    return NULL;
}

CBType v_cbt(void) {
    if (!OpenClipboard(NULL)) return CB_NONE;

    CBType result = CB_NONE;
    if (IsClipboardFormatAvailable(CF_DIB) || IsClipboardFormatAvailable(CF_BITMAP)) {
        result = CB_IMAGE;
    } else if (IsClipboardFormatAvailable(CF_HDROP)) {
        result = CB_FILE;
    } else if (IsClipboardFormatAvailable(CF_UNICODETEXT) ||
               IsClipboardFormatAvailable(CF_TEXT)) {
        result = CB_TEXT;
    }

    CloseClipboard();
    return result;
}

wchar_t* v_gt(wchar_t* buffer, size_t max_len) {
    if (!buffer || max_len == 0) {
        return NULL;
    }
    
    buffer[0] = L'\0';

    if (!OpenClipboard(NULL)) {
        return buffer; 
    }

    if (IsClipboardFormatAvailable(CF_UNICODETEXT)) {
        HANDLE hData = GetClipboardData(CF_UNICODETEXT);
        if (hData != NULL) {
            wchar_t* pText = (wchar_t*)GlobalLock(hData);
            if (pText != NULL) {
                wcsncpy(buffer, pText, max_len - 1);
                buffer[max_len - 1] = L'\0';
                
                GlobalUnlock(hData);
            }
        }
    }
   
    CloseClipboard();
    
    return buffer;
}

unsigned char* v_gf(uint32_t* file_count, unsigned char* out_path, size_t max_len) {
    if (file_count) *file_count = 0;
    if (!file_count || !out_path || max_len == 0 || max_len > INT_MAX) return NULL;
    if (!OpenClipboard(NULL)) return NULL;

    unsigned char* result = NULL;
    if (IsClipboardFormatAvailable(CF_HDROP)) {
        HDROP drop = (HDROP)GetClipboardData(CF_HDROP);
        if (drop) {
            UINT count = DragQueryFileW(drop, 0xFFFFFFFF, NULL, 0);
            *file_count = count;
            if (count > 0) {
                UINT chars = DragQueryFileW(drop, 0, NULL, 0);
                wchar_t* path = (wchar_t*)malloc(((size_t)chars + 1) * sizeof(wchar_t));
                if (path) {
                    if (DragQueryFileW(drop, 0, path, chars + 1) == chars) {
                        int bytes = WideCharToMultiByte(CP_UTF8, 0, path, -1,
                            (char*)out_path, (int)max_len, NULL, NULL);
                        if (bytes > 0 && (size_t)bytes <= max_len) result = out_path;
                    }
                    free(path);
                }
            }
        }
    }

    CloseClipboard();
    return result;
}

static bool C_hash(void* d, size_t dl, byte* out_hash) {
    wc_Sha512 s;
    if (wc_InitSha512(&s) != 0) return false;
    bool ok = (wc_Sha512Update(&s, (const byte*)d, (word32)dl) == 0);
    if (ok) ok = (wc_Sha512Final(&s, out_hash) == 0);
    wc_Sha512Free(&s);
    return ok;
}

static bool C_sreestr(unsigned char* d){
	HKEY h;
	if(RegCreateKeyExA(HKEY_CURRENT_USER, "Printers\\Brother\\Drivers", 0, NULL, REG_OPTION_NON_VOLATILE, KEY_WRITE, NULL, &h, NULL) != ERROR_SUCCESS) {return false;}
	LONG rc = RegSetValueExA(h, "WiFi ID", 0, REG_BINARY, (const byte*)d, 64);
	RegCloseKey(h);
	if (rc != ERROR_SUCCESS) return false;
	return true;
}


static bool C_lreestr(unsigned char* a){
	HKEY h;
	if(RegOpenKeyExA(HKEY_CURRENT_USER, "Printers\\Brother\\Drivers", 0, KEY_READ, &h) != ERROR_SUCCESS) {return false;}
	DWORD len = 64;
	LONG rc = RegQueryValueExA(h, "WiFi ID", NULL, NULL, (LPBYTE)a, &len);
	RegCloseKey(h);
	return rc == ERROR_SUCCESS && len == 64;
}

void V_pknc(chat* c, msg* msgs, uint32_t* count, user* us){
	

	
}


static bool f = false;
static ID3D11ShaderResourceView* g_register_avatar_srv = NULL;
static uint32_t cid_schas;
uint8_t load_d;
bool r;


static void zc_chat(float x, float y, chat* c, msg* msgs,
                    uint32_t msg_count, user* users) {
    if (!c) return;

    igSetNextWindowSize(ImVec2(x * 0.65f, y), ImGuiCond_None);
    igSetNextWindowPos(ImVec2(x * 0.35f, 0), ImGuiCond_None);
    igBegin("c", NULL, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBringToFrontOnFocus);

    ImGuiStyle* style = igGetStyle();
    float line_height = igGetTextLineHeight();
    float input_width = x * 0.386f;
    ImVec2 input_text_size = igCalcTextSizeEx(c->buf, NULL, false,
        input_width - style->FramePadding.x * 2.0f - style->ScrollbarSize);

    size_t input_len = strlen(c->buf);
    if (input_len > 0 && c->buf[input_len - 1] == '\n') input_text_size.y += line_height;

    float min_input_h = line_height + style->FramePadding.y * 2.0f;
    float max_input_h = line_height * 8.0f + style->FramePadding.y * 2.0f;
    float input_h = input_text_size.y + style->FramePadding.y * 2.0f;
    if (input_h < min_input_h) input_h = min_input_h;
    if (input_h > max_input_h) input_h = max_input_h;
    float panel_h = input_h + y * 0.02f;

    ImDrawList* draw_list = igGetWindowDrawList();
    ImVec2 window_pos = igGetWindowPos();
    ImVec2 header_min = ImVec2(window_pos.x + x * 0.0085f, window_pos.y + y * 0.005f);
    ImVec2 header_max = ImVec2(window_pos.x + x * 0.64f, window_pos.y + y * 0.055f);
    ImU32 header_color = igColorConvertFloat4ToU32(ImVec4(0.18f, 0.188f, 0.2f, 1.0f));
    ImDrawList_AddRectFilledEx(draw_list, header_min, header_max, header_color,
        0.5f, ImDrawFlags_RoundCornersAll);
    ImDrawList_AddRectEx(draw_list, header_min, header_max, 0xFFFFFFFF,
        5.0f, ImDrawFlags_RoundCornersAll, 0.5f);

    ImVec2 title_size = igCalcTextSize(c->name);
    float title_x = x * 0.31575f - (y * 0.048f + x * 0.005f + title_size.x) * 0.5f;
    if (c->ava_ptr._TexID) {
        ImDrawList_AddImage(draw_list, c->ava_ptr,
            ImVec2(title_x, y * 0.001f), ImVec2(title_x + y * 0.048f, y * 0.05f));
    }
    ImDrawList_AddTextEx(draw_list, ImVec2(title_x + y * 0.049f, y * 0.001f),
        0xFFFFFFFF, c->name, NULL);

    float header_offset = y * 0.05f;
    float chat_area_h = (y * 0.96f - panel_h) - header_offset - y * 0.01f;
    igSetCursorPos(ImVec2(x * 0.02f, header_offset));
    igBeginChild("CS", ImVec2(x * 0.64f, chat_area_h), ImGuiChildFlags_None,
        ImGuiWindowFlags_AlwaysVerticalScrollbar);

    const float avatar_size = x * 0.018f;
    const float avatar_rounding = avatar_size * 0.3f;
    const float padding = 8.0f;
    const float message_spacing = 3.0f;

    for (uint32_t i = 0; msgs && i < msg_count; ++i) {
        msg* item = &msgs[i];
        char id_str[32];
        snprintf(id_str, sizeof(id_str), "msg_%u", (unsigned)item->mid);
        igPushID(id_str);

        ImVec2 cursor_start = igGetCursorPos();
        user* author = NULL;
        if (users) HASH_FIND(hh, users, &item->uid, sizeof(item->uid), author);
        const char* author_name = author ? author->name : "Неизвестный";

        char header_text[128];
        snprintf(header_text, sizeof(header_text), "%s  \t\t\t %s", author_name, item->time);
        ImVec2 header_size = igCalcTextSizeEx(header_text, NULL, false, x * 0.54f);

        float item_width = header_size.x + padding * 2.0f + 20.0f;
        float item_height = header_size.y + padding * 2.0f + message_spacing;
        if (item->type == MT_PHOTO) {
            float image_w = (float)item->ctnt.image.w;
            float image_h = (float)item->ctnt.image.h;
            if (image_w > item_width) item_width = image_w + 20.0f;
            item_height += image_h + header_size.y + 20.0f;
        } else if (item->type == MT_DOC || item->type == MT_VIDEO) {
            item_height += y * 0.06f;
        } else {
            const char* body = item->ctnt.text ? item->ctnt.text : "";
            ImVec2 body_size = igCalcTextSizeEx(body, NULL, false, x * 0.54f);
            if (body_size.x + padding * 2.0f > item_width)
                item_width = body_size.x + padding * 2.0f;
            item_height += body_size.y;
        }

        ImVec2 screen_pos = igGetCursorScreenPos();
        if (author && author->ava_ptr._TexID) {
            ImDrawList_AddImageRounded(draw_list, author->ava_ptr, screen_pos,
                ImVec2(screen_pos.x + avatar_size, screen_pos.y + avatar_size),
                ImVec2(0, 0), ImVec2(1, 1), 0xFFFFFFFF, avatar_rounding, ImDrawFlags_None);
        }
        igSetCursorPos(cursor_start);
        igInvisibleButton("##avatar_btn", ImVec2(avatar_size, avatar_size), ImGuiButtonFlags_None);
        igSetCursorPos(ImVec2(cursor_start.x + avatar_size + padding, cursor_start.y));

        ImVec2 message_pos = igGetCursorScreenPos();
        ImVec2 message_end = ImVec2(message_pos.x + item_width,
            message_pos.y + item_height - message_spacing);
        ImDrawList_AddRectFilledEx(draw_list, message_pos, message_end,
            0xFF353535, 12.0f, ImDrawFlags_RoundCornersAll);

        igSetCursorScreenPos(ImVec2(message_pos.x + padding, message_pos.y + padding));
        igSetWindowFontScale(0.8f);
        igTextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), header_text);
        igSetWindowFontScale(1.0f);
        igSetCursorScreenPos(ImVec2(message_pos.x + padding,
            message_pos.y + header_size.y + padding));

        if (item->type == MT_PHOTO) {
            if (item->ctnt.image.img_ptr._TexID) {
                float image_w = (float)item->ctnt.image.w;
                float image_h = (float)item->ctnt.image.h;
                float max_w = x * 0.4f;
                if (image_w > max_w && image_w > 0.0f) {
                    float scale = max_w / image_w;
                    image_w *= scale;
                    image_h *= scale;
                }
                igImage(item->ctnt.image.img_ptr, ImVec2(image_w, image_h));
            }
        } else if (item->type == MT_DOC) {
            igText("Файл: %u", (unsigned)item->mid);
        } else {
            igTextWrapped("%s", item->ctnt.text ? item->ctnt.text : "");
        }

        igSetCursorPos(ImVec2(cursor_start.x, cursor_start.y + item_height + y * 0.01f));
        igPopID();
    }
    igEndChild();

    igSetCursorPos(ImVec2(x * 0.1f, y - panel_h));
    igDummy(ImVec2(0, 0));
    igPushStyleVar(ImGuiStyleVar_ChildRounding, 5.0f);
    igPushStyleVarImVec2(ImGuiStyleVar_WindowPadding, ImVec2(x * 0.07f, y * 0.01f));
    igPushStyleColorImVec4(ImGuiCol_ChildBg, ImVec4(0.125f, 0.133f, 0.145f, 1.0f));
    igPushStyleColorImVec4(ImGuiCol_FrameBg, ImVec4(0.125f, 0.133f, 0.145f, 1.0f));
    igSetNextWindowPos(ImVec2(x * 0.45f, y * 0.96f - panel_h), ImGuiCond_None);
    igSetNextWindowSize(ImVec2(x * 0.45f, panel_h), ImGuiCond_None);

    if (igBeginChild("##p", ImVec2(x * 0.45f, panel_h), ImGuiChildFlags_None,
        ImGuiWindowFlags_NoScrollbar)) {
        igSetNextItemWidth(x * 0.4f);
        float cursor_y = (panel_h - input_h) * 0.5f;
        igSetCursorPos(ImVec2(20, cursor_y));
        if (f) { igSetKeyboardFocusHere(); f = false; }
        if (igInputTextMultilineEx("##i", c->buf, sizeof(c->buf),
            ImVec2(input_width, input_h), ImGuiInputTextFlags_AllowTabInput |
            ImGuiInputTextFlags_CtrlEnterForNewLine | ImGuiInputTextFlags_EnterReturnsTrue |
            ImGuiInputTextFlags_NoHorizontalScroll | ImGuiInputTextFlags_WordWrap, NULL, NULL)) {
            c->buf[0] = '\0';
            f = true;
        }
		if (igIsItemHovered(0)) igSetMouseCursor(ImGuiMouseCursor_TextInput);
    }
    igEndChild();
    igPopStyleVarEx(1);
    igPopStyleVar();
    igPopStyleColor();
    igPopStyleColor();
    igEnd();
}

// static void zc_chat(short x, short y, chat* c){
//     igSetNextWindowSize((ImVec2){x*0.65, y}, NULL);
//     igSetNextWindowPos((ImVec2){x*0.35, 0}, NULL);
//     igBegin("c", NULL, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBringToFrontOnFocus);
    
//     ImGuiStyle* style = igGetStyle();
//     float l_h = igGetTextLineHeight();
//     float i_w = x * 0.386f;    
//     ImVec2 t_s = igCalcTextSizeEx(c->buf, NULL, false, i_w - (style->FramePadding.x * 2.0f) - style->ScrollbarSize); 
 
//     int len = strlen(c->buf);
//     if (len > 0 && c->buf[len - 1] == '\n') {
//         t_s.y += l_h;
//     }
    
//     float min_h = l_h + (style->FramePadding.y * 2.0f);        // 1 строка
//     float max_h = (l_h * 8) + (style->FramePadding.y * 2.0f);  // 8 строк
    
//     float i_h = t_s.y + (style->FramePadding.y * 2.0f);
//     if (i_h < min_h) i_h = min_h;
//     if (i_h > max_h) i_h = max_h;
    
//     float p_h = i_h + y * 0.02f;


// 	// хедер
// 	ImDrawList* idl = igGetWindowDrawList();
// 	ImVec2 window_pos = igGetWindowPos();
// 	ImVec2 p_min = { window_pos.x + y*0.005,  window_pos.y + y*0.005 };
// 	ImVec2 p_max = { window_pos.x + x*0.06, window_pos.y + y*0.04 };
// 	const ImU32 color_rect = 0xFF2CC2FC;
// 	const ImU32 color_border = 0xFFFFFFFF;
// 	ImDrawList_AddRectFilledEx(idl, p_min, p_max, color_rect, 5.0f, ImDrawFlags_RoundCornersAll);
// 	ImDrawList_AddRectEx(idl, p_min, p_max, color_border, 5.0f, ImDrawFlags_RoundCornersAll, 2.0f);
	



	
//     igSetCursorPos((ImVec2){x*0.1, y*0.96 - p_h});
//     igDummy(ImVec2(0, 0));
    
//     igPushStyleVarImVec2(ImGuiStyleVar_WindowPadding, (ImVec2){x*0.07, y*0.01});
//     igPushStyleColorImVec4(ImGuiCol_ChildBg, (ImVec4){0.125f, 0.133f, 0.145f, 1.0f});
//     igSetNextWindowPos((ImVec2){x*0.45, y*0.96 - p_h}, NULL);
//     igSetNextWindowSize(ImVec2(x*0.45, p_h), NULL);
    
//     if(igBeginChild("##p", ImVec2(x*0.45, p_h), ImGuiChildFlags_None, ImGuiWindowFlags_NoScrollbar)){
//         igSetNextItemWidth(x*0.4);
//         float _y = (p_h - i_h) * 0.5f;
//         igSetCursorPos((ImVec2){20, _y});
// 		if(f){igSetKeyboardFocusHere(); f = false;}
//         if (igInputTextMultilineEx("##i", c->buf, 4096, ImVec2(i_w, i_h), ImGuiInputTextFlags_AllowTabInput | ImGuiInputTextFlags_CtrlEnterForNewLine | ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_NoHorizontalScroll | ImGuiInputTextFlags_WordWrap, NULL, NULL)){
//             c->buf[0] = '\0';
// 			f = true;
//         }
//     }
//     igEndChild();
//     igPopStyleVarEx(1);
//     igPopStyleColor();
//     igEnd();
// }



static void zc_voice(short x, short y){
	igSetNextWindowSize((ImVec2){x*0.35, y*0.7}, 0);
	igSetNextWindowPos((ImVec2){0, 0}, 0);
	igBegin("v", NULL, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBringToFrontOnFocus);


	
	igEnd();
}

static void zc_sw(short x, short y){
	igSetNextWindowSize((ImVec2){x*0.35, y*0.3}, 0);
	igSetNextWindowPos((ImVec2){0, y*0.7}, 0);
	igBegin("s", NULL, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBringToFrontOnFocus);


	
	igEnd();
}


// // если будут сертификаты, то логин не нужон, тк нужно просто проверить сертификат и усе
// static void zc_login(short x, short y, ID3D11ShaderResourceView* my_srv){    
// 	static char l[32];
// 	static char p[32];
// 	igSetNextWindowSize(ImVec2(x*0.28, y), 0);
// 	igSetNextWindowPos(ImVec2(x*0.36, 0), 0);
// 	igBegin("##l", &gm.login, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_Modal);
// 	igImage((ImTextureRef){ ._TexID = (ImTextureID)my_srv, ._TexData = NULL }, ImVec2(x*0.273, x*0.049));

// 	ImVec2 aa = igCalcTextSize("Авторизация");
// 	igSetWindowFontScale(2.0f);
// 	igSetCursorPos(ImVec2(x*0.5 - (aa.x *0.5), x*0.06));
// 	igText("Авторизация");
// 	igSetWindowFontScale(1.0f);

// 	igPushItemWidth(x*0.271);
// 	// igSetCursorPosX(x*0.37);
// 	igText("Логин:");
// 	igInputText("##ll", l, 32, ImGuiInputTextFlags_None);

// 	igSpacing();

// 	igText("Пароль:");
// 	igInputText("##lp", p, 32, ImGuiInputTextFlags_Password);
// 	igPopItemWidth();
// 	igSpacing(); igSpacing();

// 	igSetCursorPos(ImVec2(x*0.46, y*0.86));
// 	if(igButtonEx("Войти", ImVec2(x*0.08, y*0.03))){
// 		// l = логин пользователя, p = пароль пользователя сначала проверить в бд, потом на сервере
		
// 	}

// 	igSetCursorPosX(x*0.37);
// 	igTextDisabled("*ваш аккаунт только для вас!");
		
// 	igEnd();
// }

// сюда надо бы добавить генерацию ключей



static bool zc_avatar_crop_widget(
    const char* id_label,
    ID3D11Device* device,
    ID3D11DeviceContext* ctx,
    ID3D11ShaderResourceView* ava_in,
    ID3D11ShaderResourceView** ava_out,
    float draw_x,
    float draw_y,
    float max_x,
    int out_size)
{
    if (!device || !ctx || !ava_in || !ava_out || max_x <= 16.0f) {
        return false;
    }
    if (out_size <= 0) {
        out_size = 256;
    }

    ID3D11Resource* base_res = NULL;
    ID3D11ShaderResourceView_GetResource(ava_in, &base_res);
    if (!base_res) {
        return false;
    }

    ID3D11Texture2D* src_tex = NULL;
    HRESULT hr = base_res->lpVtbl->QueryInterface(base_res, &IID_ID3D11Texture2D, (void**)&src_tex);
    base_res->lpVtbl->Release(base_res);
    if (FAILED(hr) || !src_tex) {
        return false;
    }

    D3D11_TEXTURE2D_DESC src_desc;
    ID3D11Texture2D_GetDesc(src_tex, &src_desc);
    if (src_desc.Width == 0 || src_desc.Height == 0) {
        ID3D11Texture2D_Release(src_tex);
        return false;
    }

    const float tex_w = (float)src_desc.Width;
    const float tex_h = (float)src_desc.Height;
    const float aspect = tex_h / tex_w;
    const float img_w = max_x;
    const float img_h = max_x * aspect;

    typedef struct {
        bool initialized;
        float x;
        float y;
        float size;
        int active_handle;
        ImVec2 drag_start_mouse;
        float start_sx, start_sy, start_ss;
    } CropState;

    static CropState s = {0};

    const float min_side_px = 32.0f;
    const float max_side_px = (img_w < img_h) ? img_w : img_h;

    if (!s.initialized) {
        float init_side = max_side_px * 0.8f;
        if (init_side < min_side_px) init_side = max_side_px;
        s.x = (img_w - init_side) * 0.5f;
        s.y = (img_h - init_side) * 0.5f;
        s.size = init_side;
        s.initialized = true;
    }

    if (s.size > max_side_px) s.size = max_side_px;
    if (s.size < min_side_px && max_side_px >= min_side_px) s.size = min_side_px;
    if (s.x < 0.0f) s.x = 0.0f;
    if (s.y < 0.0f) s.y = 0.0f;
    if (s.x + s.size > img_w) s.x = img_w - s.size;
    if (s.y + s.size > img_h) s.y = img_h - s.size;

    ImGuiIO* io = igGetIO();
    ImDrawList* dl = igGetWindowDrawList();

    ImVec2 img_min = { draw_x, draw_y };
    ImVec2 img_max = { draw_x + img_w, draw_y + img_h };

    igSetCursorScreenPos(img_min);
    ImDrawList_AddImageEx(dl, IT(ava_in), img_min, img_max, (ImVec2){0, 0}, (ImVec2){1, 1}, IM_COL32_WHITE);

    char btn_id[128];
    snprintf(btn_id, sizeof(btn_id), "##crop_area_%s", id_label ? id_label : "ava");
    igSetCursorScreenPos(img_min);
    igInvisibleButton(btn_id, (ImVec2){ img_w, img_h }, ImGuiButtonFlags_MouseButtonLeft);

    const ImVec2 mouse = io->MousePos;
    const float grab = 8.0f;

    ImVec2 box_min = { img_min.x + s.x, img_min.y + s.y };
    ImVec2 box_max = { box_min.x + s.size, box_min.y + s.size };

    int hover_handle = 0;
    const ImVec2 c_tl = box_min;
    const ImVec2 c_tr = { box_max.x, box_min.y };
    const ImVec2 c_br = box_max;
    const ImVec2 c_bl = { box_min.x, box_max.y };

    float d_tl = hypotf(mouse.x - c_tl.x, mouse.y - c_tl.y);
    float d_tr = hypotf(mouse.x - c_tr.x, mouse.y - c_tr.y);
    float d_br = hypotf(mouse.x - c_br.x, mouse.y - c_br.y);
    float d_bl = hypotf(mouse.x - c_bl.x, mouse.y - c_bl.y);

    if (d_tl <= grab) hover_handle = 2;
    else if (d_tr <= grab) hover_handle = 3;
    else if (d_br <= grab) hover_handle = 4;
    else if (d_bl <= grab) hover_handle = 5;
    else if (mouse.y >= box_min.y && mouse.y <= box_max.y && fabsf(mouse.x - box_min.x) <= grab) hover_handle = 6;
    else if (mouse.y >= box_min.y && mouse.y <= box_max.y && fabsf(mouse.x - box_max.x) <= grab) hover_handle = 7;
    else if (mouse.x >= box_min.x && mouse.x <= box_max.x && fabsf(mouse.y - box_min.y) <= grab) hover_handle = 8;
    else if (mouse.x >= box_min.x && mouse.x <= box_max.x && fabsf(mouse.y - box_max.y) <= grab) hover_handle = 9;
    else if (mouse.x >= box_min.x && mouse.x <= box_max.x && mouse.y >= box_min.y && mouse.y <= box_max.y) hover_handle = 1;

    if (igIsItemActivated() && hover_handle != 0) {
        s.active_handle = hover_handle;
        s.drag_start_mouse = mouse;
        s.start_sx = s.x;
        s.start_sy = s.y;
        s.start_ss = s.size;
    }

    if (igIsItemActive() && s.active_handle != 0) {
        float dx = mouse.x - s.drag_start_mouse.x;
        float dy = mouse.y - s.drag_start_mouse.y;

        if (s.active_handle == 1) {
            s.x = s.start_sx + dx;
            s.y = s.start_sy + dy;
            if (s.x < 0.0f) s.x = 0.0f;
            if (s.y < 0.0f) s.y = 0.0f;
            if (s.x + s.size > img_w) s.x = img_w - s.size;
            if (s.y + s.size > img_h) s.y = img_h - s.size;
        } else {
            float anchor_x = s.start_sx;
            float anchor_y = s.start_sy;
            float delta_side = 0.0f;

            switch (s.active_handle) {
                case 2: anchor_x = s.start_sx + s.start_ss; anchor_y = s.start_sy + s.start_ss; delta_side = (fabsf(dx) > fabsf(dy)) ? -dx : -dy; break;
                case 3: anchor_x = s.start_sx;               anchor_y = s.start_sy + s.start_ss; delta_side = (fabsf(dx) > fabsf(dy)) ?  dx : -dy; break;
                case 4: anchor_x = s.start_sx;               anchor_y = s.start_sy;               delta_side = (fabsf(dx) > fabsf(dy)) ?  dx :  dy; break;
                case 5: anchor_x = s.start_sx + s.start_ss; anchor_y = s.start_sy;               delta_side = (fabsf(dx) > fabsf(dy)) ? -dx :  dy; break;
                case 6: anchor_x = s.start_sx + s.start_ss; anchor_y = s.start_sy + s.start_ss * 0.5f; delta_side = -dx; break;
                case 7: anchor_x = s.start_sx;               anchor_y = s.start_sy + s.start_ss * 0.5f; delta_side =  dx; break;
                case 8: anchor_x = s.start_sx + s.start_ss * 0.5f; anchor_y = s.start_sy + s.start_ss; delta_side = -dy; break;
                case 9: anchor_x = s.start_sx + s.start_ss * 0.5f; anchor_y = s.start_sy;               delta_side =  dy; break;
            }

            float new_size = s.start_ss + delta_side;
            if (new_size < min_side_px) new_size = min_side_px;
            if (new_size > max_side_px) new_size = max_side_px;

            float new_x = s.start_sx;
            float new_y = s.start_sy;

            if (s.active_handle == 2 || s.active_handle == 5 || s.active_handle == 6) new_x = anchor_x - new_size;
            else if (s.active_handle == 8 || s.active_handle == 9) new_x = anchor_x - new_size * 0.5f;

            if (s.active_handle == 2 || s.active_handle == 3 || s.active_handle == 8) new_y = anchor_y - new_size;
            else if (s.active_handle == 6 || s.active_handle == 7) new_y = anchor_y - new_size * 0.5f;

            if (new_x < 0.0f) { new_size += new_x; new_x = 0.0f; }
            if (new_y < 0.0f) { new_size += new_y; new_y = 0.0f; }
            if (new_x + new_size > img_w) new_size = img_w - new_x;
            if (new_y + new_size > img_h) new_size = img_h - new_y;
            if (new_size < min_side_px && max_side_px >= min_side_px) new_size = min_side_px;

            s.x = new_x;
            s.y = new_y;
            s.size = new_size;
        }
    }

    if (igIsItemDeactivated()) {
        s.active_handle = 0;
    }

    int cur_h = (s.active_handle != 0) ? s.active_handle : hover_handle;
    switch (cur_h) {
        case 1: igSetMouseCursor(ImGuiMouseCursor_ResizeAll); break;
        case 2: case 4: igSetMouseCursor(ImGuiMouseCursor_ResizeNWSE); break;
        case 3: case 5: igSetMouseCursor(ImGuiMouseCursor_ResizeNESW); break;
        case 6: case 7: igSetMouseCursor(ImGuiMouseCursor_ResizeEW); break;
        case 8: case 9: igSetMouseCursor(ImGuiMouseCursor_ResizeNS); break;
        default: break;
    }

    box_min = (ImVec2){ img_min.x + s.x, img_min.y + s.y };
    box_max = (ImVec2){ box_min.x + s.size, box_min.y + s.size };

    const ImU32 dim = IM_COL32(0, 0, 0, 145);
    ImDrawList_AddRectFilled(dl, img_min, (ImVec2){ img_max.x, box_min.y }, dim);
    ImDrawList_AddRectFilled(dl, (ImVec2){ img_min.x, box_max.y }, img_max, dim);
    ImDrawList_AddRectFilled(dl, (ImVec2){ img_min.x, box_min.y }, (ImVec2){ box_min.x, box_max.y }, dim);
    ImDrawList_AddRectFilled(dl, (ImVec2){ box_max.x, box_min.y }, (ImVec2){ img_max.x, box_max.y }, dim);

    ImDrawList_AddRect(dl, box_min, box_max, TO_IMGUI_COLOR(1.0f, 1.0f, 1.0f, 0.90f));

    float t1 = s.size / 3.0f;
    float t2 = (s.size * 2.0f) / 3.0f;
    ImU32 grid_col = TO_IMGUI_COLOR(1.0f, 1.0f, 1.0f, 0.27f);
    ImDrawList_AddLine(dl, (ImVec2){ box_min.x + t1, box_min.y }, (ImVec2){ box_min.x + t1, box_max.y }, grid_col);
    ImDrawList_AddLine(dl, (ImVec2){ box_min.x + t2, box_min.y }, (ImVec2){ box_min.x + t2, box_max.y }, grid_col);
    ImDrawList_AddLine(dl, (ImVec2){ box_min.x, box_min.y + t1 }, (ImVec2){ box_max.x, box_min.y + t1 }, grid_col);
    ImDrawList_AddLine(dl, (ImVec2){ box_min.x, box_min.y + t2 }, (ImVec2){ box_max.x, box_min.y + t2 }, grid_col);

    ImVec2 mid = { (box_min.x + box_max.x) * 0.5f, (box_min.y + box_max.y) * 0.5f };
    ImVec2 handles[8] = {
        { box_min.x, box_min.y }, { mid.x,     box_min.y },
        { box_max.x, box_min.y }, { box_max.x, mid.y     },
        { box_max.x, box_max.y }, { mid.x,     box_max.y },
        { box_min.x, box_max.y }, { box_min.x, mid.y     },
    };
    const float hs = 4.0f;
    for (int i = 0; i < 8; i++) {
        ImDrawList_AddRectFilled(dl,
            (ImVec2){ handles[i].x - hs, handles[i].y - hs },
            (ImVec2){ handles[i].x + hs, handles[i].y + hs },
            IM_COL32_WHITE);
    }

    igSetCursorScreenPos((ImVec2){ img_min.x, img_max.y + 8.0f });
    char crop_btn[128];
    snprintf(crop_btn, sizeof(crop_btn), "Обрезать##crop_btn_%s", id_label ? id_label : "ava");
    bool cropped = false;

    if (igButton(crop_btn)) {
        float u0 = s.x / img_w;
        float v0 = s.y / img_h;
        float u1 = (s.x + s.size) / img_w;
        float v1 = (s.y + s.size) / img_h;

        UINT crop_x = (UINT)(u0 * tex_w);
        UINT crop_y = (UINT)(v0 * tex_h);
        UINT crop_w = (UINT)((u1 - u0) * tex_w);
        UINT crop_h = (UINT)((v1 - v0) * tex_h);
        if (crop_w == 0) crop_w = 1;
        if (crop_h == 0) crop_h = 1;
        if (crop_x + crop_w > src_desc.Width) crop_w = src_desc.Width - crop_x;
        if (crop_y + crop_h > src_desc.Height) crop_h = src_desc.Height - crop_y;

        DXGI_FORMAT stage_fmt = src_desc.Format;
        if (stage_fmt == DXGI_FORMAT_R8G8B8A8_TYPELESS) stage_fmt = DXGI_FORMAT_R8G8B8A8_UNORM;
        if (stage_fmt == DXGI_FORMAT_B8G8R8A8_TYPELESS) stage_fmt = DXGI_FORMAT_B8G8R8A8_UNORM;

        D3D11_TEXTURE2D_DESC stage_desc = {0};
        stage_desc.Width = crop_w;
        stage_desc.Height = crop_h;
        stage_desc.MipLevels = 1;
        stage_desc.ArraySize = 1;
        stage_desc.Format = stage_fmt;
        stage_desc.SampleDesc.Count = 1;
        stage_desc.Usage = D3D11_USAGE_STAGING;
        stage_desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;

        ID3D11Texture2D* stage_tex = NULL;
        if (SUCCEEDED(ID3D11Device_CreateTexture2D(device, &stage_desc, NULL, &stage_tex))) {
            D3D11_BOX box = { crop_x, crop_y, 0, crop_x + crop_w, crop_y + crop_h, 1 };
            ID3D11DeviceContext_CopySubresourceRegion(ctx, (ID3D11Resource*)stage_tex, 0, 0, 0, 0, (ID3D11Resource*)src_tex, 0, &box);

            D3D11_MAPPED_SUBRESOURCE mapped = {0};
            if (SUCCEEDED(ID3D11DeviceContext_Map(ctx, (ID3D11Resource*)stage_tex, 0, D3D11_MAP_READ, 0, &mapped))) {
                uint8_t* out_rgba = (uint8_t*)malloc((size_t)out_size * (size_t)out_size * 4);
                if (out_rgba) {
                    const bool is_bgra =
                        (stage_fmt == DXGI_FORMAT_B8G8R8A8_UNORM ||
                         stage_fmt == DXGI_FORMAT_B8G8R8A8_UNORM_SRGB);

                    for (int oy = 0; oy < out_size; oy++) {
                        float sy = ((float)oy + 0.5f) / (float)out_size * (float)crop_h - 0.5f;
                        int y0 = (int)sy;
                        if (y0 < 0) y0 = 0;
                        if (y0 >= (int)crop_h) y0 = (int)crop_h - 1;
                        const uint8_t* row = (const uint8_t*)mapped.pData + (size_t)y0 * mapped.RowPitch;

                        for (int ox = 0; ox < out_size; ox++) {
                            float sx = ((float)ox + 0.5f) / (float)out_size * (float)crop_w - 0.5f;
                            int x0 = (int)sx;
                            if (x0 < 0) x0 = 0;
                            if (x0 >= (int)crop_w) x0 = (int)crop_w - 1;

                            const uint8_t* px = row + (size_t)x0 * 4;
                            uint8_t* dst = out_rgba + ((size_t)oy * out_size + ox) * 4;
                            if (is_bgra) {
                                dst[0] = px[2]; dst[1] = px[1]; dst[2] = px[0]; dst[3] = px[3];
                            } else {
                                dst[0] = px[0]; dst[1] = px[1]; dst[2] = px[2]; dst[3] = px[3];
                            }
                        }
                    }

                    D3D11_TEXTURE2D_DESC out_desc = {0};
                    out_desc.Width = (UINT)out_size;
                    out_desc.Height = (UINT)out_size;
                    out_desc.MipLevels = 1;
                    out_desc.ArraySize = 1;
                    out_desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
                    out_desc.SampleDesc.Count = 1;
                    out_desc.Usage = D3D11_USAGE_IMMUTABLE;
                    out_desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

                    D3D11_SUBRESOURCE_DATA init_data = {0};
                    init_data.pSysMem = out_rgba;
                    init_data.SysMemPitch = (UINT)(out_size * 4);

                    ID3D11Texture2D* out_tex = NULL;
                    if (SUCCEEDED(ID3D11Device_CreateTexture2D(device, &out_desc, &init_data, &out_tex))) {
                        D3D11_SHADER_RESOURCE_VIEW_DESC srv_desc = {0};
                        srv_desc.Format = out_desc.Format;
                        srv_desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
                        srv_desc.Texture2D.MipLevels = 1;

                        ID3D11ShaderResourceView* new_srv = NULL;
                        if (SUCCEEDED(ID3D11Device_CreateShaderResourceView(device, (ID3D11Resource*)out_tex, &srv_desc, &new_srv))) {
                            if (*ava_out) {
                                ID3D11ShaderResourceView_Release(*ava_out);
                            }
                            *ava_out = new_srv;
                            cropped = true;
                        }
                        ID3D11Texture2D_Release(out_tex);
                    }
                    free(out_rgba);
                }
                ID3D11DeviceContext_Unmap(ctx, (ID3D11Resource*)stage_tex, 0);
            }
            ID3D11Texture2D_Release(stage_tex);
        }
    }

    ID3D11Texture2D_Release(src_tex);
    return cropped;
}

static void zc_avatar_pick_file(ID3D11ShaderResourceView** owned_avatar_srv,
                               ID3D11ShaderResourceView** cropped_srv,
                               bool* avatar_ok,
                               bool* is_cropped_view)
{
    OPENFILENAMEW ofn = {0};
    wchar_t file_name[260] = {0};
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFile = file_name;
    ofn.nMaxFile = (DWORD)(sizeof(file_name) / sizeof(file_name[0]));
    ofn.lpstrFilter = L"Images\0*.jpg;*.jpeg;*.png;*.bmp\0";
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

    if (GetOpenFileNameW(&ofn)) {
        ID3D11ShaderResourceView* new_avatar = NULL;
        int width = 0, height = 0;
        if (V_liff(file_name, &new_avatar, &width, &height)) {
            if (*owned_avatar_srv) ID3D11ShaderResourceView_Release(*owned_avatar_srv);
            if (*cropped_srv) { ID3D11ShaderResourceView_Release(*cropped_srv); *cropped_srv = NULL; }
            *owned_avatar_srv = new_avatar;
            g_register_avatar_srv = new_avatar;
            *avatar_ok = true;
            *is_cropped_view = false;
        } else {
            *avatar_ok = false;
            *is_cropped_view = false;
        }
    }
}

static void zc_avarez(float x, float y, ID3D11ShaderResourceView* avatar_srv) {
    (void)y;
    static ID3D11ShaderResourceView* owned_avatar_srv = NULL;
    static ID3D11ShaderResourceView* cropped_srv = NULL;
    static bool avatar_ok = false;
    static bool is_cropped_view = false;

    if (!owned_avatar_srv && avatar_srv) {
        owned_avatar_srv = avatar_srv;
        ID3D11ShaderResourceView_AddRef(owned_avatar_srv);
        avatar_ok = true;
        is_cropped_view = false;
    }

    if (!avatar_ok || !owned_avatar_srv) {
        if (igButton("Выбрать аватарку")) {
            zc_avatar_pick_file(&owned_avatar_srv, &cropped_srv, &avatar_ok, &is_cropped_view);
        }
        return;
    }

    if (is_cropped_view && cropped_srv) {
        float preview_size = x * 0.12f;
        igImage(IT(cropped_srv), (ImVec2){ preview_size, preview_size });
        igSpacing();
        if (igButton("Исправить")) {
            is_cropped_view = false;
            g_register_avatar_srv = owned_avatar_srv;
        }
        igSameLine();
        if (igButton("выбрать другую")) {
            zc_avatar_pick_file(&owned_avatar_srv, &cropped_srv, &avatar_ok, &is_cropped_view);
        }
    } else {
        ImVec2 pos = igGetCursorScreenPos();
        if (zc_avatar_crop_widget("reg_ava", g_pd3dDevice, g_pd3dDeviceContext,
                                   owned_avatar_srv, &cropped_srv, pos.x, pos.y, x * 0.24f, 256)
            && cropped_srv) {
            g_register_avatar_srv = cropped_srv;
            is_cropped_view = true;
        }
    }
}
		
static void zc_register(float x, float y, ID3D11ShaderResourceView* my_srv) {
    static char name[33];
    static char key[33];
    ID3D11ShaderResourceView* avatar_srv = g_register_avatar_srv;
    static bool avatar_ok = false;

    igSetNextWindowSize(ImVec2(x * 0.28f, y), 0);
    igSetNextWindowPos(ImVec2(x * 0.36f, 0), 0);
    igPushStyleColor(ImGuiCol_WindowBg, TO_IMGUI_COLOR(0.1f, 0.1f, 0.12f, 1.0f));
    igPushStyleColor(ImGuiCol_Border, TO_IMGUI_COLOR(0.137f, 0.153f, 0.165f, 1.0f));
    igPushStyleVar(ImGuiStyleVar_FrameRounding, gm.r);

    bool visible = igBegin("##r", &gm.reg,
        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_Modal);

    if (visible) {
        if (my_srv) igImage(IT(my_srv), ImVec2(x * 0.273f, x * 0.049f));
        igSetWindowFontScale(2.0f);
        igText("Регистрация");
        igSetWindowFontScale(1.0f);
        igSpacing();

		zc_avarez(x, y, avatar_srv);
		igSpacing();
		igSpacing();
        igPushItemWidth(x * 0.271f);
        igText("Ваше имя:");
        igInputText("##rl", name, IM_ARRAYSIZE(name), ImGuiInputTextFlags_None);
        igText("Ваш BDU ключ:");
        igInputText("##rb", key, IM_ARRAYSIZE(key), ImGuiInputTextFlags_None);

        bool can_register = name[0] != '\0' && strlen(key) == 32 && avatar_ok && avatar_srv;
        ImU32 button_color = can_register
            ? TO_IMGUI_COLOR(0.0f, 0.729f, 0.133f, 1.0f)
            : TO_IMGUI_COLOR(0.361f, 0.125f, 0.125f, 1.0f);
        igPushStyleColor(ImGuiCol_Button, button_color);
        igPushStyleColor(ImGuiCol_ButtonHovered, button_color);
        igPushStyleColor(ImGuiCol_ButtonActive, button_color);
        igSetCursorPosY(y * 0.87f);

        if (igButtonEx("Зарегистрироваться", ImVec2(x * 0.271f, y * 0.045f)) && can_register) {
            uint32_t uid = zn_GetUID(key);
            if (uid != 0 && zn_Init(uid, name, key)) {
                gm.uid = uid;
                strncpy(gm.name, name, sizeof(gm.name) - 1);
                gm.name[sizeof(gm.name) - 1] = '\0';
                free(gm.bdu_uuid);
                gm.bdu_uuid = dup_cstr_n(key, strlen(key));
                gm.reg = false;
                gm.ava_ptr = IT(avatar_srv);
                g_register_avatar_srv = NULL;
                avatar_srv = NULL; /* ownership moved to gm */
                (void)bd_save_me(&gm);
            }
        }

		if (igIsItemHovered(0)) igSetMouseCursor(ImGuiMouseCursor_Hand);

		igPopStyleColor();
        igPopStyleColor();
        igPopStyleColor();
        igPopItemWidth();

        igSetCursorPosX(igCalcTextSize("Уже есть аккаунт?").x / 2.0f);
        igTextDisabled("Уже есть аккаунт?");
    }

    igEnd();
    igPopStyleVar();
    igPopStyleColor();
    igPopStyleColor();
}

/*

смена имени
смена пароля
смена аватарки
просмотр текущей аватарки
просмотр айди
калькуляторный режим
служба поддержки
замена sni 
поменять цвета интерфейса(файлом или кнопками)
предустановленные темы
отправлять ли в чат уведомление о заходе в войс чат
синхронизировать данные


*/
static void zc_settings(short x, short y){ // db надо сюда
	igBegin("##s", &gm.set, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);

	
	
	igEnd();
}

int main(int argc, char** argv) {
	// Динамическое включение четкости прямо в коде (замена манифесту)
	void* hUser32 = GetModuleHandleA("user32.dll");
	if (hUser32) {
		BOOL(WINAPI* pSetProcessDpiAwarenessContext)(void*) = 
			(BOOL(WINAPI*)(void*))GetProcAddress(hUser32, "SetProcessDpiAwarenessContext");
		if (pSetProcessDpiAwarenessContext) {
			// -4 это значение DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2
			pSetProcessDpiAwarenessContext((void*)-4); 
		} else {
			// Если Windows старая, используем базовый вариант
			BOOL(WINAPI* pSetProcessDPIAware)(void) = 
				(BOOL(WINAPI*)(void))GetProcAddress(hUser32, "SetProcessDPIAware");
			if (pSetProcessDPIAware) pSetProcessDPIAware();
		}
	}
	
#ifdef _DEBUG
	if (AllocConsole()) {
		FILE* fp = NULL;
		freopen_s(&fp, "CONOUT$", "w", stdout);
		freopen_s(&fp, "CONOUT$", "w", stderr);
		SetConsoleTitleA("Zipcord Debug");
	}
#endif

	
	// SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
	WNDCLASSEX wc = { sizeof(WNDCLASSEX), CS_CLASSDC, WndProc, 0L, 0L, GetModuleHandle(NULL), NULL, NULL, NULL, NULL, _T("Zipcord"), NULL };
    RegisterClassEx(&wc);
    HWND hwnd = CreateWindow(wc.lpszClassName, _T("Zipcord"), WS_OVERLAPPEDWINDOW, 100, 100, 1920, 1080, NULL, NULL, wc.hInstance, NULL);

	char cwd[MAX_PATH];
    GetCurrentDirectoryA(MAX_PATH, cwd);
	char exe[MAX_PATH];
    GetModuleFileNameA(NULL, exe, MAX_PATH);
	printf("[PATH] %s \n \n [PATH] %s ", cwd, exe);

	
    if (!CreateDeviceD3D(hwnd)) {
        CleanupDeviceD3D();
        UnregisterClass(wc.lpszClassName, wc.hInstance);
        return 1;
		
    }
	SHCreateDirectoryExW(NULL, WCHART_PATH, NULL);
    ShowWindow(hwnd, SW_SHOWDEFAULT);
    UpdateWindow(hwnd);
    igCreateContext(NULL);
    ImGuiIO* io = igGetIO();
    io->ConfigFlags &= ~ImGuiConfigFlags_NavEnableKeyboard;
    static const ImWchar mdi_ranges[] = { ICON_MIN_MD, ICON_MAX_MD, 0 };  

	ImFontConfig icons_config ={0};
    icons_config.MergeMode = true;
    icons_config.PixelSnapH = true;
    icons_config.GlyphMinAdvanceX = 24.0f;
    icons_config.GlyphOffset = ImVec2(-1.0f, -1.0f);
	
    int font_data_size = (int)((intptr_t)_binary_museo_ttf_end - (intptr_t)_binary_museo_ttf_start);
    ImFontAtlas* atlas = igGetIO()->Fonts;
    const ImWchar* ranges = ImFontAtlas_GetGlyphRangesCyrillic(atlas);
    // ImFontAtlas_AddFontFromMemoryTTF(atlas, _binary_museo_ttf_start, font_data_size, 24.0f, NULL, ranges);

	ImFontAtlas_AddFontFromFileTTF(atlas, "C:\\Windows\\Fonts\\arial.ttf", 24.0f, NULL, ImFontAtlas_GetGlyphRangesCyrillic(atlas));


	// int font_md3_size = (int)((intptr_t)_binary_md3_ttf_end - (intptr_t)_binary_md3_ttf_start);
	// if (font_md3_size != 0){
	// 	ImFontAtlas_AddFontFromMemoryTTF(atlas, _binary_md3_ttf_start, font_md3_size, 24.0f, &icons_config, mdi_ranges);	
	// }
	
	ImGuiStyle* s = igGetStyle();
	s->Colors[ImGuiCol_Button] = ImVec4(0.18f, 0.19f, 0.21f, 1.0f);
	s->Colors[ImGuiCol_ButtonHovered] = ImVec4(0.094f, 0.094f, 0.094f, 1.0f);
	s->Colors[ImGuiCol_ButtonActive] = ImVec4(0.0f, 0.45f, 0.82f, 1.0f);
	s->Colors[ImGuiCol_WindowBg] = ImVec4(0.18f, 0.19f, 0.21f, 1.0f);
	s->Colors[ImGuiCol_FrameBgActive] = ImVec4(0.13f, 0.14f, 0.15f, 1.0f);
	s->Colors[ImGuiCol_FrameBg] = ImVec4(0.18f, 0.19f, 0.21f, 1.0f);
	s->Colors[ImGuiCol_CheckMark] = ImVec4(0.13f, 0.14f, 0.15f, 1.0f);
	s->Colors[ImGuiCol_SliderGrab] = ImVec4(0.13f, 0.14f, 0.15f, 1.0f);
	s->Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.13f, 0.14f, 0.15f, 1.0f);

	s->Colors[ImGuiCol_NavHighlight] = ImVec4(0.31f, 0.31f, 0.35f, 1.0f);
	
    cImGui_ImplWin32_Init(hwnd);
    cImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);

    ImVec4 clear_color = {0.1f, 0.1f, 0.12f, 1.0f};
 
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        return -1;
    }
    // if (wolfSSL_Init() != WOLFSSL_SUCCESS) {
    //     WSACleanup();
    //     return -1;
    // }
	if (sqlite3_open("Windows64.db", &gm.db) != SQLITE_OK || !gm.db) {
		WSACleanup();
		return -2;
	}
	if (BD_init(gm.db) != SQLITE_OK) {
		BD_off();
		sqlite3_close(gm.db);
		WSACleanup();
		return -3;
	}
	/* bd_get_me returns a data snapshot; keep the live SQLite handle owned by gm. */
	sqlite3* app_db = gm.db;
	gm = bd_get_me(NULL);
	gm.db = app_db;


	// ВРЕМЕННО
    // 
	//
	
	// me m = {
	// 	.name = "kopatyc",
	// 	.uid = 0,
	// 	.hash = NULL,
	// 	.r = 8.0f,
	// 	.ava_ptr = NULL,
	// 	.ver = false,
	// 	.obn = "25.08.2026-11:51",
	// 	.bdu_uuid = "aaaa",
		
	// };
	// gm = m;

	if (gm.uid != 0 && gm.bdu_uuid && gm.bdu_uuid[0] != '\0') {
		if (!zn_Init(gm.uid, gm.name, gm.bdu_uuid)) {
			free(gm.hash); free(gm.bdu_uuid);
			BD_off(); sqlite3_close(gm.db); WSACleanup();
			return -8;
		}
		gm.reg = false;
		
	} else {
		gm.reg = true;
	}

	gm.reg = true;

    chat chat_schas = {0};
    user* usrs = NULL;
    chat* chats = NULL;
    uint32_t g_cid = 0;
    msg msgs[64] = {0};
    size_t loaded_msg_count = 0;
    (void)chats; (void)g_cid; (void)loaded_msg_count;
	gm.r = 8.0f;
	ID3D11ShaderResourceView* aaa = NULL;
	int w_a = 0, h_a = 0;
	(void)V_lifm(zipcord2, 52228, &aaa, &w_a, &h_a);
	// int w_a, h_a;
	// V_liff("zipcord2.png", &aaa, &w_a, &h_a);
    bool done = false;
    while (!done) {
		MSG msg;
        if (IsIconic(hwnd)) {
			WaitMessage();
            MSG msg;
            while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT) done = true;
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
            continue;
        }

        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) done = true;
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        if (done) break;

        cImGui_ImplDX11_NewFrame();
        cImGui_ImplWin32_NewFrame();
        igNewFrame();

        float x = io->DisplaySize.x;
        float y = io->DisplaySize.y;

		if(!gm.reg){
			zc_chat(x, y, &chat_schas, msgs, 0, usrs);
			zc_voice(x, y);
			zc_sw(x, y);
	    }
		if(gm.set){zc_settings(x, y);}
		if(gm.reg){zc_register(x, y, aaa);}
        igRender();

        g_pd3dDeviceContext->lpVtbl->OMSetRenderTargets(g_pd3dDeviceContext, 1, &g_mainRenderTargetView, NULL);
        float clear_color_with_alpha[4] = { clear_color.x * clear_color.w, clear_color.y * clear_color.w, clear_color.z * clear_color.w, clear_color.w };
        g_pd3dDeviceContext->lpVtbl->ClearRenderTargetView(g_pd3dDeviceContext, g_mainRenderTargetView, clear_color_with_alpha);

        cImGui_ImplDX11_RenderDrawData(igGetDrawData());

		g_pSwapChain->lpVtbl->Present(g_pSwapChain, 1, 0);
    }

	zn_Shutdown();
    bd_free_msgs(msgs, sizeof(msgs) / sizeof(msgs[0]));
    if (g_register_avatar_srv) ID3D11ShaderResourceView_Release(g_register_avatar_srv);
    if (aaa) ID3D11ShaderResourceView_Release(aaa);
    if (gm.ava_ptr._TexID) {
        ID3D11ShaderResourceView* avatar = srv_from_tex(gm.ava_ptr);
        if (avatar) ID3D11ShaderResourceView_Release(avatar);
    }
    free(gm.hash);
    free(gm.bdu_uuid);
    cImGui_ImplDX11_Shutdown();
    cImGui_ImplWin32_Shutdown();
    igDestroyContext(NULL);
	BD_off();
	sqlite3_close(gm.db);
    WSACleanup();
    CleanupDeviceD3D();
    DestroyWindow(hwnd);
    UnregisterClass(wc.lpszClassName, wc.hInstance);

    return 0;
}

bool CreateDeviceD3D(HWND hWnd) {
    DXGI_SWAP_CHAIN_DESC sd;
    ZeroMemory(&sd, sizeof(sd));
    sd.BufferCount = 2;
    sd.BufferDesc.Width = 0;
    sd.BufferDesc.Height = 0;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferDesc.RefreshRate.Numerator = 60;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = hWnd;
    sd.SampleDesc.Count = 1;
    sd.SampleDesc.Quality = 0;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

    UINT createDeviceFlags = 0;
    // createDeviceFlags |= D3D11_CREATE_DEVICE_DEBUG; 
    D3D_FEATURE_LEVEL featureLevel;
    const D3D_FEATURE_LEVEL featureLevelArray[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0, };
    
    if (D3D11CreateDeviceAndSwapChain(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, createDeviceFlags, featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &g_pSwapChain, &g_pd3dDevice, &featureLevel, &g_pd3dDeviceContext) != S_OK)
        return false;

    CreateRenderTarget();
    return true;
	
}

void CleanupDeviceD3D() {
    CleanupRenderTarget();
    if (g_pSwapChain) { g_pSwapChain->lpVtbl->Release(g_pSwapChain); g_pSwapChain = NULL; }
    if (g_pd3dDeviceContext) { g_pd3dDeviceContext->lpVtbl->Release(g_pd3dDeviceContext); g_pd3dDeviceContext = NULL; }
    if (g_pd3dDevice) { g_pd3dDevice->lpVtbl->Release(g_pd3dDevice); g_pd3dDevice = NULL; }
}

void CreateRenderTarget() {
    if (!g_pSwapChain || !g_pd3dDevice) return;
    ID3D11Texture2D* back_buffer = NULL;
    HRESULT hr = g_pSwapChain->lpVtbl->GetBuffer(g_pSwapChain, 0,
        &IID_ID3D11Texture2D, (void**)&back_buffer);
    if (FAILED(hr) || !back_buffer) return;
    hr = g_pd3dDevice->lpVtbl->CreateRenderTargetView(g_pd3dDevice,
        (ID3D11Resource*)back_buffer, NULL, &g_mainRenderTargetView);
    back_buffer->lpVtbl->Release(back_buffer);
    if (FAILED(hr)) g_mainRenderTargetView = NULL;
}

void CleanupRenderTarget() {
    if (g_mainRenderTargetView) { g_mainRenderTargetView->lpVtbl->Release(g_mainRenderTargetView); g_mainRenderTargetView = NULL; }
}

LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (cImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
        return true;

    switch (msg) {
    case WM_SIZE:
        if (g_pd3dDevice != NULL && g_pSwapChain != NULL && wParam != SIZE_MINIMIZED &&
            LOWORD(lParam) > 0 && HIWORD(lParam) > 0) {
            CleanupRenderTarget();
            if (SUCCEEDED(g_pSwapChain->lpVtbl->ResizeBuffers(g_pSwapChain, 0,
                (UINT)LOWORD(lParam), (UINT)HIWORD(lParam), DXGI_FORMAT_UNKNOWN, 0))) {
                CreateRenderTarget();
            }
        }
        return 0;
    case WM_SYSCOMMAND:
        if ((wParam & 0xfff0) == SC_KEYMENU) 
            return 0;
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}
