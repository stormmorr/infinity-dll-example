/*

Infinity - osirem.com
Copyright OSIREM LTD (C) 2023

This source is proprietary, and cannot be used, in part or in full without
the express permission of the original author. The original author retain the
rights to use, modify, and/or relicense this code without notice.

*/

#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include <cstddef>

class Infinity_Global
{
public:
    Infinity_Global();

    void acPush_Digit_String(std::string f_String);
    void acPush_Char_String(std::string f_String);

    void acPush_Digit_Vector(std::vector<int> f_Input);
    void acPush_Char_Vector(std::vector<char> f_Input);

    // add in public:
    void acPush_Bool_String(const std::string& bitString);          // NEW
    void acPush_Bool_Vector_Raw(const uint8_t* data, size_t count); // NEW

    void acClear_All(void);

    void acLaunch_Compression(void);

    void acUncompress(std::string f_ShareChain);

    int ac_Get_ShareChain(wchar_t** outStr, size_t* outLen);
    int ac_Get_Digit(wchar_t** outStr, size_t* outLen);
    int ac_Get_Digit_String(wchar_t** outStr, size_t* outLen);
    int ac_Get_Char(wchar_t** outStr, size_t* outLen);
    int ac_Get_Bool(wchar_t** outStr, size_t* outLen);

	void FreeMemory(wchar_t* ptr);

    uint64_t m_Activate_Count;

private:
    std::string m_ShareChain;
    std::vector<int>  m_Digits;
    std::vector<char> m_Chars;
};