#pragma once

// Force-included by scripts/build-windows-clang.ps1: the few names LYNX's sources take from the MinGW (zig) headers of the
// official Windows build, for clang++ with Visual Studio's own headers and libraries. Not used by any other build.

#ifdef __cplusplus
#if __clang_major__ < 19 // (Visual Studio 17.14's <source_location> wants clang 19)
#define __builtin_FUNCSIG() __builtin_FUNCTION()
#endif
// clang before 19 refuses a private member of std::shared_ptr that std::make_shared uses as a friend: <memory>'s own classes,
// and nothing else, are opened here. (Not -fno-access-control: with it juce::String's private `operator bool` counts, and
// every two strings compare as equal in a std::tuple.)
#include <algorithm>
#include <atomic>
#include <compare>
#include <exception>
#include <functional>
#include <iosfwd>
#include <string>
#include <typeinfo>
#include <utility>
#define private public
#include <memory>
#undef private
#include <regex>
#define multiline ECMAScript // std::regex::multiline: Visual Studio's ^ and $ always match at line ends
#endif

#include <intrin.h>
#include <io.h>
#include <stddef.h>
#include <sys/stat.h>
#include <sys/types.h>

typedef ptrdiff_t ssize_t;

#ifdef __cplusplus
inline int chmod (const wchar_t* path, int mode) { return _wchmod (path, ((mode & 0400) != 0 ? _S_IREAD : 0) | ((mode & 0200) != 0 ? _S_IWRITE : 0)); }
#endif
