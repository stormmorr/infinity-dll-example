/*

InfinityAPI - osirem.com
Copyright OSIREM LTD (C) 2023

This source is proprietary, and cannot be used, in part or in full without
the express permission of the original author. The original author retain the
rights to use, modify, and/or relicense this code without notice.
*/

#ifndef INFINITY_API_EXPORTS
#define INFINITY_API_EXPORTS

#include <cstdint>
#include <cstddef>

// Configuration:
//  - Define INFINITY_STATIC in project settings for static lib (no __declspec)
//  - Define INFINITY_DLL_EXPORTS when building the DLL
//  - Define neither when consuming the DLL

#ifdef INFINITY_DLL_EXPORTS
    #define INFINITY_API __declspec(dllexport)
#else
    #define INFINITY_API __declspec(dllimport)
#endif

#ifdef __cplusplus
extern "C" {
#endif

// Public C API – declarations only

INFINITY_API bool        InitializeLicense();
INFINITY_API const char* GetLastLicenseError();
INFINITY_API bool        ValidateLicense();
INFINITY_API int         GetDaysRemaining();
INFINITY_API void        ShutdownLicense();
INFINITY_API int         PerformSecureCalculation(int a, int b);

INFINITY_API void*       Infinity_Create();
INFINITY_API void        Infinity_Destroy(void* obj);

INFINITY_API void        Infinity_PushCharString(void* obj, const char* str);
INFINITY_API void        Infinity_PushDigitString(void* obj, const char* str);

INFINITY_API void        Infinity_PushBoolVec(void* obj, const char* s); // existing
INFINITY_API void        Infinity_PushBoolVectorRaw(void* obj, const uint8_t* data, size_t count); // NEW

INFINITY_API void        Infinity_UncompressShareChain(void* obj, const char* str);
INFINITY_API void        Infinity_Clear_All(void* obj);
INFINITY_API void        Infinity_LaunchCompression(void* obj);

INFINITY_API int         Infinity_GetShareChain(void* obj, wchar_t** outStr, size_t* outLen);
INFINITY_API int         Infinity_GetDigitString(void* obj, wchar_t** outStr, size_t* outLen);
INFINITY_API int         Infinity_GetCharString(void* obj, wchar_t** outStr, size_t* outLen);
INFINITY_API int         Infinity_GetBoolVector(void* obj, wchar_t** outStr, size_t* outLen);

INFINITY_API void        Infinity_FreeMemory(void* obj, wchar_t* ptr);

#ifdef __cplusplus
}
#endif

#endif