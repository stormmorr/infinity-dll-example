#pragma once

#include <winrt/Windows.Foundation.h>
#include <string>
#include <stdexcept>
#include <type_traits>
#include <vector>
#include <windows.h>

#include "InfinityAPI.h" // same header as DLL exports

class InfinityClient
{
public:
    InfinityClient()
    {
        m_module = LoadPackagedLibrary(L"InfinityDll.dll", 0);
        if(!m_module)
            throw std::runtime_error("Failed to load InfinityDll.dll");

        try
        {
            LoadFunctions();
            m_obj = m_Create();
            if(!m_obj)
                throw std::runtime_error("Infinity_Create returned null");
        }
        catch (...)
        {
            FreeLibrary(m_module);
            m_module = nullptr;
            throw;
        }
    }

    InfinityClient(const InfinityClient&) = delete;
    InfinityClient& operator=(const InfinityClient&) = delete;

    ~InfinityClient()
    {
        if(m_obj && m_Destroy)
            m_Destroy(m_obj);
        if(m_module)
            FreeLibrary(m_module);
    }

    void PushCharString(const std::string& s)
    {
        m_PushCharString(m_obj, s.c_str());
    }

    void PushDigitString(const std::string& s)
    {
        m_PushDigitString(m_obj, s.c_str());
    }

    void PushBoolStr(const std::string& s)
    {
        m_PushBoolVec(m_obj, s.c_str());
    }

    void PushBoolVec(const std::vector<bool>& v)
    {
        std::vector<uint8_t> raw;
        raw.reserve(v.size());
        for (bool b : v) raw.push_back(b ? 1u : 0u);

        m_PushBoolVecRaw(m_obj, raw.data(), raw.size());
    }

    void Clear_All()
    {
        m_Clear_All(m_obj);
    }

    void LaunchCompression()
    {
        m_LaunchCompression(m_obj);
    }

    std::string GetShareChain()
    {
        wchar_t* ptr = nullptr;
        size_t len = 0;

        int rc = m_GetShareChain(m_obj, &ptr, &len);

        if(rc != 0 || ptr == nullptr)
            {
            throw std::runtime_error("GetShareChain() failed");
            }

        std::wstring wresult(ptr); // reads until NUL
        m_FreeMemory(m_obj, ptr);

        // Convert wide string to narrow string
        std::string result(wresult.begin(), wresult.end());
        return result;
    }

    std::string GetDigitString()
    {
        wchar_t* ptr = nullptr;
        size_t len = 0;

        int rc = m_GetDigitString(m_obj, &ptr, &len);

        if(rc != 0 || ptr == nullptr)
            {
            return "GetDigitString() Error"; // or throw
            }

        std::wstring wresult(ptr); // reads until NUL
        m_FreeMemory(m_obj, ptr);

        // Convert wide string to narrow string
        std::string result(wresult.begin(), wresult.end());
        return result;
    }

    std::string GetCharString()
    {
        wchar_t* ptr = nullptr;
        size_t len = 0;

        if (!m_GetCharString) throw std::runtime_error("m_GetCharString is null");
        if (!m_obj)           throw std::runtime_error("m_obj is null");

        int rc = m_GetCharString(m_obj, &ptr, &len);

        if(rc != 0 || ptr == nullptr)
            {
            return "GetCharString() Error"; // or throw
            }

        std::wstring wresult(ptr); // reads until NUL
        m_FreeMemory(m_obj, ptr);

        // Convert wide string to narrow string
        std::string result(wresult.begin(), wresult.end());
        return result;
    }

    std::vector<bool> GetBoolVec()
    {
        std::vector<bool> f_ResultVector;
        wchar_t* ptr = nullptr;
        size_t len = 0;

        if (!m_GetBoolVec) throw std::runtime_error("m_GetBoolVec is null");
        if (!m_obj)        throw std::runtime_error("m_obj is null");

        int rc = m_GetBoolVec(m_obj, &ptr, &len);

        if(rc != 0 || ptr == nullptr)
            {
            throw std::runtime_error("GetBoolVec() failed");
            }

        std::wstring wresult(ptr); // reads until NUL
        m_FreeMemory(m_obj, ptr);

        // Convert wide string to narrow string
        std::string result(wresult.begin(), wresult.end());

        for(size_t f_Data = 0; f_Data < result.size(); f_Data++)
            {
            bool f_Bool = ((result.at(f_Data) == '1') ? true : false);

            f_ResultVector.push_back(f_Bool);
            }

        return f_ResultVector;
    }

    std::string GetBoolStr()
    {
        wchar_t* ptr = nullptr;
        size_t len = 0;

        int rc = m_GetBoolVec(m_obj, &ptr, &len);

        if(rc != 0 || ptr == nullptr)
            {
            return "GetBoolStr() Error"; // or throw
            }

        std::wstring wresult(ptr); // reads until NUL
        m_FreeMemory(m_obj, ptr);

        // Convert wide string to narrow string
        std::string result(wresult.begin(), wresult.end());
        return result;
    }

    void UncompressShareChain(const std::string& s)
    {
        m_UncompressShareChain(m_obj, s.c_str());
    }

private:
    using Create_t                = void*        (*)();
    using Destroy_t               = void         (*)(void*);
    using PushCharString_t        = void         (*)(void*, const char*);
    using PushDigitString_t       = void         (*)(void*, const char*);
    using PushBoolVec_t           = void         (*)(void*, const char*);
    using PushBoolVecRaw_t        = void         (*)(void*, const uint8_t*, size_t);
    using UncompressShareChain_t  = void         (*)(void*, const char*);
    using Clear_All_t             = void         (*)(void*);
    using LaunchCompression_t     = void         (*)(void*);
    using GetShareChain_t         = int          (*)(void*, wchar_t**, size_t*);
    using GetDigitString_t        = int          (*)(void*, wchar_t**, size_t*);
    using GetCharString_t         = int          (*)(void*, wchar_t**, size_t*);
    using GetBoolVec_t            = int          (*)(void*, wchar_t**, size_t*);
	using FreeMemory_t            = void         (*)(void*, wchar_t*);

    // replace LoadFunctions() with this
    void LoadFunctions()
    {
        auto load = [this](auto& fn, const char* name) {
            fn = reinterpret_cast<std::decay_t<decltype(fn)>>(GetProcAddress(m_module, name));
            if (!fn) {
                std::string msg = "Missing export: ";
                msg += name;
                throw std::runtime_error(msg);
            }
        };

        load(m_Create,               "Infinity_Create");
        load(m_Destroy,              "Infinity_Destroy");
        load(m_PushCharString,       "Infinity_PushCharString");
        load(m_PushDigitString,      "Infinity_PushDigitString");
        load(m_PushBoolVec,          "Infinity_PushBoolVec");
        load(m_PushBoolVecRaw,       "Infinity_PushBoolVectorRaw");
        load(m_UncompressShareChain, "Infinity_UncompressShareChain");
        load(m_Clear_All,            "Infinity_Clear_All");
        load(m_LaunchCompression,    "Infinity_LaunchCompression");
        load(m_GetShareChain,        "Infinity_GetShareChain");
        load(m_GetDigitString,       "Infinity_GetDigitString");
        load(m_GetCharString,        "Infinity_GetCharString");
        load(m_GetBoolVec,           "Infinity_GetBoolVector");
        load(m_FreeMemory,           "Infinity_FreeMemory");
    }

#if 0
    void LoadFunctions()
    {
        m_Create                = reinterpret_cast<Create_t>(GetProcAddress(m_module, "Infinity_Create"));
        m_Destroy               = reinterpret_cast<Destroy_t>(GetProcAddress(m_module, "Infinity_Destroy"));
        m_PushCharString        = reinterpret_cast<PushCharString_t>(GetProcAddress(m_module, "Infinity_PushCharString"));
        m_PushDigitString       = reinterpret_cast<PushDigitString_t>(GetProcAddress(m_module, "Infinity_PushDigitString"));
        m_PushBoolVec           = reinterpret_cast<PushBoolVec_t>(GetProcAddress(m_module, "Infinity_PushBoolVec"));
        m_PushBoolVecRaw        = reinterpret_cast<PushBoolVecRaw_t>(GetProcAddress(m_module, "Infinity_PushBoolVectorRaw"));
        m_UncompressShareChain  = reinterpret_cast<UncompressShareChain_t>(GetProcAddress(m_module, "Infinity_UncompressShareChain"));
        m_Clear_All             = reinterpret_cast<Clear_All_t>(GetProcAddress(m_module, "Infinity_Clear_All"));
        m_LaunchCompression     = reinterpret_cast<LaunchCompression_t>(GetProcAddress(m_module, "Infinity_LaunchCompression"));
        m_GetShareChain         = reinterpret_cast<GetShareChain_t>(GetProcAddress(m_module, "Infinity_GetShareChain"));
        m_GetDigitString        = reinterpret_cast<GetDigitString_t>(GetProcAddress(m_module, "Infinity_GetDigitString"));
        m_GetCharString         = reinterpret_cast<GetCharString_t>(GetProcAddress(m_module, "Infinity_GetCharString"));
        m_GetBoolVec            = reinterpret_cast<GetBoolVec_t>(GetProcAddress(m_module, "Infinity_GetBoolVector"));
		m_FreeMemory            = reinterpret_cast<FreeMemory_t>(GetProcAddress(m_module, "Infinity_FreeMemory"));

        if(!m_Create || !m_Destroy || !m_PushCharString || !m_PushDigitString ||
           !m_LaunchCompression || !m_GetShareChain || !m_GetDigitString ||
           !m_GetCharString || !m_UncompressShareChain || !m_PushBoolVec || !m_PushBoolVecRaw || !m_GetBoolVec || !m_FreeMemory || !m_Clear_All)
        {
            throw std::runtime_error("Failed to resolve one or more Infinity.dll exports");
        }
    }
#endif

    HMODULE m_module{ nullptr };
    void*   m_obj{ nullptr };

    Create_t                m_Create{ nullptr };
    Destroy_t               m_Destroy{ nullptr };
    PushCharString_t        m_PushCharString{ nullptr };
    PushDigitString_t       m_PushDigitString{ nullptr };
    PushBoolVec_t           m_PushBoolVec{ nullptr };
    PushBoolVecRaw_t        m_PushBoolVecRaw{ nullptr };
    LaunchCompression_t     m_LaunchCompression{ nullptr };
    Clear_All_t             m_Clear_All{ nullptr };
    GetShareChain_t         m_GetShareChain{ nullptr };
    GetDigitString_t        m_GetDigitString{ nullptr };
    GetCharString_t         m_GetCharString{ nullptr };
    GetBoolVec_t            m_GetBoolVec{ nullptr };
    UncompressShareChain_t  m_UncompressShareChain{ nullptr };
    FreeMemory_t            m_FreeMemory{ nullptr };
};