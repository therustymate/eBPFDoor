/*
 * =============================================================================
 * MDK - Malware Development Kit for Windows Red Teaming
 * =============================================================================
 * https://github.com/therustymate/MDK
 *
 * MDK Build Version:       v0.1.0
 * MDK Build Date (UTC):    2026-12-11
 * MDK Build Git Commit:    d8a8de9cc4cc
 * MDK Build Root:          .
 * MDK Build Output:        dist/mdk.hpp
 * MDK Build Modules:       core, crt, obfuscation, winapi, wintypes
 *
 * Copyright (c) 2026 @therustymate
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

// ===== BEGIN mdk/core/prologue.hpp =====

// GCC Optimization Prevention Begin
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC push_options
#pragma GCC optimize ("no-tree-loop-distribute-patterns")
#endif

// Clang Optimization Prevention Begin
#if !defined(__GNUC__)  && defined(__clang__)
#pragma clang optimize off
#endif
// ===== END mdk/core/prologue.hpp =====

// ===== BEGIN mdk/core/compiler.hpp =====

#define MDK_COMPILER_UNKNOWN       0
#define MDK_COMPILER_MSVC          1
#define MDK_COMPILER_GCC           2
#define MDK_COMPILER_CLANG         3
#define MDK_COMPILER_APPLE_CLANG   4
#define MDK_COMPILER_INTEL         5
#define MDK_COMPILER_INTEL_LLVM    6

#if defined(__INTEL_LLVM_COMPILER)

    #define MDK_COMPILER MDK_COMPILER_INTEL_LLVM
    #define MDK_COMPILER_NAME "Intel LLVM"
    #define MDK_COMPILER_VERSION_MAJOR (__INTEL_LLVM_COMPILER / 10000)
    #define MDK_COMPILER_VERSION_MINOR (__INTEL_LLVM_COMPILER / 100 % 100)
    #define MDK_COMPILER_VERSION_PATCH (__INTEL_LLVM_COMPILER % 100)

#elif defined(__INTEL_COMPILER)

    #define MDK_COMPILER MDK_COMPILER_INTEL
    #define MDK_COMPILER_NAME "Intel Classic"

    #if __INTEL_COMPILER >= 2021
        #define MDK_COMPILER_VERSION_MAJOR __INTEL_COMPILER
        #define MDK_COMPILER_VERSION_MINOR __INTEL_COMPILER_UPDATE
        #define MDK_COMPILER_VERSION_PATCH 0
    #else
        #define MDK_COMPILER_VERSION_MAJOR (__INTEL_COMPILER / 100)
        #define MDK_COMPILER_VERSION_MINOR (__INTEL_COMPILER / 10 % 10)
        #define MDK_COMPILER_VERSION_PATCH (__INTEL_COMPILER % 10)
    #endif

#elif defined(__clang__) && defined(__apple_build_version__)

    #define MDK_COMPILER MDK_COMPILER_APPLE_CLANG
    #define MDK_COMPILER_NAME "Apple Clang"
    #define MDK_COMPILER_VERSION_MAJOR __clang_major__
    #define MDK_COMPILER_VERSION_MINOR __clang_minor__
    #define MDK_COMPILER_VERSION_PATCH __clang_patchlevel__

#elif defined(__clang__)

    #define MDK_COMPILER MDK_COMPILER_CLANG
    #define MDK_COMPILER_NAME "Clang"
    #define MDK_COMPILER_VERSION_MAJOR __clang_major__
    #define MDK_COMPILER_VERSION_MINOR __clang_minor__
    #define MDK_COMPILER_VERSION_PATCH __clang_patchlevel__

#elif defined(_MSC_VER)

    #define MDK_COMPILER MDK_COMPILER_MSVC
    #define MDK_COMPILER_NAME "MSVC"
    #define MDK_COMPILER_VERSION_MAJOR (_MSC_VER / 100)
    #define MDK_COMPILER_VERSION_MINOR (_MSC_VER % 100)
    #define MDK_COMPILER_VERSION_PATCH (_MSC_FULL_VER % 100000)

#elif defined(__GNUC__)

    #define MDK_COMPILER MDK_COMPILER_GCC
    #define MDK_COMPILER_NAME "GCC"
    #define MDK_COMPILER_VERSION_MAJOR __GNUC__
    #define MDK_COMPILER_VERSION_MINOR __GNUC_MINOR__
    #define MDK_COMPILER_VERSION_PATCH __GNUC_PATCHLEVEL__

#else

    #define MDK_COMPILER MDK_COMPILER_UNKNOWN
    #define MDK_COMPILER_NAME "Unknown"
    #define MDK_COMPILER_VERSION_MAJOR 0
    #define MDK_COMPILER_VERSION_MINOR 0
    #define MDK_COMPILER_VERSION_PATCH 0

#endif

#define MDK_COMPILER_VERSION_ENCODE(major, minor, patch) \
    ((((major) + 0ULL) << 48) | \
     (((minor) + 0ULL) << 32) | \
      ((patch) + 0ULL))

#define MDK_COMPILER_VERSION_NUMBER \
    MDK_COMPILER_VERSION_ENCODE( \
        MDK_COMPILER_VERSION_MAJOR, \
        MDK_COMPILER_VERSION_MINOR, \
        MDK_COMPILER_VERSION_PATCH \
    )

namespace mdk {

    enum class CompilerType : unsigned {
        Unknown    = MDK_COMPILER_UNKNOWN,
        MSVC       = MDK_COMPILER_MSVC,
        GCC        = MDK_COMPILER_GCC,
        Clang      = MDK_COMPILER_CLANG,
        AppleClang = MDK_COMPILER_APPLE_CLANG,
        Intel      = MDK_COMPILER_INTEL,
        IntelLLVM  = MDK_COMPILER_INTEL_LLVM
    };

    struct Compiler {
        CompilerType type;
        const char* name;

        unsigned major;
        unsigned minor;
        unsigned patch;

        constexpr Compiler(
            CompilerType type,
            const char* name,
            unsigned major,
            unsigned minor,
            unsigned patch
        ) noexcept
            : type(type),
              name(name),
              major(major),
              minor(minor),
              patch(patch) {}

        constexpr unsigned long long encode() const noexcept {
            return MDK_COMPILER_VERSION_ENCODE(
                major,
                minor,
                patch
            );
        }
    };

    [[nodiscard]]
    constexpr Compiler compiler() noexcept {
        return Compiler(
            static_cast<CompilerType>(MDK_COMPILER),
            MDK_COMPILER_NAME,
            MDK_COMPILER_VERSION_MAJOR,
            MDK_COMPILER_VERSION_MINOR,
            MDK_COMPILER_VERSION_PATCH
        );
    }

    [[nodiscard]]
    constexpr CompilerType compiler_type() noexcept {
        return static_cast<CompilerType>(MDK_COMPILER);
    }

    [[nodiscard]]
    constexpr const char* compiler_name() noexcept {
        return MDK_COMPILER_NAME;
    }

}
// ===== END mdk/core/compiler.hpp =====

// ===== BEGIN mdk/core/version.hpp =====

#define MDK_VERSION_MAJOR 0
#define MDK_VERSION_MINOR 1
#define MDK_VERSION_PATCH 0

#define MDK_DETAIL_STRINGIFY_IMPL(x) #x
#define MDK_DETAIL_STRINGIFY(x) MDK_DETAIL_STRINGIFY_IMPL(x)

#define MDK_VERSION_STRING \
    MDK_DETAIL_STRINGIFY(MDK_VERSION_MAJOR) "." \
    MDK_DETAIL_STRINGIFY(MDK_VERSION_MINOR) "." \
    MDK_DETAIL_STRINGIFY(MDK_VERSION_PATCH)

#define MDK_VERSION_ENCODE(major, minor, patch) (((major) << 16) | ((minor) << 8) | (patch))

#define MDK_VERSION_NUMBER \
    MDK_VERSION_ENCODE( \
        MDK_VERSION_MAJOR, \
        MDK_VERSION_MINOR, \
        MDK_VERSION_PATCH \
    )

namespace mdk {

    struct Version {
        unsigned major;
        unsigned minor;
        unsigned patch;

        constexpr Version(unsigned major, unsigned minor, unsigned patch) noexcept
            : major(major),
            minor(minor),
            patch(patch) {}

        constexpr unsigned encode() const noexcept {
            return (major << 16) | (minor << 8) | patch;
        }
    };

    constexpr Version version() noexcept {
        return Version(
            MDK_VERSION_MAJOR,
            MDK_VERSION_MINOR,
            MDK_VERSION_PATCH
        );
    }

    constexpr const char* version_string() noexcept {
        return MDK_VERSION_STRING;
    }

}
// ===== END mdk/core/version.hpp =====

// ===== BEGIN mdk/crt/memory/chr.hpp =====

#include <cstddef>

namespace mdk {

    [[nodiscard]]
    inline const void* c_memchr(const void* src, int value, std::size_t n) noexcept {
        auto* p = static_cast<const unsigned char*>(src);
        const auto byte = static_cast<unsigned char>(value);

        for (std::size_t i = 0; i < n; ++i) {
            if (p[i] == byte) {
                return p + i;
            }
        }

        return nullptr;
    }

    [[nodiscard]]
    inline void* c_memchr(void* src, int value, std::size_t n) noexcept {
        return const_cast<void*>(
            c_memchr(static_cast<const void*>(src), value, n)
        );
    }

}
// ===== END mdk/crt/memory/chr.hpp =====

// ===== BEGIN mdk/crt/memory/cmp.hpp =====

#include <cstddef>

namespace mdk {

    [[nodiscard]]
    inline int c_memcmp(const void* a, const void* b, std::size_t n) noexcept {
        auto* p = static_cast<const unsigned char*>(a);
        auto* q = static_cast<const unsigned char*>(b);

        for (std::size_t i = 0; i < n; ++i) {
            if (p[i] != q[i]) {
                return static_cast<int>(p[i]) - static_cast<int>(q[i]);
            }
        }

        return 0;
    }

}
// ===== END mdk/crt/memory/cmp.hpp =====

// ===== BEGIN mdk/crt/memory/cpy.hpp =====

#include <cstddef>

namespace mdk {

    [[nodiscard]]
    inline void* c_memcpy(void* dst, const void* src, std::size_t n) noexcept {
        auto* dest = static_cast<unsigned char*>(dst);
        auto* source = static_cast<const unsigned char*>(src);

        for (std::size_t i = 0; i < n; ++i) {
            dest[i] = source[i];
        }

        return dst;
    }

}
// ===== END mdk/crt/memory/cpy.hpp =====

// ===== BEGIN mdk/crt/memory/move.hpp =====

#include <cstddef>

namespace mdk {

    [[nodiscard]]
    inline void* c_memmove(void* dst, const void* src, std::size_t n) noexcept {
        auto* dest = static_cast<unsigned char*>(dst);
        auto* source = static_cast<const unsigned char*>(src);

        if (dest == source || n == 0) { return dst; }

        if (dest < source) {
            for (std::size_t i = 0; i < n; ++i) {
                dest[i] = source[i];
            }
        } else {
            for (std::size_t i = n; i > 0; --i) {
                dest[i - 1] = source[i - 1];
            }
        }

        return dst;
    }

}
// ===== END mdk/crt/memory/move.hpp =====

// ===== BEGIN mdk/crt/memory/set.hpp =====

#include <cstddef>

namespace mdk {

    [[nodiscard]]
    inline void* c_memset(void* dst, int value, std::size_t n) noexcept {
        auto* dest = static_cast<unsigned char*>(dst);
        const auto byte = static_cast<unsigned char>(value);

        for (std::size_t i = 0; i < n; ++i) {
            dest[i] = byte;
        }

        return dst;
    }

}
// ===== END mdk/crt/memory/set.hpp =====

// ===== BEGIN mdk/crt/string/case.hpp =====

namespace mdk {

    [[nodiscard]]
    constexpr int c_tolower(int c) noexcept {
        if (c >= 'A' && c <= 'Z') {
            return c + ('a' - 'A');
        }
        return c;
    }

    [[nodiscard]]
    constexpr int c_toupper(int c) noexcept {
        if (c >= 'a' && c <= 'z') {
            return c - ('a' - 'A');
        }
        return c;
    }

    [[nodiscard]]
    constexpr wchar_t c_towlower(wchar_t wc) noexcept {
        if (wc >= L'A' && wc <= L'Z') {
            return wc + (L'a' - L'A');
        }
        return wc;
    }

    [[nodiscard]]
    constexpr wchar_t c_towupper(wchar_t wc) noexcept {
        if (wc >= L'a' && wc <= L'z') {
            return wc - (L'a' - L'A');
        }
        return wc;
    }

}
// ===== END mdk/crt/string/case.hpp =====

// ===== BEGIN mdk/crt/string/cat.hpp =====

#include <cstddef>

namespace mdk {

    [[nodiscard]]
    constexpr char* c_strcat(char* dst, const char* src) noexcept {
        char* p = dst;

        while (*dst != '\0') { ++dst; }
        while ((*dst = *src) != '\0') { ++dst; ++src; }

        return p;
    }

    [[nodiscard]]
    constexpr char* c_strncat(char* dst, const char* src, std::size_t n) noexcept {
        char* p = dst;
        std::size_t i = 0;

        while (*dst != '\0') { ++dst; }
        for (; i < n && src[i] != '\0'; ++i) { dst[i] = src[i]; }

        dst[i] = '\0';
        return p;
    }

    [[nodiscard]]
    constexpr wchar_t* c_wcscat(wchar_t* dst, const wchar_t* src) noexcept {
        wchar_t* p = dst;

        while (*dst != L'\0') { ++dst; }
        while ((*dst = *src) != L'\0') { ++dst; ++src; }
        
        return p;
    }

    [[nodiscard]]
    constexpr wchar_t* c_wcsncat(wchar_t* dst, const wchar_t* src, std::size_t n) noexcept {
        wchar_t* p = dst;
        std::size_t i = 0;

        while (*dst != L'\0') { ++dst; }
        for (; i < n && src[i] != L'\0'; ++i) { dst[i] = src[i]; }

        dst[i] = L'\0';
        return p;
    }

}
// ===== END mdk/crt/string/cat.hpp =====

// ===== BEGIN mdk/crt/string/chr.hpp =====

namespace mdk {

    [[nodiscard]]
    constexpr const char* c_strchr(const char* s, int c) noexcept {
        const char chr = static_cast<char>(c);

        while (*s != chr) {
            if (*s == '\0') { return nullptr; }
            ++s;
        }

        return s;
    }

    [[nodiscard]]
    constexpr const char* c_strrchr(const char* s, int c) noexcept {
        const char chr = static_cast<char>(c);
        const char* p = nullptr;

        do {
            if (*s == chr) { p = s; }
        } while (*s++ != '\0');

        return p;
    }

    [[nodiscard]]
    constexpr const wchar_t* c_wcschr(const wchar_t* s, wchar_t c) noexcept {
        while (*s != c) {
            if (*s == L'\0') { return nullptr; }
            ++s;
        }

        return s;
    }

    [[nodiscard]]
    constexpr const wchar_t* c_wcsrchr(const wchar_t* s, wchar_t c) noexcept {
        const wchar_t* p = nullptr;

        do {
            if (*s == c) { p = s; }
        } while (*s++ != L'\0');

        return p;
    }

    // Mutable overloads

    [[nodiscard]]
    constexpr char* c_strchr(char* s, int c) noexcept {
        return const_cast<char*>(
            c_strchr(static_cast<const char*>(s), c)
        );
    }

    [[nodiscard]]
    constexpr char* c_strrchr(char* s, int c) noexcept {
        return const_cast<char*>(
            c_strrchr(static_cast<const char*>(s), c)
        );
    }

    [[nodiscard]]
    constexpr wchar_t* c_wcschr(wchar_t* s, wchar_t c) noexcept {
        return const_cast<wchar_t*>(
            c_wcschr(static_cast<const wchar_t*>(s), c)
        );
    }

    [[nodiscard]]
    constexpr wchar_t* c_wcsrchr(wchar_t* s, wchar_t c) noexcept {
        return const_cast<wchar_t*>(
            c_wcsrchr(static_cast<const wchar_t*>(s), c)
        );
    }

}
// ===== END mdk/crt/string/chr.hpp =====

// ===== BEGIN mdk/crt/string/cmp.hpp =====

#include <cstddef>
#include <type_traits>

namespace mdk {

    [[nodiscard]]
    constexpr int c_strcmp(const char* src, const char* dst) noexcept {
        while (*src && (*src == *dst)) { ++src; ++dst; }

        const auto x = static_cast<unsigned char>(*src);
        const auto y = static_cast<unsigned char>(*dst);
        
        return (x > y) - (x < y);
    }

    [[nodiscard]]
    constexpr int c_strncmp(const char* src, const char* dst, std::size_t n) noexcept {
        for (std::size_t i = 0; i < n; ++i) {
            const auto x = static_cast<unsigned char>(src[i]);
            const auto y = static_cast<unsigned char>(dst[i]);

            if (x != y) { return (x > y) - (x < y); }

            if (x == '\0') { break; }
        }

        return 0;
    }

    [[nodiscard]]
    constexpr int c_wcscmp(const wchar_t* src, const wchar_t* dst) noexcept {
        while (*src && (*src == *dst)) { ++src; ++dst; }
        
        return (*src > *dst) - (*src < *dst);
    }

    [[nodiscard]]
    constexpr int c_wcsncmp(const wchar_t* src, const wchar_t* dst, std::size_t n) noexcept {
        for (std::size_t i = 0; i < n; ++i) {
            if (src[i] != dst[i] || src[i] == L'\0') {
                return (src[i] > dst[i]) - (src[i] < dst[i]);
            }
        }

        return 0;
    }
    
    [[nodiscard]]
    constexpr int c_stricmp(const char* src, const char* dst) noexcept {
        while (*src && *dst) {
            const auto x = c_tolower(static_cast<unsigned char>(*src));
            const auto y = c_tolower(static_cast<unsigned char>(*dst));

            if (x != y) { return (x > y) - (x < y); }

            ++src;
            ++dst;
        }

        const auto x = c_tolower(static_cast<unsigned char>(*src));
        const auto y = c_tolower(static_cast<unsigned char>(*dst));

        return (x > y) - (x < y);
    }

    [[nodiscard]]
    constexpr int c_strnicmp(const char* src, const char* dst, std::size_t n) noexcept {
        for (std::size_t i = 0; i < n; ++i) {
            const auto x = c_tolower(static_cast<unsigned char>(src[i]));
            const auto y = c_tolower(static_cast<unsigned char>(dst[i]));

            if (x != y) { return (x > y) - (x < y); }
            if (x == '\0') { break; }
        }

        return 0;
    }

    [[nodiscard]]
    constexpr int c_wcsicmp(const wchar_t* src, const wchar_t* dst) noexcept {
        while (*src && *dst) {
            const auto x = c_towlower(*src);
            const auto y = c_towlower(*dst);

            if (x != y) { return (x > y) - (x < y); }

            ++src;
            ++dst;
        }

        const auto x = c_towlower(*src);
        const auto y = c_towlower(*dst);

        return (x > y) - (x < y);
    }

    [[nodiscard]]
    constexpr int c_wcsnicmp(const wchar_t* src, const wchar_t* dst, std::size_t n) noexcept {
        for (std::size_t i = 0; i < n; ++i) {
            const auto x = c_towlower(src[i]);
            const auto y = c_towlower(dst[i]);

            if (x != y) { return (x > y) - (x < y); }
            if (x == L'\0') { break; }
        }

        return 0;
    }

}
// ===== END mdk/crt/string/cmp.hpp =====

// ===== BEGIN mdk/crt/string/cpy.hpp =====

#include <cstddef>

namespace mdk {

    [[nodiscard]]
    constexpr char* c_strcpy(char* dst, const char* src) noexcept {
        char* p = dst;
        while ((*dst = *src) != '\0')  { ++dst; ++src; }

        return p;
    }

    [[nodiscard]]
    constexpr char* c_strncpy(char* dst, const char* src, std::size_t n) noexcept {
        std::size_t i = 0;
        for (; i < n && src[i] != '\0'; ++i) { dst[i] = src[i]; }
        for (; i < n; ++i) { dst[i] = '\0'; }

        return dst;
    }

    [[nodiscard]]
    constexpr wchar_t* c_wcscpy(wchar_t* dst, const wchar_t* src) noexcept {
        wchar_t* p = dst;
        while ((*dst = *src) != L'\0') { ++dst; ++src; }

        return p;
    }

    [[nodiscard]]
    constexpr wchar_t* c_wcsncpy(wchar_t* dst, const wchar_t* src, std::size_t n) noexcept {
        std::size_t i = 0;
        for (; i < n && src[i] != L'\0'; ++i) { dst[i] = src[i]; }
        for (; i < n; ++i) { dst[i] = L'\0'; }

        return dst;
    }

}
// ===== END mdk/crt/string/cpy.hpp =====

// ===== BEGIN mdk/crt/string/len.hpp =====

#include <cstddef>

namespace mdk {

    [[nodiscard]]
    constexpr std::size_t c_strlen(const char *src) noexcept {
        if (!src) { return 0; }

        std::size_t i = 0;
        while (src[i] != '\0') { ++i; }

        return i;
    }

    [[nodiscard]]
    constexpr std::size_t c_strnlen(const char* src, std::size_t n) noexcept {
        if (!src) { return 0; }

        std::size_t i = 0;
        while (i < n && src[i] != '\0') { i++; }

        return i;
    }

    [[nodiscard]]
    constexpr std::size_t c_wcslen(const wchar_t* src) noexcept {
        if (!src) { return 0; }

        std::size_t i = 0;
        while (src[i] != L'\0') { ++i; }

        return i;
    }

    [[nodiscard]]
    constexpr std::size_t c_wcsnlen(const wchar_t* src, std::size_t n) noexcept {
        if (!src) { return 0; }

        std::size_t i = 0;
        while (i < n && src[i] != L'\0') { i++; }

        return i;
    }

}
// ===== END mdk/crt/string/len.hpp =====

// ===== BEGIN mdk/crt/string/str.hpp =====

namespace mdk {

    [[nodiscard]]
    constexpr const char* c_strstr(const char* str, const char* sub) noexcept {
        if (*sub == '\0') { return str; }

        for (; *str != '\0'; ++str) {
            const char* a = str;
            const char* b = sub;

            while (*a && *b && *a == *b) { ++a; ++b; }
            if (*b == '\0') { return str; }
        }

        return nullptr;
    }

    [[nodiscard]]
    constexpr const wchar_t* c_wcsstr(const wchar_t* str, const wchar_t* sub) noexcept {
        if (*sub == L'\0') { return str; }

        for (; *str != L'\0'; ++str) {
            const wchar_t* a = str;
            const wchar_t* b = sub;

            while (*a && *b && *a == *b) { ++a; ++b; }
            if (*b == L'\0') { return str; }
        }

        return nullptr;
    }

    [[nodiscard]]
    constexpr char* c_strstr(char* str, const char* sub) noexcept {
        return const_cast<char*>(
            c_strstr(static_cast<const char*>(str), sub)
        );
    }

    [[nodiscard]]
    constexpr wchar_t* c_wcsstr(wchar_t* str, const wchar_t* sub) noexcept {
        return const_cast<wchar_t*>(
            c_wcsstr(static_cast<const wchar_t*>(str), sub)
        );
    }

}
// ===== END mdk/crt/string/str.hpp =====

// ===== BEGIN mdk/crt/string/to.hpp =====

#include <cstddef>
#include <cstdint>

namespace mdk {

    inline constexpr std::size_t conversion_error = static_cast<std::size_t>(-1);

    static_assert(sizeof(wchar_t) == 2 || sizeof(wchar_t) == 4);

    namespace detail {

        template <bool Write>
        constexpr std::size_t encode_utf8(char* dst, const wchar_t* src, std::size_t n) noexcept {
            std::size_t out = 0;

            while (true) {
                if constexpr (Write) {
                    if (out == n) { return out; }
                }

                auto cp = static_cast<std::uint32_t>(*src++);

                if (cp < 0x80) {
                    if constexpr (Write) {
                        dst[out] = static_cast<char>(cp);
                    }

                    if (cp == 0) { return out; }

                    ++out;
                    continue;
                }

                if constexpr (sizeof(wchar_t) == 2) {
                    if (cp >= 0xD800 && cp <= 0xDBFF) {
                        const auto lo = static_cast<std::uint32_t>(*src);

                        if (lo < 0xDC00 || lo > 0xDFFF) { return conversion_error; }

                        ++src;
                        cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
                    }
                }

                if (cp > 0x10FFFF || (cp >= 0xD800 && cp <= 0xDFFF)) {
                    return conversion_error;
                }

                const std::size_t size = cp < 0x800 ? 2 : cp < 0x10000 ? 3 : 4;

                if constexpr (Write) {
                    if (size > n - out) { return out; }

                    if (size == 2) {
                        dst[out]     = static_cast<char>(0xC0 | (cp >> 6));
                        dst[out + 1] = static_cast<char>(0x80 | (cp & 0x3F));
                    } else if (size == 3) {
                        dst[out]     = static_cast<char>(0xE0 | (cp >> 12));
                        dst[out + 1] = static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
                        dst[out + 2] = static_cast<char>(0x80 | (cp & 0x3F));
                    } else {
                        dst[out]     = static_cast<char>(0xF0 | (cp >> 18));
                        dst[out + 1] = static_cast<char>(0x80 | ((cp >> 12) & 0x3F));
                        dst[out + 2] = static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
                        dst[out + 3] = static_cast<char>(0x80 | (cp & 0x3F));
                    }
                } else {
                    if (out >= conversion_error - size) { return conversion_error; }
                }

                out += size;
            }
        }

        template <bool Write>
        constexpr std::size_t decode_utf8(wchar_t* dst, const char* src, std::size_t n) noexcept {
            std::size_t out = 0;

            while (true) {
                if constexpr (Write) {
                    if (out == n) { return out; }
                }

                const auto byte = static_cast<unsigned char>(*src++);

                if (byte == 0) {
                    if constexpr (Write) {
                        dst[out] = L'\0';
                    }

                    return out;
                }

                if (byte < 0x80) {
                    if constexpr (Write) {
                        dst[out] = static_cast<wchar_t>(byte);
                    }

                    ++out;
                    continue;
                }

                std::uint32_t cp = 0;
                std::uint32_t min = 0;
                unsigned extra = 0;

                if (byte >= 0xC2 && byte <= 0xDF) {
                    cp = byte & 0x1F;
                    min = 0x80;
                    extra = 1;
                } else if (byte >= 0xE0 && byte <= 0xEF) {
                    cp = byte & 0x0F;
                    min = 0x800;
                    extra = 2;
                } else if (byte >= 0xF0 && byte <= 0xF4) {
                    cp = byte & 0x07;
                    min = 0x10000;
                    extra = 3;
                } else {
                    return conversion_error;
                }

                do {
                    const auto c = static_cast<unsigned char>(*src++);

                    if ((c & 0xC0) != 0x80) { return conversion_error; }

                    cp = (cp << 6) | (c & 0x3F);
                } while (--extra);

                if (cp < min || cp > 0x10FFFF || (cp >= 0xD800 && cp <= 0xDFFF)) {
                    return conversion_error;
                }

                if constexpr (sizeof(wchar_t) == 2) {
                    if (cp > 0xFFFF) {
                        if constexpr (Write) {
                            if (n - out < 2) { return out; }

                            cp -= 0x10000;

                            dst[out]     = static_cast<wchar_t>(0xD800 + (cp >> 10));
                            dst[out + 1] = static_cast<wchar_t>(0xDC00 + (cp & 0x3FF));
                        }

                        out += 2;
                        continue;
                    }
                }

                if constexpr (Write) {
                    dst[out] = static_cast<wchar_t>(cp);
                }

                ++out;
            }
        }

    }

    [[nodiscard]]
    constexpr std::size_t c_wcstombs(char* dst, const wchar_t* src, std::size_t n) noexcept {
        if (!src) { return conversion_error; }

        return dst ? detail::encode_utf8<true>(dst, src, n)
                   : detail::encode_utf8<false>(dst, src, n);
    }

    [[nodiscard]]
    constexpr std::size_t c_mbstowcs(wchar_t* dst, const char* src, std::size_t n) noexcept {
        if (!src) { return conversion_error; }

        return dst ? detail::decode_utf8<true>(dst, src, n)
                   : detail::decode_utf8<false>(dst, src, n);
    }

}
// ===== END mdk/crt/string/to.hpp =====

// ===== BEGIN mdk/obfuscation/prng_xor.hpp =====

#include <cstdint>
#include <cstddef>
#include <string>

/*
 * Fedora Host Test [December 7 2026]: obf_string
 * MDK_PRNG_XOR_OBFA: Hello World!
 * MDK_PRNG_XOR_OBFW: Hello World!
 */

namespace mdk::obf {
    template<typename T, std::size_t N>
    struct XOR_DATA {
        uint32_t seed;
        T data[N];
    };

    constexpr uint32_t _modulus() {
        return 0x7fffffffu;
    }

    constexpr uint32_t _prng(const uint16_t in) {
        return (in * 48271u) & _modulus();
    }

    template<std::size_t N>
    constexpr uint32_t _seed(const char(&entropy)[N], const uint32_t iv = 0) {
        auto value{iv};
        for (std::size_t i{0}; i < N; i++) {
            value = (value & (~0u << 8)) | ((value & 0xFFu) ^ static_cast<std::uint32_t>(static_cast<unsigned char>(entropy[i])));
            value = value << 8 | value  >> ((sizeof(value) * 8) - 8);
        }
        while (value > _modulus()) value = value >> 1;
        return value << 1 | 1;
    }

    template<typename CharT, std::size_t N>
    constexpr auto _crypt(const CharT(&input)[N], const uint32_t seed = 0) {
        XOR_DATA<CharT, N> blob{};
        blob.seed = seed;
        uint32_t stream = seed;
        for (uint32_t index = 0; index < N; index++) {
            blob.data[index] = static_cast<CharT>(
                static_cast<uint32_t>(input[index]) ^ stream);
            stream = _prng(stream);
        }
        return blob;
    }

    template<typename CharT, std::size_t N>
    std::basic_string<CharT> _decrypt(const XOR_DATA<CharT, N>& blob) {
        const XOR_DATA<CharT, N> plain = _crypt(blob.data, blob.seed);
        return std::basic_string<CharT>{ plain.data };
    }

    #define MDK_PRNG_XOR_OBFA(STRING) ([&] {                \
        constexpr auto _mdk = ::mdk::obf::_crypt(           \
            STRING, ::mdk::obf::_seed(__FILE__, __LINE__)); \
        return ::mdk::obf::_decrypt(_mdk);                  \
    }())

    #define MDK_PRNG_XOR_OBFW(STRING) ([&] {                \
        constexpr auto _mdk = ::mdk::obf::_crypt(           \
            STRING, ::mdk::obf::_seed(__FILE__, __LINE__)); \
        return ::mdk::obf::_decrypt(_mdk);                  \
    }())
}
// ===== END mdk/obfuscation/prng_xor.hpp =====

// ===== BEGIN mdk/winapi/GetModuleHandle.hpp =====
#ifdef _WIN32


// ===== BEGIN mdk/wintypes/sdk.hpp =====
#ifdef _WIN32


#if defined(_WIN32)

    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif

    #ifndef NOMINMAX
        #define NOMINMAX
    #endif

    #include <windows.h>
    #include <winternl.h>

#endif

#endif
// ===== END mdk/wintypes/sdk.hpp =====

// ===== BEGIN mdk/wintypes/peb.hpp =====
#ifdef _WIN32


// ===== BEGIN mdk/wintypes/ldr.hpp =====
#ifdef _WIN32


// ===== BEGIN mdk/wintypes/process.hpp =====
#ifdef _WIN32



namespace mdk::win32 {

    typedef struct _MDK_RTL_BALANCED_NODE {
        union {
            /* 0x0000 | 0x0000 */  struct _RTL_BALANCED_NODE * Children[2];  /* size: 16, align: 8 */
            struct {
                /* 0x0000 | 0x0000 */  struct _RTL_BALANCED_NODE * Left;  /* size: 8, align: 8 */
                /* 0x0008 | 0x0008 */  struct _RTL_BALANCED_NODE * Right;  /* size: 8, align: 8 */
            };  /* size: 16, align: 8 */
        };  /* size: 16, align: 8 */
        union {
            /* 0x0010 | 0x0000 */  UCHAR Red;  /* size: 1, align: 1 */
            /* 0x0010 | 0x0000 */  UCHAR Balance;  /* size: 1, align: 1 */
            /* 0x0010 | 0x0000 */  ULONG_PTR ParentValue;  /* size: 8, align: 8 */
        };  /* size: 8, align: 8 */
    } MDK_RTL_BALANCED_NODE, *MDK_PRTL_BALANCED_NODE;  /* total size: 0x18 (24) */
    typedef _MDK_RTL_BALANCED_NODE * MDK_PRTL_BALANCED_NODE;

    typedef struct _MDK_CURDIR {
        /* 0x0000 */  UNICODE_STRING DosPath;  /* size: 16, align: 8 */
        /* 0x0010 */  HANDLE Handle;  /* size: 8, align: 8 */
    } MDK_CURDIR, *MDK_PCURDIR;  /* total size: 0x18 (24) */
    typedef _MDK_CURDIR * MDK_PCURDIR;

    typedef struct _MDK_RTL_DRIVE_LETTER_CURDIR {
        /* 0x0000 */  USHORT Flags;  /* size: 2, align: 2 */
        /* 0x0002 */  USHORT Length;  /* size: 2, align: 2 */
        /* 0x0004 */  ULONG TimeStamp;  /* size: 4, align: 4 */
        /* 0x0008 */  STRING DosPath;  /* size: 16, align: 8 */
    } MDK_RTL_DRIVE_LETTER_CURDIR, *MDK_PRTL_DRIVE_LETTER_CURDIR;  /* total size: 0x18 (24) */
    typedef _MDK_RTL_DRIVE_LETTER_CURDIR * MDK_PRTL_DRIVE_LETTER_CURDIR;

    typedef struct _MDK_RTL_USER_PROCESS_PARAMETERS {
        /* 0x0000 */  ULONG MaximumLength;  /* size: 4, align: 4 */
        /* 0x0004 */  ULONG Length;  /* size: 4, align: 4 */
        /* 0x0008 */  ULONG Flags;  /* size: 4, align: 4 */
        /* 0x000C */  ULONG DebugFlags;  /* size: 4, align: 4 */
        /* 0x0010 */  HANDLE ConsoleHandle;  /* size: 8, align: 8 */
        /* 0x0018 */  ULONG ConsoleFlags;  /* size: 4, align: 4 */
        /* 0x0020 */  HANDLE StandardInput;  /* size: 8, align: 8 */
        /* 0x0028 */  HANDLE StandardOutput;  /* size: 8, align: 8 */
        /* 0x0030 */  HANDLE StandardError;  /* size: 8, align: 8 */
        /* 0x0038 */  MDK_CURDIR CurrentDirectory;  /* size: 24, align: 8 */
        /* 0x0050 */  UNICODE_STRING DllPath;  /* size: 16, align: 8 */
        /* 0x0060 */  UNICODE_STRING ImagePathName;  /* size: 16, align: 8 */
        /* 0x0070 */  UNICODE_STRING CommandLine;  /* size: 16, align: 8 */
        /* 0x0080 */  PVOID Environment;  /* size: 8, align: 8 */
        /* 0x0088 */  ULONG StartingX;  /* size: 4, align: 4 */
        /* 0x008C */  ULONG StartingY;  /* size: 4, align: 4 */
        /* 0x0090 */  ULONG CountX;  /* size: 4, align: 4 */
        /* 0x0094 */  ULONG CountY;  /* size: 4, align: 4 */
        /* 0x0098 */  ULONG CountCharsX;  /* size: 4, align: 4 */
        /* 0x009C */  ULONG CountCharsY;  /* size: 4, align: 4 */
        /* 0x00A0 */  ULONG FillAttribute;  /* size: 4, align: 4 */
        /* 0x00A4 */  ULONG WindowFlags;  /* size: 4, align: 4 */
        /* 0x00A8 */  ULONG ShowWindowFlags;  /* size: 4, align: 4 */
        /* 0x00B0 */  UNICODE_STRING WindowTitle;  /* size: 16, align: 8 */
        /* 0x00C0 */  UNICODE_STRING DesktopInfo;  /* size: 16, align: 8 */
        /* 0x00D0 */  UNICODE_STRING ShellInfo;  /* size: 16, align: 8 */
        /* 0x00E0 */  UNICODE_STRING RuntimeData;  /* size: 16, align: 8 */
        /* 0x00F0 */  MDK_RTL_DRIVE_LETTER_CURDIR CurrentDirectories[32];  /* size: 768, align: 8 */
        /* 0x03F0 */  ULONG_PTR EnvironmentSize;  /* size: 8, align: 8 */
        /* 0x03F8 */  ULONG_PTR EnvironmentVersion;  /* size: 8, align: 8 */
        /* 0x0400 */  PVOID PackageDependencyData;  /* size: 8, align: 8 */
        /* 0x0408 */  ULONG ProcessGroupId;  /* size: 4, align: 4 */
        /* 0x040C */  ULONG LoaderThreads;  /* size: 4, align: 4 */
        /* 0x0410 */  UNICODE_STRING RedirectionDllName;  /* size: 16, align: 8 */
        /* 0x0420 */  UNICODE_STRING HeapPartitionName;  /* size: 16, align: 8 */
        /* 0x0430 */  PULONGLONG DefaultThreadpoolCpuSetMasks;  /* size: 8, align: 8 */
        /* 0x0438 */  ULONG DefaultThreadpoolCpuSetMaskCount;  /* size: 4, align: 4 */
        /* 0x043C */  ULONG DefaultThreadpoolThreadMaximum;  /* size: 4, align: 4 */
        /* 0x0440 */  ULONG HeapMemoryTypeMask;  /* size: 4, align: 4 */
    } MDK_RTL_USER_PROCESS_PARAMETERS, *MDK_PRTL_USER_PROCESS_PARAMETERS;  /* total size: 0x448 (1096) */
    typedef _MDK_RTL_USER_PROCESS_PARAMETERS * MDK_PRTL_USER_PROCESS_PARAMETERS;

    // Size Validation
    static_assert(sizeof(MDK_CURDIR) == 0x18, "CURDIR Size Mismatch");
    static_assert(sizeof(MDK_RTL_DRIVE_LETTER_CURDIR) == 0x18, "RTL_DRIVE_LETTER_CURDIR Size Mismatch");
    static_assert(sizeof(MDK_RTL_USER_PROCESS_PARAMETERS) == 0x448, "RTL_USER_PROCESS_PARAMETERS Size Mismatch");
    
    // Alignment Validation
    static_assert(alignof(MDK_CURDIR) == 0x8, "CURDIR Alignment Mismatch");
    static_assert(alignof(MDK_RTL_DRIVE_LETTER_CURDIR) == 0x8, "RTL_DRIVE_LETTER_CURDIR Alignment Mismatch");
    static_assert(alignof(MDK_RTL_USER_PROCESS_PARAMETERS) == 0x8, "RTL_USER_PROCESS_PARAMETERS Alignment Mismatch");

}

#endif
// ===== END mdk/wintypes/process.hpp =====


namespace mdk::win32 {

    typedef struct _ACTIVATION_CONTEXT ACTIVATION_CONTEXT, *PACTIVATION_CONTEXT;
    typedef struct _LDR_DDAG_NODE LDR_DDAG_NODE, *PLDR_DDAG_NODE;
    typedef struct _LDRP_LOAD_CONTEXT LDRP_LOAD_CONTEXT, *PLDRP_LOAD_CONTEXT;

    typedef enum _MDK_LDR_HOT_PATCH_STATE {
        LdrHotPatchBaseImage = 0,
        LdrHotPatchNotApplied = 1,
        LdrHotPatchAppliedReverse = 2,
        LdrHotPatchAppliedForward = 3,
        LdrHotPatchFailedToPatch = 4,
        LdrHotPatchStateMax = 5
    } MDK_LDR_HOT_PATCH_STATE;
    typedef _MDK_LDR_HOT_PATCH_STATE * MDK_PLDR_HOT_PATCH_STATE;

    typedef enum _MDK_LDR_DLL_LOAD_REASON {
        LoadReasonUnknown = -1 /* -0x1 */,
        LoadReasonStaticDependency = 0,
        LoadReasonStaticForwarderDependency = 1,
        LoadReasonDynamicForwarderDependency = 2,
        LoadReasonDelayloadDependency = 3,
        LoadReasonDynamicLoad = 4,
        LoadReasonAsImageLoad = 5,
        LoadReasonAsDataLoad = 6,
        LoadReasonEnclavePrimary = 7,
        LoadReasonEnclaveDependency = 8,
        LoadReasonPatchImage = 9
    } MDK_LDR_DLL_LOAD_REASON;
    typedef _MDK_LDR_DLL_LOAD_REASON * MDK_PLDR_DLL_LOAD_REASON;

    typedef struct _MDK_LDR_DATA_TABLE_ENTRY {
        /* 0x0000 */  LIST_ENTRY InLoadOrderLinks;  /* size: 16, align: 8 */
        /* 0x0010 */  LIST_ENTRY InMemoryOrderLinks;  /* size: 16, align: 8 */
        /* 0x0020 */  LIST_ENTRY InInitializationOrderLinks;  /* size: 16, align: 8 */
        /* 0x0030 */  PVOID DllBase;  /* size: 8, align: 8 */
        /* 0x0038 */  PVOID EntryPoint;  /* size: 8, align: 8 */
        /* 0x0040 */  ULONG SizeOfImage;  /* size: 4, align: 4 */
        /* 0x0048 */  UNICODE_STRING FullDllName;  /* size: 16, align: 8 */
        /* 0x0058 */  UNICODE_STRING BaseDllName;  /* size: 16, align: 8 */
        union {
            /* 0x0068 | 0x0000 */  UCHAR FlagGroup[4];  /* size: 4, align: 1 */
            /* 0x0068 | 0x0000 */  ULONG Flags;  /* size: 4, align: 4 */
            
            // NtDoc: https://ntdoc.m417z.com/ldr_data_table_entry

            struct
            {
                ULONG PackagedBinary : 1;
                ULONG MarkedForRemoval : 1;
                ULONG ImageDll : 1;
                ULONG LoadNotificationsSent : 1;
                ULONG TelemetryEntryProcessed : 1;
                ULONG ProcessStaticImport : 1;
                ULONG InLegacyLists : 1;
                ULONG InIndexes : 1;
                ULONG ShimDll : 1;
                ULONG InExceptionTable : 1;
                ULONG VerifierProvider : 1; // 24H2
                ULONG ShimEngineCalloutSent : 1; // 24H2
                ULONG LoadInProgress : 1;
                ULONG LoadConfigProcessed : 1; // WIN10
                ULONG EntryProcessed : 1;
                ULONG ProtectDelayLoad : 1; // WINBLUE
                ULONG AuxIatCopyPrivate : 1; // 24H2
                ULONG ReservedFlags3 : 1;
                ULONG DontCallForThreads : 1;
                ULONG ProcessAttachCalled : 1;
                ULONG ProcessAttachFailed : 1;
                ULONG ScpInExceptionTable : 1; // CorDeferredValidate before 24H2
                ULONG CorImage : 1;
                ULONG DontRelocate : 1;
                ULONG CorILOnly : 1;
                ULONG ChpeImage : 1; // RS4
                ULONG ChpeEmulatorImage : 1; // WIN11
                ULONG ReservedFlags5 : 1;
                ULONG Redirected : 1;
                ULONG ReservedFlags6 : 2;
                ULONG CompatDatabaseProcessed : 1;
            };
            
        };  /* size: 4, align: 4 */
        /* 0x006C */  USHORT ObsoleteLoadCount;  /* size: 2, align: 2 */
        /* 0x006E */  USHORT TlsIndex;  /* size: 2, align: 2 */
        /* 0x0070 */  LIST_ENTRY HashLinks;  /* size: 16, align: 8 */
        /* 0x0080 */  ULONG TimeDateStamp;  /* size: 4, align: 4 */
        /* 0x0088 */  PACTIVATION_CONTEXT EntryPointActivationContext;  /* size: 8, align: 8 */
        /* 0x0090 */  PVOID Lock;  /* size: 8, align: 8 */
        /* 0x0098 */  PLDR_DDAG_NODE DdagNode;  /* size: 8, align: 8 */
        /* 0x00A0 */  LIST_ENTRY NodeModuleLink;  /* size: 16, align: 8 */
        /* 0x00B0 */  PLDRP_LOAD_CONTEXT LoadContext;  /* size: 8, align: 8 */
        /* 0x00B8 */  PVOID ParentDllBase;  /* size: 8, align: 8 */
        /* 0x00C0 */  PVOID SwitchBackContext;  /* size: 8, align: 8 */
        /* 0x00C8 */  MDK_RTL_BALANCED_NODE BaseAddressIndexNode;  /* size: 24, align: 8 */
        /* 0x00E0 */  MDK_RTL_BALANCED_NODE MappingInfoIndexNode;  /* size: 24, align: 8 */
        /* 0x00F8 */  PVOID OriginalBase;  /* size: 8, align: 8 */
        /* 0x0100 */  LARGE_INTEGER LoadTime;  /* size: 8, align: 8 */
        /* 0x0108 */  ULONG BaseNameHashValue;  /* size: 4, align: 4 */
        /* 0x010C */  MDK_LDR_DLL_LOAD_REASON LoadReason;  /* size: 4, align: 4 */
        /* 0x0110 */  ULONG ImplicitPathOptions;  /* size: 4, align: 4 */
        /* 0x0114 */  ULONG ReferenceCount;  /* size: 4, align: 4 */
        /* 0x0118 */  ULONG DependentLoadFlags;  /* size: 4, align: 4 */
        /* 0x011C */  UCHAR SigningLevel;  /* size: 1, align: 1 */
        /* 0x0120 */  ULONG CheckSum;  /* size: 4, align: 4 */
        /* 0x0128 */  PVOID ActivePatchImageBase;  /* size: 8, align: 8 */
        /* 0x0130 */  MDK_LDR_HOT_PATCH_STATE HotPatchState;  /* size: 4, align: 4 */
    } MDK_LDR_DATA_TABLE_ENTRY, *MDK_PLDR_DATA_TABLE_ENTRY;  /* total size: 0x138 (312) */
    typedef _MDK_LDR_DATA_TABLE_ENTRY * MDK_PLDR_DATA_TABLE_ENTRY;

    typedef struct _MDK_PEB_LDR_DATA {
        /* 0x0000 */  ULONG Length;  /* size: 4, align: 4 */
        /* 0x0004 */  BOOLEAN Initialized;  /* size: 1, align: 1 */
        /* 0x0008 */  HANDLE SsHandle;  /* size: 8, align: 8 */
        /* 0x0010 */  LIST_ENTRY InLoadOrderModuleList;  /* size: 16, align: 8 */
        /* 0x0020 */  LIST_ENTRY InMemoryOrderModuleList;  /* size: 16, align: 8 */
        /* 0x0030 */  LIST_ENTRY InInitializationOrderModuleList;  /* size: 16, align: 8 */
        /* 0x0040 */  PVOID EntryInProgress;  /* size: 8, align: 8 */
        /* 0x0048 */  BOOLEAN ShutdownInProgress;  /* size: 1, align: 1 */
        /* 0x0050 */  HANDLE ShutdownThreadId;  /* size: 8, align: 8 */
    } MDK_PEB_LDR_DATA, *MDK_PPEB_LDR_DATA;  /* total size: 0x58 (88) */
    typedef _MDK_PEB_LDR_DATA * MDK_PPEB_LDR_DATA;

}

#endif
// ===== END mdk/wintypes/ldr.hpp =====


/*
 * Undefined Windows Types:
 *  - PKERNEL_CALLBACK_TABLE
 *  - PAPI_SET_NAMESPACE
 *  - PRTL_BITMAP
 *  - PSILO_USER_SHARED_DATA
 *  - PCPTABLEINFO
 *  - PNLSTABLEINFO
 *  - PGDI_HANDLE_ENTRY
 *  - GDI_HANDLE_BUFFER
 *  - PAPPCOMPAT_EXE_DATA
 *  - PACTIVATION_CONTEXT_DATA
 *  - PASSEMBLY_STORAGE_MAP
 *  - PWER_PEB_HEADER_BLOCK
 *  - PTELEMETRY_COVERAGE_HEADER
 *  - PLEAP_SECOND_DATA
 */

/*
 * Replaced MDK Definitions:
 *  PPEB_LDR_DATA                   -> MDK_PPEB_LDR_DATA
 *  PRTL_USER_PROCESS_PARAMETERS    -> MDK_PRTL_USER_PROCESS_PARAMETERS
 */

namespace mdk::win32 {

    // Forward Declaration
    typedef struct _KERNEL_CALLBACK_TABLE KERNEL_CALLBACK_TABLE, *PKERNEL_CALLBACK_TABLE;
    typedef struct _API_SET_NAMESPACE API_SET_NAMESPACE, *PAPI_SET_NAMESPACE;
    typedef struct _RTL_BITMAP RTL_BITMAP, *PRTL_BITMAP;
    typedef struct _SILO_USER_SHARED_DATA SILO_USER_SHARED_DATA, *PSILO_USER_SHARED_DATA;
    typedef struct _CPTABLEINFO  CPTABLEINFO, *PCPTABLEINFO;
    typedef struct _NLSTABLEINFO NLSTABLEINFO, *PNLSTABLEINFO;
    typedef struct _GDI_HANDLE_ENTRY GDI_HANDLE_ENTRY, *PGDI_HANDLE_ENTRY;
    // typedef struct _GDI_HANDLE_BUFFE GDI_HANDLE_BUFFER, *PGDI_HANDLE_BUFFER;
    typedef struct _APPCOMPAT_EXE_DATA APPCOMPAT_EXE_DATA, *PAPPCOMPAT_EXE_DATA;
    typedef struct _ACTIVATION_CONTEXT_DATA  ACTIVATION_CONTEXT_DATA, *PACTIVATION_CONTEXT_DATA;
    typedef struct _ASSEMBLY_STORAGE_MAP ASSEMBLY_STORAGE_MAP, *PASSEMBLY_STORAGE_MAP;
    typedef struct _WER_PEB_HEADER_BLOCK WER_PEB_HEADER_BLOCK, *PWER_PEB_HEADER_BLOCK;
    typedef struct _TELEMETRY_COVERAGE_HEADER TELEMETRY_COVERAGE_HEADER, *PTELEMETRY_COVERAGE_HEADER;
    typedef struct _LEAP_SECOND_DATA LEAP_SECOND_DATA, *PLEAP_SECOND_DATA;

    // Declaration
    typedef ULONG GDI_HANDLE_BUFFER[60];

    // PEB
    typedef struct _MDK_PEB {
        /* 0x0000 */  BOOLEAN InheritedAddressSpace;  /* size: 1, align: 1 */
        /* 0x0001 */  BOOLEAN ReadImageFileExecOptions;  /* size: 1, align: 1 */
        /* 0x0002 */  BOOLEAN BeingDebugged;  /* size: 1, align: 1 */
        
        // NtDoc: https://ntdoc.m417z.com/peb
        union
        {
            BOOLEAN BitField;
            struct
            {
                BOOLEAN ImageUsesLargePages : 1;            // The process uses large image regions (4 MB).
                BOOLEAN IsProtectedProcess : 1;             // The process is a protected process.
                BOOLEAN IsImageDynamicallyRelocated : 1;    // The process image base address was relocated.
                BOOLEAN SkipPatchingUser32Forwarders : 1;   // The process skipped forwarders for User32.dll functions. 1 for 64-bit, 0 for 32-bit.
                BOOLEAN IsPackagedProcess : 1;              // The process is a packaged store process (APPX/MSIX).
                BOOLEAN IsAppContainerProcess : 1;          // The process has an AppContainer token.
                BOOLEAN IsProtectedProcessLight : 1;        // The process is a protected process (light).
                BOOLEAN IsLongPathAwareProcess : 1;         // The process is long path aware.
            };
        };

        /* 0x0008 */  HANDLE Mutant;  /* size: 8, align: 8 */
        /* 0x0010 */  PVOID ImageBaseAddress;  /* size: 8, align: 8 */
        /* 0x0018 */  MDK_PPEB_LDR_DATA Ldr;  /* size: 8, align: 8 */
        /* 0x0020 */  MDK_PRTL_USER_PROCESS_PARAMETERS ProcessParameters;  /* size: 8, align: 8 */
        /* 0x0028 */  PVOID SubSystemData;  /* size: 8, align: 8 */
        /* 0x0030 */  PVOID ProcessHeap;  /* size: 8, align: 8 */
        /* 0x0038 */  PRTL_CRITICAL_SECTION FastPebLock;  /* size: 8, align: 8 */
        /* 0x0040 */  PSLIST_HEADER AtlThunkSListPtr;  /* size: 8, align: 8 */
        /* 0x0048 */  HANDLE IFEOKey;  /* size: 8, align: 8 */
        
        // NtDoc: https://ntdoc.m417z.com/peb
        union
        {
            ULONG CrossProcessFlags;
            struct
            {
                ULONG ProcessInJob : 1;                 // The process is part of a job.
                ULONG ProcessInitializing : 1;          // The process is initializing.
                ULONG ProcessUsingVEH : 1;              // The process is using VEH.
                ULONG ProcessUsingVCH : 1;              // The process is using VCH.
                ULONG ProcessUsingFTH : 1;              // The process is using FTH.
                ULONG ProcessPreviouslyThrottled : 1;   // The process was previously throttled.
                ULONG ProcessCurrentlyThrottled : 1;    // The process is currently throttled.
                ULONG ProcessImagesHotPatched : 1;      // The process images are hot patched. // RS5
                ULONG ReservedBits0 : 24;
            };
        };

        union {
            /* 0x0058 | 0x0000 */  PKERNEL_CALLBACK_TABLE KernelCallbackTable;  /* size: 8, align: 8 */
            /* 0x0058 | 0x0000 */  PVOID UserSharedInfoPtr;  /* size: 8, align: 8 */
        };  /* size: 8, align: 8 */
        /* 0x0060 */  ULONG SystemReserved;  /* size: 4, align: 4 */
        /* 0x0064 */  ULONG AtlThunkSListPtr32;  /* size: 4, align: 4 */
        /* 0x0068 */  PAPI_SET_NAMESPACE ApiSetMap;  /* size: 8, align: 8 */
        /* 0x0070 */  ULONG TlsExpansionCounter;  /* size: 4, align: 4 */
        /* 0x0078 */  PRTL_BITMAP TlsBitmap;  /* size: 8, align: 8 */
        /* 0x0080 */  ULONG TlsBitmapBits[2];  /* size: 8, align: 4 */
        /* 0x0088 */  PVOID ReadOnlySharedMemoryBase;  /* size: 8, align: 8 */
        /* 0x0090 */  PSILO_USER_SHARED_DATA SharedData;  /* size: 8, align: 8 */
        /* 0x0098 */  PVOID * ReadOnlyStaticServerData;  /* size: 8, align: 8 */
        /* 0x00A0 */  PCPTABLEINFO AnsiCodePageData;  /* size: 8, align: 8 */
        /* 0x00A8 */  PCPTABLEINFO OemCodePageData;  /* size: 8, align: 8 */
        /* 0x00B0 */  PNLSTABLEINFO UnicodeCaseTableData;  /* size: 8, align: 8 */
        /* 0x00B8 */  ULONG NumberOfProcessors;  /* size: 4, align: 4 */

        // NtDoc: https://ntdoc.m417z.com/peb

        union
        {
            ULONG NtGlobalFlag;
            struct
            {
                ULONG StopOnException : 1;          // FLG_STOP_ON_EXCEPTION
                ULONG ShowLoaderSnaps : 1;          // FLG_SHOW_LDR_SNAPS
                ULONG DebugInitialCommand : 1;      // FLG_DEBUG_INITIAL_COMMAND
                ULONG StopOnHungGUI : 1;            // FLG_STOP_ON_HUNG_GUI
                ULONG HeapEnableTailCheck : 1;      // FLG_HEAP_ENABLE_TAIL_CHECK
                ULONG HeapEnableFreeCheck : 1;      // FLG_HEAP_ENABLE_FREE_CHECK
                ULONG HeapValidateParameters : 1;   // FLG_HEAP_VALIDATE_PARAMETERS
                ULONG HeapValidateAll : 1;          // FLG_HEAP_VALIDATE_ALL
                ULONG ApplicationVerifier : 1;      // FLG_APPLICATION_VERIFIER
                ULONG MonitorSilentProcessExit : 1; // FLG_MONITOR_SILENT_PROCESS_EXIT
                ULONG PoolEnableTagging : 1;        // FLG_POOL_ENABLE_TAGGING
                ULONG HeapEnableTagging : 1;        // FLG_HEAP_ENABLE_TAGGING
                ULONG UserStackTraceDb : 1;         // FLG_USER_STACK_TRACE_DB
                ULONG KernelStackTraceDb : 1;       // FLG_KERNEL_STACK_TRACE_DB
                ULONG MaintainObjectTypeList : 1;   // FLG_MAINTAIN_OBJECT_TYPELIST
                ULONG HeapEnableTagByDll : 1;       // FLG_HEAP_ENABLE_TAG_BY_DLL
                ULONG DisableStackExtension : 1;    // FLG_DISABLE_STACK_EXTENSION
                ULONG EnableCsrDebug : 1;           // FLG_ENABLE_CSRDEBUG
                ULONG EnableKDebugSymbolLoad : 1;   // FLG_ENABLE_KDEBUG_SYMBOL_LOAD
                ULONG DisablePageKernelStacks : 1;  // FLG_DISABLE_PAGE_KERNEL_STACKS
                ULONG EnableSystemCritBreaks : 1;   // FLG_ENABLE_SYSTEM_CRIT_BREAKS
                ULONG HeapDisableCoalescing : 1;    // FLG_HEAP_DISABLE_COALESCING
                ULONG EnableCloseExceptions : 1;    // FLG_ENABLE_CLOSE_EXCEPTIONS
                ULONG EnableExceptionLogging : 1;   // FLG_ENABLE_EXCEPTION_LOGGING
                ULONG EnableHandleTypeTagging : 1;  // FLG_ENABLE_HANDLE_TYPE_TAGGING
                ULONG HeapPageAllocs : 1;           // FLG_HEAP_PAGE_ALLOCS
                ULONG DebugInitialCommandEx : 1;    // FLG_DEBUG_INITIAL_COMMAND_EX
                ULONG DisableDbgPrint : 1;          // FLG_DISABLE_DBGPRINT
                ULONG CritSecEventCreation : 1;     // FLG_CRITSEC_EVENT_CREATION
                ULONG LdrTopDown : 1;               // FLG_LDR_TOP_DOWN
                ULONG EnableHandleExceptions : 1;   // FLG_ENABLE_HANDLE_EXCEPTIONS
                ULONG DisableProtDlls : 1;          // FLG_DISABLE_PROTDLLS
            } NtGlobalFlags;
        };


        /* 0x00C0 */  LARGE_INTEGER CriticalSectionTimeout;  /* size: 8, align: 8 */
        /* 0x00C8 */  SIZE_T HeapSegmentReserve;  /* size: 8, align: 8 */
        /* 0x00D0 */  SIZE_T HeapSegmentCommit;  /* size: 8, align: 8 */
        /* 0x00D8 */  SIZE_T HeapDeCommitTotalFreeThreshold;  /* size: 8, align: 8 */
        /* 0x00E0 */  SIZE_T HeapDeCommitFreeBlockThreshold;  /* size: 8, align: 8 */
        /* 0x00E8 */  ULONG NumberOfHeaps;  /* size: 4, align: 4 */
        /* 0x00EC */  ULONG MaximumNumberOfHeaps;  /* size: 4, align: 4 */
        /* 0x00F0 */  PVOID * ProcessHeaps;  /* size: 8, align: 8 */
        /* 0x00F8 */  PGDI_HANDLE_ENTRY GdiSharedHandleTable;  /* size: 8, align: 8 */
        /* 0x0100 */  PVOID ProcessStarterHelper;  /* size: 8, align: 8 */
        /* 0x0108 */  ULONG GdiDCAttributeList;  /* size: 4, align: 4 */
        /* 0x0110 */  PRTL_CRITICAL_SECTION LoaderLock;  /* size: 8, align: 8 */
        /* 0x0118 */  ULONG OSMajorVersion;  /* size: 4, align: 4 */
        /* 0x011C */  ULONG OSMinorVersion;  /* size: 4, align: 4 */
        /* 0x0120 */  USHORT OSBuildNumber;  /* size: 2, align: 2 */
        /* 0x0122 */  USHORT OSCSDVersion;  /* size: 2, align: 2 */
        /* 0x0124 */  ULONG OSPlatformId;  /* size: 4, align: 4 */
        /* 0x0128 */  ULONG ImageSubsystem;  /* size: 4, align: 4 */
        /* 0x012C */  ULONG ImageSubsystemMajorVersion;  /* size: 4, align: 4 */
        /* 0x0130 */  ULONG ImageSubsystemMinorVersion;  /* size: 4, align: 4 */
        /* 0x0138 */  KAFFINITY ActiveProcessAffinityMask;  /* size: 8, align: 8 */
        /* 0x0140 */  GDI_HANDLE_BUFFER GdiHandleBuffer;  /* size: 240, align: 4 */
        /* 0x0230 */  PPS_POST_PROCESS_INIT_ROUTINE PostProcessInitRoutine;  /* size: 8, align: 8 */
        /* 0x0238 */  PRTL_BITMAP TlsExpansionBitmap;  /* size: 8, align: 8 */
        /* 0x0240 */  ULONG TlsExpansionBitmapBits[32];  /* size: 128, align: 4 */
        /* 0x02C0 */  ULONG SessionId;  /* size: 4, align: 4 */
        /* 0x02C8 */  ULARGE_INTEGER AppCompatFlags;  /* size: 8, align: 8 */
        /* 0x02D0 */  ULARGE_INTEGER AppCompatFlagsUser;  /* size: 8, align: 8 */
        /* 0x02D8 */  PVOID pShimData;  /* size: 8, align: 8 */
        /* 0x02E0 */  PAPPCOMPAT_EXE_DATA AppCompatInfo;  /* size: 8, align: 8 */
        /* 0x02E8 */  UNICODE_STRING CSDVersion;  /* size: 16, align: 8 */
        /* 0x02F8 */  PACTIVATION_CONTEXT_DATA ActivationContextData;  /* size: 8, align: 8 */
        /* 0x0300 */  PASSEMBLY_STORAGE_MAP ProcessAssemblyStorageMap;  /* size: 8, align: 8 */
        /* 0x0308 */  PACTIVATION_CONTEXT_DATA SystemDefaultActivationContextData;  /* size: 8, align: 8 */
        /* 0x0310 */  PASSEMBLY_STORAGE_MAP SystemAssemblyStorageMap;  /* size: 8, align: 8 */
        /* 0x0318 */  SIZE_T MinimumStackCommit;  /* size: 8, align: 8 */
        /* 0x0320 */  PVOID SparePointers[2];  /* size: 16, align: 8 */
        /* 0x0330 */  PVOID PatchLoaderData;  /* size: 8, align: 8 */
        /* 0x0338 */  PVOID ChpeV2ProcessInfo;  /* size: 8, align: 8 */
        /* 0x0340 */  ULONG AppModelFeatureState;  /* size: 4, align: 4 */
        /* 0x0344 */  ULONG SpareUlongs[2];  /* size: 8, align: 4 */
        /* 0x034C */  USHORT ActiveCodePage;  /* size: 2, align: 2 */
        /* 0x034E */  USHORT OemCodePage;  /* size: 2, align: 2 */
        /* 0x0350 */  USHORT UseCaseMapping;  /* size: 2, align: 2 */
        /* 0x0352 */  USHORT UnusedNlsField;  /* size: 2, align: 2 */
        /* 0x0358 */  PWER_PEB_HEADER_BLOCK WerRegistrationData;  /* size: 8, align: 8 */
        /* 0x0360 */  PVOID WerShipAssertPtr;  /* size: 8, align: 8 */
        union {
            /* 0x0368 | 0x0000 */  PVOID pContextData;  /* size: 8, align: 8 */
            /* 0x0368 | 0x0000 */  PVOID EcCodeBitMap;  /* size: 8, align: 8 */
        };  /* size: 8, align: 8 */
        /* 0x0370 */  PVOID ImageHeaderHash;  /* size: 8, align: 8 */
        
        // NtDoc: https://ntdoc.m417z.com/peb

        union
        {
            ULONG TracingFlags;
            struct
            {
                ULONG HeapTracingEnabled : 1;       // ETW heap tracing enabled.
                ULONG CritSecTracingEnabled : 1;    // ETW lock tracing enabled.
                ULONG LibLoaderTracingEnabled : 1;  // ETW loader tracing enabled.
                ULONG SpareTracingBits : 29;
            };
        };

        /* 0x0380 */  ULONGLONG CsrServerReadOnlySharedMemoryBase;  /* size: 8, align: 8 */
        /* 0x0388 */  PRTL_CRITICAL_SECTION TppWorkerpListLock;  /* size: 8, align: 8 */
        /* 0x0390 */  LIST_ENTRY TppWorkerpList;  /* size: 16, align: 8 */
        /* 0x03A0 */  PVOID WaitOnAddressHashTable[128];  /* size: 1024, align: 8 */
        /* 0x07A0 */  PTELEMETRY_COVERAGE_HEADER TelemetryCoverageHeader;  /* size: 8, align: 8 */
        /* 0x07A8 */  ULONG CloudFileFlags;  /* size: 4, align: 4 */
        /* 0x07AC */  ULONG CloudFileDiagFlags;  /* size: 4, align: 4 */
        /* 0x07B0 */  CHAR PlaceholderCompatibilityMode;  /* size: 1, align: 1 */
        /* 0x07B1 */  CHAR PlaceholderCompatibilityModeReserved[7];  /* size: 7, align: 1 */
        /* 0x07B8 */  PLEAP_SECOND_DATA LeapSecondData;  /* size: 8, align: 8 */
        
        // NtDoc: https://ntdoc.m417z.com/peb

        union
        {
            ULONG LeapSecondFlags;
            struct
            {
                ULONG SixtySecondEnabled : 1; // Leap seconds enabled.
                ULONG Reserved : 31;
            } LeapSecondFlag;
        };

        /* 0x07C4 */  ULONG NtGlobalFlag2;  /* size: 4, align: 4 */
        /* 0x07C8 */  ULONGLONG ExtendedFeatureDisableMask;  /* size: 8, align: 8 */
    } MDK_PEB, *MDK_PPEB;  /* total size: 0x7D0 (2000) */

    // Size Validation
    static_assert(sizeof(MDK_PEB) == 0x7D0, "PEB Size Mismatch");

    // Alignment Validation
    static_assert(alignof(MDK_PEB) == 0x8, "PEB Alignment Mismatch");

}

#endif
// ===== END mdk/wintypes/peb.hpp =====


/*
 * KVM Test [December 6 2026]: win_GetModuleHandle.exe
 * ---------------------------------------------------------------
 * ntdll.dll Handle Found using MDK: 00007ffdda100000
 * ntdll.dll Handle Found using WinAPI: 00007ffdda100000
 * kernel32.dll Handle Found using MDK: 00007ffdd9730000
 * kernel32.dll Handle Found using WinAPI: 00007ffdd9730000
 * Self Handle Found using MDK: 00007ff69ede0000
 * Self Handle Found using WinAPI: 00007ff69ede0000
 * ntdll.dll Handle Found using MDK (A): 00007ffdda100000
 * ntdll.dll Handle Found using WinAPI (A): 00007ffdda100000
 * kernel32.dll Handle Found using MDK (A): 00007ffdd9730000
 * kernel32.dll Handle Found using WinAPI (A): 00007ffdd9730000
 * Self Handle Found using MDK (A): 00007ff69ede0000
 * Self Handle Found using WinAPI (A): 00007ff69ede0000
 * ---------------------------------------------------------------
 * API          MDK WINAPI          WINAPI                  CHAR && WCHAR
 * ntdll.dll    00007ffdda100000    00007ffdda100000        PASS
 * kernel32.dll 00007ffdd9730000    00007ffdd9730000        PASS
 * [self]       00007ff69ede0000    00007ff69ede0000        PASS
 * 
 * All Pass.
 */

namespace mdk::win32 {

    using mdk::win32::MDK_PPEB;
    using mdk::win32::MDK_PLDR_DATA_TABLE_ENTRY;

    [[nodiscard]]
    inline HMODULE GetModuleHandleW(const wchar_t* lpModuleName) {
        auto pPEB = reinterpret_cast<MDK_PPEB>(__readgsqword(0x60));
        auto pDTE = reinterpret_cast<MDK_PLDR_DATA_TABLE_ENTRY>(pPEB->Ldr->InMemoryOrderModuleList.Flink);
        auto pListHead = reinterpret_cast<PLIST_ENTRY>(&pPEB->Ldr->InMemoryOrderModuleList);
        auto pListNode = reinterpret_cast<PLIST_ENTRY>(pListHead->Flink);

        if (lpModuleName == nullptr) {
            return reinterpret_cast<HMODULE>(pPEB->ImageBaseAddress);
        }

        for (; pListNode != pListHead; pListNode = pListNode->Flink) {
            pDTE = CONTAINING_RECORD(pListNode, MDK_LDR_DATA_TABLE_ENTRY, InMemoryOrderLinks);

            if (pDTE->BaseDllName.Length == 0)          { continue; }
            if (pDTE->BaseDllName.Buffer == nullptr)    { continue; }

            auto name = reinterpret_cast<const wchar_t*>(pDTE->BaseDllName.Buffer);
            auto leng = (size_t)(pDTE->BaseDllName.Length);
            auto size = leng / sizeof(wchar_t);

            if (leng % sizeof(wchar_t) != 0)            { continue; }
            if (mdk::c_wcslen(lpModuleName) != size)      { continue; }

            if (mdk::c_wcsnicmp(lpModuleName, name, size) == 0) {
                return (HMODULE)(pDTE->DllBase);
            }
        }

        return nullptr;
    }

    [[nodiscard]]
    inline HMODULE GetModuleHandleA(const char* lpModuleName) {
        if (lpModuleName == nullptr) {
            auto pPEB = reinterpret_cast<MDK_PPEB>(__readgsqword(0x60));
            return reinterpret_cast<HMODULE>(pPEB->ImageBaseAddress);
        }
        wchar_t moduleNameW[MAX_PATH]{};
        const auto length = mdk::c_mbstowcs(moduleNameW, lpModuleName, MAX_PATH);
        if (length == mdk::conversion_error) { return nullptr; }
        if (length == 0) { return nullptr; }
        if (length == MAX_PATH) { return nullptr; }
        return mdk::win32::GetModuleHandleW(moduleNameW);
    }

}

#endif
// ===== END mdk/winapi/GetModuleHandle.hpp =====

// ===== BEGIN mdk/winapi/GetProcAddress.hpp =====
#ifdef _WIN32



/*
 * KVM Test [December 6 2026]: win_GetProcAddress.exe
 * ---------------------------------------------------------------
 * ntdll.dll Handle Found using MDK: 00007ffdda100000
 * ntdll.dll Handle Found using WinAPI: 00007ffdda100000
 * NtCreateFile NTAPI Found using MDK: 00007ffdda2627e0
 * NtCreateFile NTAPI Found using WinAPI: 00007ffdda2627e0
 * ---------------------------------------------------------------
 * NtCreateFile using MDK:      00007ffdda2627e0
 * NtCreateFile using WINAPI:   00007ffdda2627e0
 * 
 * All Pass.
 */

namespace mdk::win32 {

    [[nodiscard]]
    inline FARPROC GetProcAddress(HMODULE hModule, const char* lpProcName) {
        // IMAGE_DOS_HEADER -> IMAGE_DIRECTORY_ENTRY_EXPORT
        unsigned char* base = reinterpret_cast<unsigned char*>(hModule);
        IMAGE_DOS_HEADER* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
        
        if (dos->e_magic != IMAGE_DOS_SIGNATURE) { // Verify magic bytes: 0x5A4D (MZ).
            return nullptr; // The given data does not contain a valid DOS header.
        }

        IMAGE_NT_HEADERS64* nt = reinterpret_cast<IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
        IMAGE_DATA_DIRECTORY export_data_dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT];

        if (export_data_dir.VirtualAddress == 0)    { return nullptr; }
        if (export_data_dir.Size == 0)              { return nullptr; }

        IMAGE_EXPORT_DIRECTORY* export_dir = reinterpret_cast<IMAGE_EXPORT_DIRECTORY*>(base + export_data_dir.VirtualAddress);

        DWORD*  functions       = reinterpret_cast<DWORD*>(base + export_dir->AddressOfFunctions);
        DWORD*  names           = reinterpret_cast<DWORD*>(base + export_dir->AddressOfNames);
        WORD*   nameOrdinals    = reinterpret_cast<WORD*>(base + export_dir->AddressOfNameOrdinals);

        for (DWORD i = 0; i < export_dir->NumberOfNames; i++) {
            char* funcName = reinterpret_cast<char*>(base + names[i]);
            WORD ordinalIdx = nameOrdinals[i];
            DWORD funcRVA = functions[ordinalIdx];

            if (mdk::c_strncmp(lpProcName, funcName, mdk::c_strlen(funcName)) == 0) {
                return reinterpret_cast<FARPROC>(base + funcRVA);
            }
        }

        return nullptr;
    }

}

#endif
// ===== END mdk/winapi/GetProcAddress.hpp =====

// ===== BEGIN mdk/wintypes/teb.hpp =====
#ifdef _WIN32



/*
 * Undefined Windows Types:
 *  - ACTIVATION_CONTEXT_STACK
 *  - PACTIVATION_CONTEXT_STACK
 *  - GDI_TEB_BATCH
 *  - PSOleTlsData
 *  - PTEB_ACTIVE_FRAME
 *  - PLDR_RESLOADER_RET
 */

/*
 * PPEB -> MDK_PPEB
 */

namespace mdk::win32 {

    // Forward Declaration
    typedef struct _SOleTlsData SOleTlsData, *PSOleTlsData;
    typedef struct _TEB_ACTIVE_FRAME TEB_ACTIVE_FRAME, *PTEB_ACTIVE_FRAME;
    typedef struct _LDR_RESLOADER_RET LDR_RESLOADER_RET, *PLDR_RESLOADER_RET;
    typedef struct _RTL_ACTIVATION_CONTEXT_STACK_FRAME RTL_ACTIVATION_CONTEXT_STACK_FRAME, *PRTL_ACTIVATION_CONTEXT_STACK_FRAME;

    // Declaration
    typedef struct _ACTIVATION_CONTEXT_STACK {
        /* 0x0000 */  PRTL_ACTIVATION_CONTEXT_STACK_FRAME ActiveFrame;  /* size: 8, align: 8 */
        /* 0x0008 */  LIST_ENTRY FrameListCache;  /* size: 16, align: 8 */
        /* 0x0018 */  ULONG Flags;  /* size: 4, align: 4 */
        /* 0x001C */  ULONG NextCookieSequenceNumber;  /* size: 4, align: 4 */
        /* 0x0020 */  ULONG StackId;  /* size: 4, align: 4 */
    } ACTIVATION_CONTEXT_STACK, *PACTIVATION_CONTEXT_STACK;  /* total size: 0x28 (40) */

    typedef struct _GDI_TEB_BATCH {
        /* 0x0000 */  ULONG Offset;  /* size: 4, align: 4 */
        /* 0x0008 */  ULONG_PTR HDC;  /* size: 8, align: 8 */
        /* 0x0010 */  ULONG Buffer[310];  /* size: 1240, align: 4 */
    } GDI_TEB_BATCH, *PGDI_TEB_BATCH;  /* total size: 0x4E8 (1256) */

    // TEB
    typedef struct _MDK_TEB {
        /* 0x0000 */  NT_TIB NtTib;  /* size: 56, align: 8 */
        /* 0x0038 */  PVOID EnvironmentPointer;  /* size: 8, align: 8 */
        /* 0x0040 */  CLIENT_ID ClientId;  /* size: 16, align: 8 */
        /* 0x0050 */  PVOID ActiveRpcHandle;  /* size: 8, align: 8 */
        /* 0x0058 */  PVOID ThreadLocalStoragePointer;  /* size: 8, align: 8 */
        /* 0x0060 */  MDK_PPEB ProcessEnvironmentBlock;  /* size: 8, align: 8 */
        /* 0x0068 */  ULONG LastErrorValue;  /* size: 4, align: 4 */
        /* 0x006C */  ULONG CountOfOwnedCriticalSections;  /* size: 4, align: 4 */
        /* 0x0070 */  PVOID CsrClientThread;  /* size: 8, align: 8 */
        /* 0x0078 */  PVOID Win32ThreadInfo;  /* size: 8, align: 8 */
        /* 0x0080 */  ULONG User32Reserved[26];  /* size: 104, align: 4 */
        /* 0x00E8 */  ULONG UserReserved[5];  /* size: 20, align: 4 */
        /* 0x0100 */  PVOID WOW32Reserved;  /* size: 8, align: 8 */
        /* 0x0108 */  LCID CurrentLocale;  /* size: 4, align: 4 */
        /* 0x010C */  ULONG FpSoftwareStatusRegister;  /* size: 4, align: 4 */
        /* 0x0110 */  PVOID ReservedForDebuggerInstrumentation[16];  /* size: 128, align: 8 */
        /* 0x0190 */  PVOID SystemReserved1[25];  /* size: 200, align: 8 */
        /* 0x0258 */  PVOID HeapFlsData;  /* size: 8, align: 8 */
        /* 0x0260 */  ULONG_PTR RngState[4];  /* size: 32, align: 8 */
        /* 0x0280 */  CHAR PlaceholderCompatibilityMode;  /* size: 1, align: 1 */
        /* 0x0281 */  BOOLEAN PlaceholderHydrationAlwaysExplicit;  /* size: 1, align: 1 */
        /* 0x0282 */  CHAR PlaceholderReserved[10];  /* size: 10, align: 1 */
        /* 0x028C */  ULONG ProxiedProcessId;  /* size: 4, align: 4 */
        /* 0x0290 */  ACTIVATION_CONTEXT_STACK ActivationStack;  /* size: 40, align: 8 */
        /* 0x02B8 */  UCHAR WorkingOnBehalfTicket[8];  /* size: 8, align: 1 */
        /* 0x02C0 */  NTSTATUS ExceptionCode;  /* size: 4, align: 4 */
        /* 0x02C8 */  PACTIVATION_CONTEXT_STACK ActivationContextStackPointer;  /* size: 8, align: 8 */
        /* 0x02D0 */  ULONG_PTR InstrumentationCallbackSp;  /* size: 8, align: 8 */
        /* 0x02D8 */  ULONG_PTR InstrumentationCallbackPreviousPc;  /* size: 8, align: 8 */
        /* 0x02E0 */  ULONG_PTR InstrumentationCallbackPreviousSp;  /* size: 8, align: 8 */
        /* 0x02E8 */  ULONG TxFsContext;  /* size: 4, align: 4 */
        /* 0x02EC */  BOOLEAN InstrumentationCallbackDisabled;  /* size: 1, align: 1 */
        /* 0x02ED */  BOOLEAN UnalignedLoadStoreExceptions;  /* size: 1, align: 1 */
        /* 0x02F0 */  GDI_TEB_BATCH GdiTebBatch;  /* size: 1256, align: 8 */
        /* 0x07D8 */  CLIENT_ID RealClientId;  /* size: 16, align: 8 */
        /* 0x07E8 */  HANDLE GdiCachedProcessHandle;  /* size: 8, align: 8 */
        /* 0x07F0 */  ULONG GdiClientPID;  /* size: 4, align: 4 */
        /* 0x07F4 */  ULONG GdiClientTID;  /* size: 4, align: 4 */
        /* 0x07F8 */  PVOID GdiThreadLocalInfo;  /* size: 8, align: 8 */
        /* 0x0800 */  ULONG_PTR Win32ClientInfo[62];  /* size: 496, align: 8 */
        /* 0x09F0 */  PVOID glDispatchTable[233];  /* size: 1864, align: 8 */
        /* 0x1138 */  ULONG_PTR glReserved1[29];  /* size: 232, align: 8 */
        /* 0x1220 */  PVOID glReserved2;  /* size: 8, align: 8 */
        /* 0x1228 */  PVOID glSectionInfo;  /* size: 8, align: 8 */
        /* 0x1230 */  PVOID glSection;  /* size: 8, align: 8 */
        /* 0x1238 */  PVOID glTable;  /* size: 8, align: 8 */
        /* 0x1240 */  PVOID glCurrentRC;  /* size: 8, align: 8 */
        /* 0x1248 */  PVOID glContext;  /* size: 8, align: 8 */
        /* 0x1250 */  NTSTATUS LastStatusValue;  /* size: 4, align: 4 */
        /* 0x1258 */  UNICODE_STRING StaticUnicodeString;  /* size: 16, align: 8 */
        /* 0x1268 */  WCHAR StaticUnicodeBuffer[261];  /* size: 522, align: 2 */
        /* 0x1478 */  PVOID DeallocationStack;  /* size: 8, align: 8 */
        /* 0x1480 */  PVOID TlsSlots[64];  /* size: 512, align: 8 */
        /* 0x1680 */  LIST_ENTRY TlsLinks;  /* size: 16, align: 8 */
        /* 0x1690 */  PVOID Vdm;  /* size: 8, align: 8 */
        /* 0x1698 */  PVOID ReservedForNtRpc;  /* size: 8, align: 8 */
        /* 0x16A0 */  PVOID DbgSsReserved[2];  /* size: 16, align: 8 */
        /* 0x16B0 */  ULONG HardErrorMode;  /* size: 4, align: 4 */
        /* 0x16B8 */  PVOID Instrumentation[11];  /* size: 88, align: 8 */
        /* 0x1710 */  GUID ActivityId;  /* size: 16, align: 4 */
        /* 0x1720 */  PVOID SubProcessTag;  /* size: 8, align: 8 */
        /* 0x1728 */  PVOID PerflibData;  /* size: 8, align: 8 */
        /* 0x1730 */  PVOID EtwTraceData;  /* size: 8, align: 8 */
        /* 0x1738 */  HANDLE WinSockData;  /* size: 8, align: 8 */
        /* 0x1740 */  ULONG GdiBatchCount;  /* size: 4, align: 4 */
        union {
            /* 0x1744 | 0x0000 */  PROCESSOR_NUMBER CurrentIdealProcessor;  /* size: 4, align: 2 */
            /* 0x1744 | 0x0000 */  ULONG IdealProcessorValue;  /* size: 4, align: 4 */
            struct {
                /* 0x1744 | 0x0000 */  UCHAR ReservedPad0;  /* size: 1, align: 1 */
                /* 0x1745 | 0x0001 */  UCHAR ReservedPad1;  /* size: 1, align: 1 */
                /* 0x1746 | 0x0002 */  UCHAR ReservedPad2;  /* size: 1, align: 1 */
                /* 0x1747 | 0x0003 */  UCHAR IdealProcessor;  /* size: 1, align: 1 */
            };  /* size: 4, align: 1 */
        };  /* size: 4, align: 4 */
        /* 0x1748 */  ULONG GuaranteedStackBytes;  /* size: 4, align: 4 */
        /* 0x1750 */  PVOID ReservedForPerf;  /* size: 8, align: 8 */
        /* 0x1758 */  PSOleTlsData ReservedForOle;  /* size: 8, align: 8 */
        /* 0x1760 */  ULONG WaitingOnLoaderLock;  /* size: 4, align: 4 */
        /* 0x1768 */  PVOID SavedPriorityState;  /* size: 8, align: 8 */
        /* 0x1770 */  ULONG_PTR ReservedForCodeCoverage;  /* size: 8, align: 8 */
        /* 0x1778 */  PVOID ThreadPoolData;  /* size: 8, align: 8 */
        /* 0x1780 */  PVOID * TlsExpansionSlots;  /* size: 8, align: 8 */
        /* 0x1788 */  PVOID ChpeV2CpuAreaInfo;  /* size: 8, align: 8 */
        /* 0x1790 */  PVOID Unused;  /* size: 8, align: 8 */
        /* 0x1798 */  ULONG MuiGeneration;  /* size: 4, align: 4 */
        /* 0x179C */  ULONG IsImpersonating;  /* size: 4, align: 4 */
        /* 0x17A0 */  PVOID NlsCache;  /* size: 8, align: 8 */
        /* 0x17A8 */  PVOID pShimData;  /* size: 8, align: 8 */
        /* 0x17B0 */  ULONG HeapData;  /* size: 4, align: 4 */
        /* 0x17B8 */  HANDLE CurrentTransactionHandle;  /* size: 8, align: 8 */
        /* 0x17C0 */  PTEB_ACTIVE_FRAME ActiveFrame;  /* size: 8, align: 8 */
        /* 0x17C8 */  PVOID FlsData;  /* size: 8, align: 8 */
        /* 0x17D0 */  PVOID PreferredLanguages;  /* size: 8, align: 8 */
        /* 0x17D8 */  PVOID UserPrefLanguages;  /* size: 8, align: 8 */
        /* 0x17E0 */  PVOID MergedPrefLanguages;  /* size: 8, align: 8 */
        /* 0x17E8 */  ULONG MuiImpersonation;  /* size: 4, align: 4 */
        
        // NtDoc: https://ntdoc.m417z.com/teb

        union
        {
            USHORT CrossTebFlags;
            USHORT SpareCrossTebBits : 16;
        };

        // NtDoc: https://ntdoc.m417z.com/teb

        union
        {
            USHORT SameTebFlags;
            struct
            {
                USHORT SafeThunkCall : 1;
                USHORT InDebugPrint : 1;            // Indicates if the thread is currently in a debug print routine.
                USHORT HasFiberData : 1;            // Indicates if the thread has local fiber-local storage (FLS).
                USHORT SkipThreadAttach : 1;        // Indicates if the thread should suppress DLL_THREAD_ATTACH notifications.
                USHORT WerInShipAssertCode : 1;
                USHORT RanProcessInit : 1;          // Indicates if the thread has run process initialization code.
                USHORT ClonedThread : 1;            // Indicates if the thread is a clone of a different thread.
                USHORT SuppressDebugMsg : 1;        // Indicates if the thread should suppress LOAD_DLL_DEBUG_INFO notifications.
                USHORT DisableUserStackWalk : 1;
                USHORT RtlExceptionAttached : 1;
                USHORT InitialThread : 1;           // Indicates if the thread is the initial thread of the process.
                USHORT SessionAware : 1;
                USHORT LoadOwner : 1;               // Indicates if the thread is the owner of the process loader lock.
                USHORT LoaderWorker : 1;
                USHORT SkipLoaderInit : 1;
                USHORT SkipFileAPIBrokering : 1;
            };
        };

        /* 0x17F0 */  PVOID TxnScopeEnterCallback;  /* size: 8, align: 8 */
        /* 0x17F8 */  PVOID TxnScopeExitCallback;  /* size: 8, align: 8 */
        /* 0x1800 */  PVOID TxnScopeContext;  /* size: 8, align: 8 */
        /* 0x1808 */  ULONG LockCount;  /* size: 4, align: 4 */
        /* 0x180C */  LONG WowTebOffset;  /* size: 4, align: 4 */
        /* 0x1810 */  PLDR_RESLOADER_RET ResourceRetValue;  /* size: 8, align: 8 */
        /* 0x1818 */  PVOID ReservedForWdf;  /* size: 8, align: 8 */
        /* 0x1820 */  ULONGLONG ReservedForCrt;  /* size: 8, align: 8 */
        /* 0x1828 */  GUID EffectiveContainerId;  /* size: 16, align: 4 */
        /* 0x1838 */  ULONGLONG LastSleepCounter;  /* size: 8, align: 8 */
        /* 0x1840 */  ULONG SpinCallCount;  /* size: 4, align: 4 */
        /* 0x1848 */  ULONGLONG ExtendedFeatureDisableMask;  /* size: 8, align: 8 */
        /* 0x1850 */  PVOID SchedulerSharedDataSlot;  /* size: 8, align: 8 */
        /* 0x1858 */  PVOID HeapWalkContext;  /* size: 8, align: 8 */
        /* 0x1860 */  GROUP_AFFINITY PrimaryGroupAffinity;  /* size: 16, align: 8 */
        /* 0x1870 */  ULONG Rcu[2];  /* size: 8, align: 4 */
    } MDK_TEB, *MDK_PTEB;  /* total size: 0x1878 (6264) */

    // Size Validation
    static_assert(sizeof(ACTIVATION_CONTEXT_STACK) == 0x28, "ACTIVATION_CONTEXT_STACK Size Mismatch");
    static_assert(sizeof(GDI_TEB_BATCH) == 0x4E8, "GDI_TEB_BATCH Size Mismatch");
    static_assert(sizeof(MDK_TEB) == 0x1878, "TEB Size Mismatch");

    // Alignment Validation
    static_assert(alignof(ACTIVATION_CONTEXT_STACK) == 0x8, "ACTIVATION_CONTEXT_STACK Alignment Mismatch");
    static_assert(alignof(GDI_TEB_BATCH) == 0x8, "GDI_TEB_BATCH Alignment Mismatch");
    static_assert(alignof(MDK_TEB) == 0x8, "TEB Alignment Mismatch");

}

#endif
// ===== END mdk/wintypes/teb.hpp =====

// ===== BEGIN mdk/core/epilogue.hpp =====

// GCC Optimization Prevention End
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC pop_options
#endif

// Clang Optimization Prevention End
#if !defined(__GNUC__) && defined(__clang__)
#pragma clang optimize on
#endif
// ===== END mdk/core/epilogue.hpp =====
