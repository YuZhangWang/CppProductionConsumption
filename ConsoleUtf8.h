/*
 * @author: YuZhangWang
 * @date: 2026-12-02 23:40:37
 * @link: https://yuzhang.wang/
 */

#pragma once

#ifdef _WIN32
#include <windows.h>

#ifdef __cplusplus
namespace
{
struct ConsoleUtf8Initializer
{
    ConsoleUtf8Initializer()
    {
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    }
};

const ConsoleUtf8Initializer GlobalConsoleUtf8Initializer;
}  // namespace
#else
static void ConfigureConsoleUtf8(void) __attribute__((constructor));

static void ConfigureConsoleUtf8(void)
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}
#endif
#endif
