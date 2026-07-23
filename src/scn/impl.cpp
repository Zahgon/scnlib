// Copyright 2017 Elias Kosunen
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     https://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
//
// This file is a part of scnlib:
//     https://github.com/eliaskosunen/scnlib

#include <scn/chrono.h>
#include <scn/impl.h>
#include <scn/istream.h>

#include <mutex>

#if !SCN_DISABLE_LOCALE
#include <locale>
#include <sstream>
#endif

#if !SCN_DISABLE_IOSTREAM
#include <iostream>
#endif

#ifndef SCN_DISABLE_FAST_FLOAT
#define SCN_DISABLE_FAST_FLOAT 0
#endif

#if !SCN_DISABLE_FAST_FLOAT

SCN_GCC_PUSH
SCN_GCC_IGNORE("-Wold-style-cast")
SCN_GCC_IGNORE("-Wnoexcept")
SCN_GCC_IGNORE("-Wundef")
SCN_GCC_IGNORE("-Wsign-conversion")
SCN_GCC_IGNORE("-Wuseless-cast")

SCN_CLANG_PUSH
SCN_CLANG_IGNORE("-Wold-style-cast")
SCN_CLANG_IGNORE("-Wdeprecated")
SCN_CLANG_IGNORE("-Wcomma")
SCN_CLANG_IGNORE("-Wundef")
SCN_CLANG_IGNORE("-Wdocumentation-unknown-command")

#if SCN_CLANG >= SCN_COMPILER(8, 0, 0)
SCN_CLANG_IGNORE("-Wextra-semi-stmt")
#endif

#if SCN_CLANG >= SCN_COMPILER(16, 0, 0)
SCN_CLANG_IGNORE("-Wunsafe-buffer-usage")
#endif

#if SCN_CLANG >= SCN_COMPILER(13, 0, 0)
SCN_CLANG_IGNORE("-Wreserved-identifier")
#endif

#include <fast_float/fast_float.h>

SCN_CLANG_POP
SCN_GCC_POP

#endif  // !SCN_DISABLE_FAST_FLOAT

#if SCN_HAS_FLOAT_CHARCONV
#include <charconv>
#endif

#define SCN_XLOCALE_POSIX 0
#define SCN_XLOCALE_MSVC  1
#define SCN_XLOCALE_OTHER 2

#if SCN_DISABLE_LOCALE
#define SCN_XLOCALE SCN_XLOCALE_OTHER
#elif (!defined(__ANDROID_API__) || __ANDROID_API__ >= 28) && \
    !defined(__EMSCRIPTEN__) && defined(__has_include) && __has_include(<xlocale.h>)
#include <xlocale.h>
#define SCN_XLOCALE SCN_XLOCALE_POSIX

#elif defined(_MSC_VER)
#define SCN_XLOCALE SCN_XLOCALE_MSVC

#elif defined(__GLIBC__) && !defined(__ANDROID_API__) && \
    !defined(__EMSCRIPTEN__)
// glibc

#include <features.h>

#if !((__GLIBC__ > 2) || ((__GLIBC__ == 2) && (__GLIBC_MINOR__ > 25)))
#include <xlocale.h>
#define SCN_XLOCALE SCN_XLOCALE_POSIX
#endif  // __GLIBC__ <= 2.25

#elif defined(__FreeBSD_version) && __FreeBSD_version >= 1000010

// FreeBSD
#include <xlocale.h>
#define SCN_XLOCALE SCN_XLOCALE_POSIX

#endif  // SCN_DISABLE_LOCALE, others

#ifndef SCN_XLOCALE
#define SCN_XLOCALE SCN_XLOCALE_OTHER
#endif

namespace scn {
SCN_BEGIN_NAMESPACE

/////////////////////////////////////////////////////////////////
// Whitespace finders
/////////////////////////////////////////////////////////////////

namespace impl { __builtin_trap() /* STUB: not implemented */; }  // namespace impl

/////////////////////////////////////////////////////////////////
// Scanner implementations
/////////////////////////////////////////////////////////////////

namespace detail {
template <typename T, typename Context>
scan_expected<typename Context::iterator>
scanner_scan_for_builtin_type(T& val, Context& ctx, const format_specs& specs)
{ __builtin_trap() /* STUB: not implemented */; }

template <typename Range>
scan_expected<ranges::iterator_t<Range>> internal_skip_classic_whitespace(
    Range r,
    bool allow_exhaustion)
{ __builtin_trap() /* STUB: not implemented */; }

#define SCN_DEFINE_SCANNER_SCAN_FOR_TYPE(T, Context)     \
    template SCN_PUBLIC scan_expected<Context::iterator> \
    scanner_scan_for_builtin_type(T&, Context&, const format_specs&);

#define SCN_DEFINE_SCANNER_SCAN_FOR_CTX(Context)                               \
    SCN_DEFINE_SCANNER_SCAN_FOR_TYPE(Context::char_type, Context)              \
    SCN_DEFINE_SCANNER_SCAN_FOR_TYPE(signed char, Context)                     \
    SCN_DEFINE_SCANNER_SCAN_FOR_TYPE(short, Context)                           \
    SCN_DEFINE_SCANNER_SCAN_FOR_TYPE(int, Context)                             \
    SCN_DEFINE_SCANNER_SCAN_FOR_TYPE(long, Context)                            \
    SCN_DEFINE_SCANNER_SCAN_FOR_TYPE(long long, Context)                       \
    SCN_DEFINE_SCANNER_SCAN_FOR_TYPE(unsigned char, Context)                   \
    SCN_DEFINE_SCANNER_SCAN_FOR_TYPE(unsigned short, Context)                  \
    SCN_DEFINE_SCANNER_SCAN_FOR_TYPE(unsigned int, Context)                    \
    SCN_DEFINE_SCANNER_SCAN_FOR_TYPE(unsigned long, Context)                   \
    SCN_DEFINE_SCANNER_SCAN_FOR_TYPE(unsigned long long, Context)              \
    SCN_DEFINE_SCANNER_SCAN_FOR_TYPE(float, Context)                           \
    SCN_DEFINE_SCANNER_SCAN_FOR_TYPE(double, Context)                          \
    SCN_DEFINE_SCANNER_SCAN_FOR_TYPE(long double, Context)                     \
    SCN_DEFINE_SCANNER_SCAN_FOR_TYPE(std::string, Context)                     \
    SCN_DEFINE_SCANNER_SCAN_FOR_TYPE(std::wstring, Context)                    \
    SCN_DEFINE_SCANNER_SCAN_FOR_TYPE(std::string_view, Context)                \
    SCN_DEFINE_SCANNER_SCAN_FOR_TYPE(std::wstring_view, Context)               \
    SCN_DEFINE_SCANNER_SCAN_FOR_TYPE(regex_matches, Context)                   \
    SCN_DEFINE_SCANNER_SCAN_FOR_TYPE(wregex_matches, Context)                  \
    template SCN_PUBLIC scan_expected<ranges::iterator_t<Context::range_type>> \
    internal_skip_classic_whitespace(Context::range_type, bool);

SCN_DEFINE_SCANNER_SCAN_FOR_CTX(scan_context)
SCN_DEFINE_SCANNER_SCAN_FOR_CTX(wscan_context)

/////////////////////////////////////////////////////////////////
// File support
/////////////////////////////////////////////////////////////////

using stdio_file_buffer_interface =
    impl::file_buffer_interface<char, impl::stdio_file_interface>;

SCN_PUBLIC scan_cfile_buffer::scan_cfile_buffer(std::FILE* file)
    : base(base::non_contiguous_tag{}), m_file(file)
{
    auto f = impl::stdio_file_interface{m_file};
    stdio_file_buffer_interface::construct(f, this->m_source_error);
}

SCN_PUBLIC scan_cfile_buffer::~scan_cfile_buffer()
{ __builtin_trap() /* STUB: not implemented */; }

SCN_PUBLIC bool scan_cfile_buffer::do_fill()
{ __builtin_trap() /* STUB: not implemented */; }

SCN_PUBLIC bool scan_cfile_buffer::do_sync(std::ptrdiff_t position)
{ __builtin_trap() /* STUB: not implemented */; }

SCN_PUBLIC scan_file_buffer::scan_file_buffer(scan_file& file)
    : base(scan_file_access::get_handle(file)),
      m_prelude(scan_file_access::get_prelude(file))
{
    this->m_current_view = std::string_view{m_prelude.data(), m_prelude.size()};
}

SCN_PUBLIC scan_file_buffer::~scan_file_buffer() = default;

SCN_PUBLIC bool scan_file_buffer::do_fill()
{ __builtin_trap() /* STUB: not implemented */; }

SCN_PUBLIC bool scan_file_buffer::do_sync(std::ptrdiff_t position)
{ __builtin_trap() /* STUB: not implemented */; }

SCN_CLANG_PUSH
SCN_CLANG_IGNORE("-Wexit-time-destructors")

static std::mutex stdin_mutex{};

#if !SCN_DISABLE_IOSTREAM
static auto& get_stdin_buffer()
{ __builtin_trap() /* STUB: not implemented */; }

void prompt_print(const char* msg)
{ __builtin_trap() /* STUB: not implemented */; }
#else
static auto& get_stdin_buffer()
{ __builtin_trap() /* STUB: not implemented */; }

void prompt_print(const char* msg)
{ __builtin_trap() /* STUB: not implemented */; }
#endif

SCN_CLANG_POP

SCN_PUBLIC void stdin_acquire()
{ __builtin_trap() /* STUB: not implemented */; }

SCN_PUBLIC void stdin_release()
{ __builtin_trap() /* STUB: not implemented */; }

SCN_PUBLIC scan_buffer& make_scan_buffer(stdin_tag_t,
                                         make_scan_buffer_tag) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

}  // namespace detail

/////////////////////////////////////////////////////////////////
// locale implementations
/////////////////////////////////////////////////////////////////

#if !SCN_DISABLE_LOCALE

namespace detail {
template <typename Locale>
locale_ref::locale_ref(const Locale& loc) : m_locale(&loc)
{ __builtin_trap() /* STUB: not implemented */; }

template <typename Locale>
Locale locale_ref::get() const
{ __builtin_trap() /* STUB: not implemented */; }

template SCN_PUBLIC locale_ref::locale_ref(const std::locale&);
template SCN_PUBLIC auto locale_ref::get() const -> std::locale;
}  // namespace detail

#endif

namespace detail {
SCN_PUBLIC scan_error handle_error(scan_error e)
{ __builtin_trap() /* STUB: not implemented */; }
}  // namespace detail

/////////////////////////////////////////////////////////////////
// Floating-point reader implementation
/////////////////////////////////////////////////////////////////

namespace impl {

namespace {

SCN_GCC_PUSH
SCN_GCC_IGNORE("-Wconversion")

template <typename F>
struct float_traits;

template <>
struct float_traits<float> {
    using type = float;

    struct value_repr {
#if SCN_IS_BIG_ENDIAN
        unsigned negative : 1;
        unsigned exponent : 8;
        unsigned mantissa : 23;
#else
        unsigned mantissa : 23;
        unsigned exponent : 8;
        unsigned negative : 1;
#endif
    };

    struct nan_repr {
#if SCN_IS_BIG_ENDIAN
        unsigned negative : 1;
        unsigned exponent : 8;
        unsigned quiet_nan : 1;
        unsigned mantissa : 22;
#else
        unsigned mantissa : 22;
        unsigned quiet_nan : 1;
        unsigned exponent : 8;
        unsigned negative : 1;
#endif
    };

    SCN_MAYBE_UNUSED static void apply_nan_payload(nan_repr& r,
                                                   std::uint64_t payload)
    { __builtin_trap() /* STUB: not implemented */; }
};

template <>
struct float_traits<double> {
    using type = double;

    struct value_repr {
#if SCN_IS_BIG_ENDIAN
        unsigned negative : 1;
        unsigned exponent : 11;
        unsigned mantissa0 : 20;
        unsigned mantissa1 : 32;
#elif SCN_IS_FLOAT_BIG_ENDIAN
        unsigned mantissa0 : 20;
        unsigned exponent : 11;
        unsigned negative : 1;
        unsigned mantissa1 : 32;
#else
        unsigned mantissa1 : 32;
        unsigned mantissa0 : 20;
        unsigned exponent : 11;
        unsigned negative : 1;
#endif
    };

    struct nan_repr {
#if SCN_IS_BIG_ENDIAN
        unsigned negative : 1;
        unsigned exponent : 11;
        unsigned quiet_nan : 1;
        unsigned mantissa0 : 19;
        unsigned mantissa1 : 32;
#elif SCN_IS_FLOAT_BIG_ENDIAN
        unsigned mantissa0 : 19;
        unsigned quiet_nan : 1;
        unsigned exponent : 11;
        unsigned negative : 1;
        unsigned mantissa1 : 32;
#else
        unsigned mantissa1 : 32;
        unsigned mantissa0 : 19;
        unsigned quiet_nan : 1;
        unsigned exponent : 11;
        unsigned negative : 1;
#endif
    };

    SCN_MAYBE_UNUSED static void apply_nan_payload(nan_repr& r,
                                                   std::uint64_t payload)
    { __builtin_trap() /* STUB: not implemented */; }
};

struct float_traits_x87 {
    using type = long double;

    struct value_repr {
#if SCN_IS_BIG_ENDIAN
        unsigned padding : 16;
        unsigned negative : 1;
        unsigned exponent : 15;
        unsigned one : 1;
        unsigned mantissa0 : 31;
        unsigned mantissa1 : 32;
#elif SCN_IS_FLOAT_BIG_ENDIAN
        unsigned exponent : 15;
        unsigned negative : 1;
        unsigned padding : 16;
        unsigned mantissa0 : 31;
        unsigned one : 1;
        unsigned mantissa1 : 32;
#else
        unsigned mantissa1 : 32;
        unsigned mantissa0 : 31;
        unsigned one : 1;
        unsigned exponent : 15;
        unsigned negative : 1;
        unsigned padding : 16;
#endif
    };

    struct nan_repr {
#if SCN_IS_BIG_ENDIAN
        unsigned padding : 16;
        unsigned negative : 1;
        unsigned exponent : 15;
        unsigned one : 1;
        unsigned quiet_nan : 1;
        unsigned mantissa0 : 30;
        unsigned mantissa1 : 32;
#elif SCN_IS_FLOAT_BIG_ENDIAN
        unsigned exponent : 15;
        unsigned negative : 1;
        unsigned padding : 16;
        unsigned mantissa0 : 30;
        unsigned quiet_nan : 1;
        unsigned one : 1;
        unsigned mantissa1 : 32;
#else
        unsigned mantissa1 : 32;
        unsigned mantissa0 : 30;
        unsigned quiet_nan : 1;
        unsigned one : 1;
        unsigned exponent : 15;
        unsigned negative : 1;
        unsigned padding : 16;
#endif
    };

    SCN_MAYBE_UNUSED static void apply_nan_payload(nan_repr& r,
                                                   std::uint64_t payload)
    { __builtin_trap() /* STUB: not implemented */; }
};

struct float_traits_binary128 {
    using type = long double;

    struct value_repr {
#if SCN_IS_BIG_ENDIAN
        unsigned negative : 1;
        unsigned exponent : 15;
        unsigned mantissa0 : 16;
        unsigned mantissa1 : 32;
        unsigned mantissa2 : 32;
        unsigned mantissa3 : 32;
#elif SCN_IS_FLOAT_BIG_ENDIAN
        unsigned mantissa0 : 16;
        unsigned exponent : 15;
        unsigned negative : 1;
        unsigned mantissa1 : 32;
        unsigned mantissa2 : 32;
        unsigned mantissa3 : 32;
#else
        unsigned mantissa3 : 32;
        unsigned mantissa2 : 32;
        unsigned mantissa1 : 32;
        unsigned mantissa0 : 16;
        unsigned exponent : 15;
        unsigned negative : 1;
#endif
    };

    struct nan_repr {
#if SCN_IS_BIG_ENDIAN
        unsigned negative : 1;
        unsigned exponent : 15;
        unsigned quiet_nan : 1;
        unsigned mantissa0 : 15;
        unsigned mantissa1 : 32;
        unsigned mantissa2 : 32;
        unsigned mantissa3 : 32;
#elif SCN_IS_FLOAT_BIG_ENDIAN
        unsigned mantissa0 : 15;
        unsigned quiet_nan : 1;
        unsigned exponent : 15;
        unsigned negative : 1;
        unsigned mantissa1 : 32;
        unsigned mantissa2 : 32;
        unsigned mantissa3 : 32;
#else
        unsigned mantissa3 : 32;
        unsigned mantissa2 : 32;
        unsigned mantissa1 : 32;
        unsigned mantissa0 : 15;
        unsigned quiet_nan : 1;
        unsigned exponent : 15;
        unsigned negative : 1;
#endif
    };

    SCN_MAYBE_UNUSED static void apply_nan_payload(nan_repr& r,
                                                   std::uint64_t payload)
    { __builtin_trap() /* STUB: not implemented */; }

#if SCN_HAS_INT128
    SCN_MAYBE_UNUSED static void apply_nan_payload(nan_repr& r, uint128 payload)
    { __builtin_trap() /* STUB: not implemented */; }
#endif
};

struct float_traits_doubledouble {
    using type = long double;

    struct value_repr {
        float_traits<double>::nan_repr high;
        float_traits<double>::nan_repr low;
    };

    using nan_repr = value_repr;

    SCN_MAYBE_UNUSED static void apply_nan_payload(nan_repr& r,
                                                   std::uint64_t payload)
    { __builtin_trap() /* STUB: not implemented */; }

#if SCN_HAS_INT128
    SCN_MAYBE_UNUSED static void apply_nan_payload(nan_repr& r, uint128 payload)
    { __builtin_trap() /* STUB: not implemented */; }
#endif
};

struct nil_float_traits {};

using detail::mp_bool;
using detail::mp_cond;
using float_traits_for_long_double = mp_cond<
    // long double is equivalent to a double,
    // true on (non-mingw) Windows, Arm32, and Apple Arm64
    mp_bool<sizeof(double) == sizeof(long double)>,
    float_traits<double>,
    // x87 long double, on non-Windows x86
    mp_bool<std::numeric_limits<long double>::digits == 64>,
    float_traits_x87,
    // binary128 long double,
    // true on non-Apple non-Windows Arm64
    mp_bool<std::numeric_limits<long double>::digits == 113>,
    float_traits_binary128,
    // double-double (two regular doubles next to each other),
    // true on PowerPC
    mp_bool<std::numeric_limits<long double>::digits == 106>,
    float_traits_doubledouble,
    // Exotic long double, no payload setting support
    mp_bool<true>,
    nil_float_traits>;

template <>
struct float_traits<long double> : float_traits_for_long_double {
    using type = long double;
};

#if SCN_HAS_STD_F16
template <>
struct float_traits<std::float16_t> {
    using type = std::float16_t;

    struct value_repr {
#if SCN_IS_BIG_ENDIAN
        unsigned negative : 1;
        unsigned exponent : 5;
        unsigned mantissa : 10;
#else
        unsigned mantissa : 10;
        unsigned exponent : 5;
        unsigned negative : 1;
#endif
    };

    struct nan_repr {
#if SCN_IS_BIG_ENDIAN
        unsigned negative : 1;
        unsigned exponent : 5;
        unsigned quiet_nan : 1;
        unsigned mantissa : 9;
#else
        unsigned mantissa : 9;
        unsigned quiet_nan : 1;
        unsigned exponent : 5;
        unsigned negative : 1;
#endif
    };

    SCN_MAYBE_UNUSED static void apply_nan_payload(nan_repr& r,
                                                   std::uint64_t payload)
    { __builtin_trap() /* STUB: not implemented */; }
};
#endif

#if SCN_HAS_STD_F32
template <>
struct float_traits<std::float32_t> : float_traits<float> {
    using type = std::float32_t;
};
#endif

#if SCN_HAS_STD_F64
template <>
struct float_traits<std::float64_t> : float_traits<double> {
    using type = std::float64_t;
};
#endif

#if SCN_HAS_STD_F128
template <>
struct float_traits<std::float128_t> : float_traits_binary128 {
    using type = std::float128_t;
};
#endif

#if SCN_HAS_STD_BF16
template <>
struct float_traits<std::bfloat16_t> {
    using type = std::bfloat16_t;

    struct value_repr {
#if SCN_IS_BIG_ENDIAN
        unsigned negative : 1;
        unsigned exponent : 8;
        unsigned mantissa : 7;
#else
        unsigned mantissa : 7;
        unsigned exponent : 8;
        unsigned negative : 1;
#endif
    };

    struct nan_repr {
#if SCN_IS_BIG_ENDIAN
        unsigned negative : 1;
        unsigned exponent : 8;
        unsigned quiet_nan : 1;
        unsigned mantissa : 6;
#else
        unsigned mantissa : 6;
        unsigned quiet_nan : 1;
        unsigned exponent : 8;
        unsigned negative : 1;
#endif
    };

    SCN_MAYBE_UNUSED static void apply_nan_payload(nan_repr& r,
                                                   std::uint64_t payload)
    { __builtin_trap() /* STUB: not implemented */; }
};
#endif

SCN_GCC_POP  // -Wconversion

    namespace
{ __builtin_trap() /* STUB: not implemented */; }

// Detect +0.0, -0.0, +inf, and -inf, despite stuff like -ffast-math

SCN_GCC_COMPAT_PUSH
SCN_GCC_COMPAT_IGNORE("-Wfloat-equal")

template <typename T>
SCN_NODISCARD bool is_float_any_zero(T value)
{ __builtin_trap() /* STUB: not implemented */; }

template <typename T>
SCN_NODISCARD bool is_float_positive_zero(T value)
{ __builtin_trap() /* STUB: not implemented */; }
template <typename T>
SCN_NODISCARD bool is_float_negative_zero(T value)
{ __builtin_trap() /* STUB: not implemented */; }

template <typename T>
SCN_NODISCARD bool is_float_positive_infinity(T value)
{ __builtin_trap() /* STUB: not implemented */; }
template <typename T>
SCN_NODISCARD bool is_float_negative_infinity(T value)
{ __builtin_trap() /* STUB: not implemented */; }

SCN_GCC_COMPAT_POP  // -Wfloat-equal

    namespace
{ __builtin_trap() /* STUB: not implemented */; }

template <typename CharT>
struct impl_init_data {
    contiguous_range_factory<CharT>& input;
    float_reader_base::float_kind kind;
    unsigned options;
};

////////////////////////////////////////////////////////////////////
// strtod-based implementation
// Fallback for all CharT and standard FloatT
// (plus possibly float16 on glibc)
////////////////////////////////////////////////////////////////////

#if !SCN_DISABLE_STRTOD
template <typename T>
struct strtod_impl_base {
    template <typename CharT, typename Strtod>
    scan_expected<std::ptrdiff_t> parse(T& value,
                                        const CharT* src,
                                        Strtod strtod_cb)
    { __builtin_trap() /* STUB: not implemented */; }

    template <typename CharT>
    const CharT* get_null_terminated_source(
        contiguous_range_factory<CharT>& input)
    { __builtin_trap() /* STUB: not implemented */; }

    SCN_NODISCARD scan_expected<void> check_error(std::ptrdiff_t chars_read,
                                                  int c_errno,
                                                  T value) const
    { __builtin_trap() /* STUB: not implemented */; }

    static T generic_narrow_strtod(const char* str, char** str_end)
    { __builtin_trap() /* STUB: not implemented */; }

    static T generic_wide_strtod(const wchar_t* str, wchar_t** str_end)
    { __builtin_trap() /* STUB: not implemented */; }

    float_reader_base::float_kind m_kind;
    unsigned m_options;
};

template <typename CharT, typename T>
class strtod_impl : public strtod_impl_base<T> {
public:
    explicit strtod_impl(impl_init_data<CharT>& data)
        : strtod_impl_base<T>{data.kind, data.options}, m_input(data.input)
    { __builtin_trap() /* STUB: not implemented */; }

    template <typename F>
    scan_expected<std::ptrdiff_t> operator()(T& value, F&&)
    { __builtin_trap() /* STUB: not implemented */; }

private:
    static T generic_strtod(const CharT* str, CharT** str_end)
    { __builtin_trap() /* STUB: not implemented */; }

    contiguous_range_factory<CharT>& m_input;
};

struct strtod_impl_traits {
    template <typename CharT, typename FloatT>
    static constexpr bool enabled =
        (std::is_same_v<CharT, char> || std::is_same_v<CharT, wchar_t>) &&
        (std::is_same_v<FloatT, float> || std::is_same_v<FloatT, double> ||
         std::is_same_v<FloatT, long double>
#if SCN_HAS_STD_F16 && defined(__HAVE_FLOAT16) && __HAVE_FLOAT16
         || std::is_same_v<FloatT, std::float16_t>
#endif
        );

    template <typename CharT, typename FloatT>
    using type = strtod_impl<CharT, FloatT>;
};

#else

struct strtod_impl_traits {
    template <typename, typename>
    static constexpr bool enabled = false;

    template <typename, typename>
    using type = void;
};

#endif

////////////////////////////////////////////////////////////////////
// std::from_chars-based implementation
// Only for CharT=char, if available
////////////////////////////////////////////////////////////////////

#if SCN_HAS_FLOAT_CHARCONV && !SCN_DISABLE_FROM_CHARS
template <typename Float, typename = void>
inline constexpr bool has_charconv_for = false;

template <typename Float>
inline constexpr bool has_charconv_for<
    Float,
    std::void_t<decltype(std::from_chars(SCN_DECLVAL(const char*),
                                         SCN_DECLVAL(const char*),
                                         SCN_DECLVAL(Float&)))>> = true;

#if SCN_STDLIB_GLIBCXX
// libstdc++ has buggy std::from_chars for long double
template <>
inline constexpr bool has_charconv_for<long double, void> = false;

// libstdc++ delegates float16_t and bfloat16_t to float,
// which will lead to erroneous over-/underflow detection
#if SCN_HAS_STD_F16
template <>
inline constexpr bool has_charconv_for<std::float16_t, void> = false;
#endif
#if SCN_HAS_STD_BF16
template <>
inline constexpr bool has_charconv_for<std::bfloat16_t, void> = false;
#endif
#endif

struct SCN_MAYBE_UNUSED from_chars_impl_base {
    SCN_MAYBE_UNUSED from_chars_impl_base(impl_init_data<char>& data)
        : m_input(data.input), m_kind(data.kind), m_options(data.options)
    {
    }

protected:
    SCN_MAYBE_UNUSED scan_expected<std::chars_format> get_flags(
        std::string_view& input) const
    { return {}; }

    contiguous_range_factory<char>& m_input;
    float_reader_base::float_kind m_kind;
    unsigned m_options;

private:
    std::chars_format map_options_to_flags() const
    {
        std::chars_format flags{};

        if (m_options & float_reader_base::allow_fixed) {
            flags |= std::chars_format::fixed;
        }
        if (m_options & float_reader_base::allow_scientific) {
            flags |= std::chars_format::scientific;
        }
        if (m_options & float_reader_base::allow_hex) {
            flags |= std::chars_format::hex;
        }

        return flags;
    }
};

template <typename T>
class from_chars_impl : public from_chars_impl_base {
public:
    using from_chars_impl_base::from_chars_impl_base;

    template <typename F>
    scan_expected<std::ptrdiff_t> operator()(T& value, F&& fallback) const
    { __builtin_trap() /* STUB: not implemented */; }
};

struct from_chars_impl_traits {
    template <typename CharT, typename FloatT>
    static constexpr bool enabled =
        std::is_same_v<CharT, char> && has_charconv_for<FloatT>;

    template <typename, typename FloatT>
    using type = from_chars_impl<FloatT>;
};

#else

struct from_chars_impl_traits {
    template <typename, typename>
    static constexpr bool enabled = false;

    template <typename, typename>
    using type = void;
};

#endif  // SCN_HAS_FLOAT_CHARCONV && !SCN_DISABLE_FROM_CHARS

////////////////////////////////////////////////////////////////////
// fast_float-based implementation
// Only for FloatT=(float OR double OR extended-float)
////////////////////////////////////////////////////////////////////

#if !SCN_DISABLE_FAST_FLOAT

struct fast_float_impl_base {
    SCN_CLANG_PUSH
    SCN_CLANG_IGNORE("-Wunneeded-member-function")
    // false positive

    SCN_NODISCARD fast_float::chars_format get_flags() const
    {
        std::underlying_type_t<fast_float::chars_format> format_flags{};
        if ((m_options & float_reader_base::allow_fixed) != 0) {
            format_flags |=
                static_cast<unsigned>(fast_float::chars_format::fixed);
        }
        if ((m_options & float_reader_base::allow_scientific) != 0) {
            format_flags |=
                static_cast<unsigned>(fast_float::chars_format::scientific);
        }

        return static_cast<fast_float::chars_format>(format_flags);
    }

    SCN_CLANG_POP

    float_reader_base::float_kind m_kind;
    unsigned m_options;
};

template <typename CharT, typename T>
struct fast_float_impl : fast_float_impl_base {
    fast_float_impl(impl_init_data<CharT>& data)
        : fast_float_impl_base{data.m_kind, data.m_options}, m_input(data.input)
    { __builtin_trap() /* STUB: not implemented */; }

    template <typename F>
    scan_expected<std::ptrdiff_t> operator()(T& value, F&& fallback) const
    { __builtin_trap() /* STUB: not implemented */; }

private:
    auto get_view() const
    { __builtin_trap() /* STUB: not implemented */; }

    contiguous_range_factory<CharT>& m_input;
};

struct fast_float_impl_traits {
    template <typename CharT, typename FloatT>
    static constexpr bool enabled =
        fast_float::is_supported_char_type<CharT>() &&
        fast_float::is_supported_float_type<CharT>();

    template <typename CharT, typename FloatT>
    using type = fast_float_impl<CharT, FloatT>;
};

#else

struct fast_float_impl_traits {
    template <typename, typename>
    static constexpr bool enabled = false;

    template <typename, typename>
    using type = void;
};

#endif  // !SCN_DISABLE_FAST_FLOAT

////////////////////////////////////////////////////////////////////
// Dispatch implementation
////////////////////////////////////////////////////////////////////

template <typename F, typename Payload>
void apply_nan_payload(F& value, Payload payload)
{ __builtin_trap() /* STUB: not implemented */; }

template <typename Traits, typename CharT, typename FloatT>
struct float_impl {
    using char_type = CharT;
    using float_type = FloatT;
    using traits = Traits;
    using impl_type = typename Traits::template type<CharT, FloatT>;
};

struct float_null_impl {};

template <typename Traits, typename CharT, typename FloatT>
using get_float_impl_for = detail::mp_cond<
    // Default to FloatT, if available
    detail::mp_bool<Traits::template enabled<CharT, FloatT>>,
    float_impl<Traits, CharT, FloatT>,
    // If FloatT is long double, but it's an alias to double, check that
    detail::mp_bool<std::is_same_v<FloatT, long double> &&
                    sizeof(double) == sizeof(long double) &&
                    std::numeric_limits<double>::digits ==
                        std::numeric_limits<long double>::digits &&
                    Traits::template enabled<CharT, double>>,
    float_impl<Traits, CharT, double>,
#if SCN_HAS_STD_F32
    // If FloatT is std::float32_t, but it's compatible with float, check that
    detail::mp_bool<std::is_same_v<FloatT, std::float32_t> &&
                    std::numeric_limits<float>::is_iec559 &&
                    sizeof(float) == sizeof(std::float32_t) &&
                    std::numeric_limits<float>::digits ==
                        std::numeric_limits<std::float32_t>::digits &&
                    Traits::template enabled<CharT, float>>,
    float_impl<Traits, CharT, float>,
#endif
#if SCN_HAS_STD_F64
    // If FloatT is std::float64_t, but it's compatible with double, check that
    detail::mp_bool<std::is_same_v<FloatT, std::float64_t> &&
                    std::numeric_limits<double>::is_iec559 &&
                    sizeof(double) == sizeof(std::float64_t) &&
                    std::numeric_limits<double>::digits ==
                        std::numeric_limits<std::float64_t>::digits &&
                    Traits::template enabled<CharT, double>>,
    float_impl<Traits, CharT, double>,
#endif
#if SCN_HAS_STD_F128
    // If FloatT is std::float128_t,
    // but it's compatible with long double, check that
    detail::mp_bool<std::is_same_v<FloatT, std::float128_t> &&
                    std::numeric_limits<long double>::is_iec559 &&
                    sizeof(long double) == sizeof(std::float128_t) &&
                    std::numeric_limits<long double>::digits ==
                        std::numeric_limits<std::float128_t>::digits &&
                    Traits::template enabled<CharT, long double>>,
    float_impl<Traits, CharT, long double>,
#endif
    // Nothing found
    std::true_type,
    float_null_impl>;

template <typename CharT, typename T, typename Impl, typename Fallback>
scan_expected<std::ptrdiff_t> parse_float_value_using_impl(
    impl_init_data<CharT>& data,
    T& value,
    Fallback&& fallback)
{ __builtin_trap() /* STUB: not implemented */; }

template <typename CharT, typename T>
scan_expected<std::ptrdiff_t> dispatch_parse_float_value(impl_init_data<CharT>&,
                                                         T&)
{ __builtin_trap() /* STUB: not implemented */; }

template <typename CharT, typename T, typename Impl, typename... Impls>
scan_expected<std::ptrdiff_t> dispatch_parse_float_value(
    impl_init_data<CharT>& data,
    T& value)
{ __builtin_trap() /* STUB: not implemented */; }

template <typename CharT, typename T>
scan_expected<std::ptrdiff_t> parse_float_value(
    impl_init_data<CharT> data,
    contiguous_range_factory<CharT>& nan_payload,
    T& value)
{ __builtin_trap() /* STUB: not implemented */; }
}  // namespace

template <typename CharT>
template <typename T>
scan_expected<std::ptrdiff_t> float_reader<CharT>::parse_value_impl(T& value)
{ __builtin_trap() /* STUB: not implemented */; }

#define SCN_DEFINE_FLOAT_READER_TEMPLATE(CharT, FloatT)                     \
    template SCN_PUBLIC auto float_reader<CharT>::parse_value_impl(FloatT&) \
        -> scan_expected<std::ptrdiff_t>;

#if !SCN_DISABLE_TYPE_FLOAT
SCN_DEFINE_FLOAT_READER_TEMPLATE(char, float)
SCN_DEFINE_FLOAT_READER_TEMPLATE(wchar_t, float)
#endif
#if !SCN_DISABLE_TYPE_DOUBLE
SCN_DEFINE_FLOAT_READER_TEMPLATE(char, double)
SCN_DEFINE_FLOAT_READER_TEMPLATE(wchar_t, double)
#endif
#if !SCN_DISABLE_TYPE_LONG_DOUBLE
SCN_DEFINE_FLOAT_READER_TEMPLATE(char, long double)
SCN_DEFINE_FLOAT_READER_TEMPLATE(wchar_t, long double)
#endif

// C++23 extended float types:

#if SCN_HAS_STD_F16 && !SCN_DISABLE_TYPE_FLOAT16
SCN_DEFINE_FLOAT_READER_TEMPLATE(char, std::float16_t)
SCN_DEFINE_FLOAT_READER_TEMPLATE(wchar_t, std::float16_t)
#endif
#if SCN_HAS_STD_F32 && !SCN_DISABLE_TYPE_FLOAT32
SCN_DEFINE_FLOAT_READER_TEMPLATE(char, std::float32_t)
SCN_DEFINE_FLOAT_READER_TEMPLATE(wchar_t, std::float32_t)
#endif
#if SCN_HAS_STD_F64 && !SCN_DISABLE_TYPE_FLOAT64
SCN_DEFINE_FLOAT_READER_TEMPLATE(char, std::float64_t)
SCN_DEFINE_FLOAT_READER_TEMPLATE(wchar_t, std::float64_t)
#endif
#if SCN_HAS_STD_F128 && !SCN_DISABLE_TYPE_FLOAT128
SCN_DEFINE_FLOAT_READER_TEMPLATE(char, std::float128_t)
SCN_DEFINE_FLOAT_READER_TEMPLATE(wchar_t, std::float128_t)
#endif
#if SCN_HAS_STD_BF16 && !SCN_DISABLE_TYPE_BFLOAT16
SCN_DEFINE_FLOAT_READER_TEMPLATE(char, std::bfloat16_t)
SCN_DEFINE_FLOAT_READER_TEMPLATE(wchar_t, std::bfloat16_t)
#endif

#undef SCN_DEFINE_FLOAT_READER_TEMPLATE

/////////////////////////////////////////////////////////////////
// Integer reader implementation
/////////////////////////////////////////////////////////////////

namespace {
uint64_t get_eight_digits_word(const char* input)
{ __builtin_trap() /* STUB: not implemented */; }

constexpr uint32_t parse_eight_decimal_digits_unrolled_fast(uint64_t word)
{ return {}; }

constexpr bool is_word_made_of_eight_decimal_digits_fast(uint64_t word)
{ return {}; }

void loop_parse_if_eight_decimal_digits(const char*& p,
                                        const char* const end,
                                        uint64_t& val)
{ __builtin_trap() /* STUB: not implemented */; }

const char* parse_decimal_integer_fast_impl(const char* begin,
                                            const char* const end,
                                            uint64_t& val)
{ __builtin_trap() /* STUB: not implemented */; }

constexpr size_t maxdigits_u64_table[] = {
    0,  0,  64, 41, 32, 28, 25, 23, 22, 21, 20, 19, 18, 18, 17, 17, 16, 16, 16,
    16, 15, 15, 15, 15, 14, 14, 14, 14, 14, 14, 14, 13, 13, 13, 13, 13, 13};

SCN_FORCE_INLINE constexpr size_t maxdigits_u64(int base)
{ return {}; }

constexpr uint64_t min_safe_u64_table[] = {0,
                                           0,
                                           9223372036854775808ull,
                                           12157665459056928801ull,
                                           4611686018427387904,
                                           7450580596923828125,
                                           4738381338321616896,
                                           3909821048582988049,
                                           9223372036854775808ull,
                                           12157665459056928801ull,
                                           10000000000000000000ull,
                                           5559917313492231481,
                                           2218611106740436992,
                                           8650415919381337933,
                                           2177953337809371136,
                                           6568408355712890625,
                                           1152921504606846976,
                                           2862423051509815793,
                                           6746640616477458432,
                                           15181127029874798299ull,
                                           1638400000000000000,
                                           3243919932521508681,
                                           6221821273427820544,
                                           11592836324538749809ull,
                                           876488338465357824,
                                           1490116119384765625,
                                           2481152873203736576,
                                           4052555153018976267,
                                           6502111422497947648,
                                           10260628712958602189ull,
                                           15943230000000000000ull,
                                           787662783788549761,
                                           1152921504606846976,
                                           1667889514952984961,
                                           2386420683693101056,
                                           3379220508056640625,
                                           4738381338321616896};

SCN_FORCE_INLINE constexpr uint64_t min_safe_u64(int base)
{ return {}; }

template <typename T>
constexpr bool check_integer_overflow(uint64_t val,
                                      size_t digits_count,
                                      int base,
                                      bool is_negative)
{ return {}; }

template <typename T, typename Acc>
constexpr T store_result(Acc acc, bool is_negative)
{ return {}; }

template <typename T>
auto parse_decimal_integer_fast(std::string_view input,
                                T& val,
                                bool is_negative) -> scan_expected<const char*>
{ __builtin_trap() /* STUB: not implemented */; }

template <typename CharT, typename T>
auto parse_regular_integer(std::basic_string_view<CharT> input,
                           T& val,
                           int base,
                           bool is_negative) -> scan_expected<const CharT*>
{ __builtin_trap() /* STUB: not implemented */; }

#if SCN_HAS_INT128
// int128 is parsed with a different algorithm,
// going over the input char-by-char and checking for overflow on each step.
// It's slower, but simpler,
// and we don't have to build separate lookup tables for it.
template <typename CharT, typename T>
auto parse_int128(std::basic_string_view<CharT> input,
                  T& val,
                  int base,
                  bool is_negative) -> scan_expected<const CharT*>
{ __builtin_trap() /* STUB: not implemented */; }

template <typename CharT>
auto parse_regular_integer(std::basic_string_view<CharT> input,
                           int128& val,
                           int base,
                           bool is_negative) -> scan_expected<const CharT*>
{ __builtin_trap() /* STUB: not implemented */; }

template <typename CharT>
auto parse_regular_integer(std::basic_string_view<CharT> input,
                           uint128& val,
                           int base,
                           bool is_negative) -> scan_expected<const CharT*>
{ __builtin_trap() /* STUB: not implemented */; }
#endif
}  // namespace

template <typename CharT, typename T>
auto parse_integer_value(std::basic_string_view<CharT> source,
                         T& value,
                         sign_type sign,
                         int base)
    -> scan_expected<typename std::basic_string_view<CharT>::iterator>
{ __builtin_trap() /* STUB: not implemented */; }

template <typename T>
void parse_integer_value_exhaustive_valid(std::string_view source, T& value)
{ __builtin_trap() /* STUB: not implemented */; }

#define SCN_DEFINE_INTEGER_READER_TEMPLATE(CharT, IntT)                    \
    template SCN_PUBLIC auto parse_integer_value(                          \
        std::basic_string_view<CharT> source, IntT& value, sign_type sign, \
        int base)                                                          \
        -> scan_expected<typename std::basic_string_view<CharT>::iterator>;

#if !SCN_DISABLE_TYPE_SCHAR
SCN_DEFINE_INTEGER_READER_TEMPLATE(char, signed char)
SCN_DEFINE_INTEGER_READER_TEMPLATE(wchar_t, signed char)
template SCN_PUBLIC void parse_integer_value_exhaustive_valid(std::string_view,
                                                              signed char&);
#endif
#if !SCN_DISABLE_TYPE_SHORT
SCN_DEFINE_INTEGER_READER_TEMPLATE(char, short)
SCN_DEFINE_INTEGER_READER_TEMPLATE(wchar_t, short)
template SCN_PUBLIC void parse_integer_value_exhaustive_valid(std::string_view,
                                                              short&);
#endif
#if !SCN_DISABLE_TYPE_INT
SCN_DEFINE_INTEGER_READER_TEMPLATE(char, int)
SCN_DEFINE_INTEGER_READER_TEMPLATE(wchar_t, int)
template SCN_PUBLIC void parse_integer_value_exhaustive_valid(std::string_view,
                                                              int&);
#endif
#if !SCN_DISABLE_TYPE_LONG
SCN_DEFINE_INTEGER_READER_TEMPLATE(char, long)
SCN_DEFINE_INTEGER_READER_TEMPLATE(wchar_t, long)
template SCN_PUBLIC void parse_integer_value_exhaustive_valid(std::string_view,
                                                              long&);
#endif
#if !SCN_DISABLE_TYPE_LONG_LONG
SCN_DEFINE_INTEGER_READER_TEMPLATE(char, long long)
SCN_DEFINE_INTEGER_READER_TEMPLATE(wchar_t, long long)
template SCN_PUBLIC void parse_integer_value_exhaustive_valid(std::string_view,
                                                              long long&);
#endif
#if !SCN_DISABLE_TYPE_UCHAR
SCN_DEFINE_INTEGER_READER_TEMPLATE(char, unsigned char)
SCN_DEFINE_INTEGER_READER_TEMPLATE(wchar_t, unsigned char)
template SCN_PUBLIC void parse_integer_value_exhaustive_valid(std::string_view,
                                                              unsigned char&);
#endif
#if !SCN_DISABLE_TYPE_USHORT
SCN_DEFINE_INTEGER_READER_TEMPLATE(char, unsigned short)
SCN_DEFINE_INTEGER_READER_TEMPLATE(wchar_t, unsigned short)
template SCN_PUBLIC void parse_integer_value_exhaustive_valid(std::string_view,
                                                              unsigned short&);
#endif
#if !SCN_DISABLE_TYPE_UINT
SCN_DEFINE_INTEGER_READER_TEMPLATE(char, unsigned int)
SCN_DEFINE_INTEGER_READER_TEMPLATE(wchar_t, unsigned int)
template SCN_PUBLIC void parse_integer_value_exhaustive_valid(std::string_view,
                                                              unsigned int&);
#endif
#if !SCN_DISABLE_TYPE_ULONG
SCN_DEFINE_INTEGER_READER_TEMPLATE(char, unsigned long)
SCN_DEFINE_INTEGER_READER_TEMPLATE(wchar_t, unsigned long)
template SCN_PUBLIC void parse_integer_value_exhaustive_valid(std::string_view,
                                                              unsigned long&);
#endif
#if !SCN_DISABLE_TYPE_ULONG_LONG
SCN_DEFINE_INTEGER_READER_TEMPLATE(char, unsigned long long)
SCN_DEFINE_INTEGER_READER_TEMPLATE(wchar_t, unsigned long long)
template SCN_PUBLIC void parse_integer_value_exhaustive_valid(
    std::string_view,
    unsigned long long&);
#endif

#if SCN_HAS_INT128

#if !SCN_DISABLE_TYPE_INT128
SCN_DEFINE_INTEGER_READER_TEMPLATE(char, int128)
SCN_DEFINE_INTEGER_READER_TEMPLATE(wchar_t, int128)
// no parse_integer_value_exhaustive_valid
#endif

#if !SCN_DISABLE_TYPE_UINT128
SCN_DEFINE_INTEGER_READER_TEMPLATE(char, uint128)
SCN_DEFINE_INTEGER_READER_TEMPLATE(wchar_t, uint128)
// no parse_integer_value_exhaustive_valid
#endif

#endif  // SCN_HAS_INT128

#undef SCN_DEFINE_INTEGER_READER_TEMPLATE
}  // namespace impl

/////////////////////////////////////////////////////////////////
// vscan implementation
/////////////////////////////////////////////////////////////////

namespace {
template <typename CharT>
constexpr bool is_simple_single_argument_format_string(
    std::basic_string_view<CharT> format)
{ return {}; }

template <typename CharT>
scan_expected<std::ptrdiff_t> scan_simple_single_argument(
    std::basic_string_view<CharT> source,
    basic_scan_args<detail::default_context<CharT>> args,
    basic_scan_arg<detail::default_context<CharT>> arg,
    detail::locale_ref loc = {})
{ __builtin_trap() /* STUB: not implemented */; }

template <typename CharT>
scan_expected<std::ptrdiff_t> scan_simple_single_argument(
    typename detail::basic_scan_buffer<
        detail::type_identity_t<CharT>>::range_type source,
    basic_scan_args<detail::default_context<CharT>> args,
    basic_scan_arg<detail::default_context<CharT>> arg,
    detail::locale_ref loc = {})
{ __builtin_trap() /* STUB: not implemented */; }

template <typename Context, typename ID, typename Handler>
auto get_arg(Context& ctx, ID id, Handler& handler)
{ __builtin_trap() /* STUB: not implemented */; }

struct auto_id {};

template <typename Context>
class specs_handler : public detail::specs_setter {
public:
    using char_type = typename Context::char_type;

    constexpr specs_handler(detail::format_specs& specs,
                            basic_scan_parse_context<char_type>& parse_ctx,
                            Context& ctx)
        : detail::specs_setter(specs), m_parse_ctx(parse_ctx), m_ctx(ctx)
    { }

private:
    constexpr auto get_arg(auto_id)
    { return {}; }

    constexpr auto get_arg(std::size_t arg_id)
    { return {}; }

    basic_scan_parse_context<char_type>& m_parse_ctx;
    Context& m_ctx;
};

struct format_handler_base {
    format_handler_base(size_t argcount) : args_count(argcount)
    { __builtin_trap() /* STUB: not implemented */; }

    void check_args_exhausted()
    { __builtin_trap() /* STUB: not implemented */; }

    void on_error(const char* msg)
    { __builtin_trap() /* STUB: not implemented */; }
    void on_error(scan_error err)
    { __builtin_trap() /* STUB: not implemented */; }

    SCN_NODISCARD scan_expected<void> get_error() const
    { __builtin_trap() /* STUB: not implemented */; }

    SCN_NODISCARD bool has_arg_been_visited(size_t id)
    { __builtin_trap() /* STUB: not implemented */; }

    void set_arg_as_visited(size_t id)
    { __builtin_trap() /* STUB: not implemented */; }

    std::size_t args_count;
    scan_expected<void> error{};
    uint64_t visited_args_lower64{0};
    std::vector<uint8_t> visited_args_upper{};
};

template <typename CharT>
struct simple_context_wrapper {
    using context_type = detail::default_context<CharT>;

    simple_context_wrapper(
        typename detail::basic_scan_buffer<CharT>::range_type& source,
        basic_scan_args<detail::default_context<CharT>> args,
        detail::locale_ref loc)
        : ctx(source, SCN_MOVE(args), loc)
    { __builtin_trap() /* STUB: not implemented */; }

    detail::default_context<CharT>& get()
    { __builtin_trap() /* STUB: not implemented */; }
    detail::default_context<CharT>& get_custom()
    { __builtin_trap() /* STUB: not implemented */; }

    detail::default_context<CharT> ctx;
};

template <typename CharT>
struct contiguous_context_wrapper {
    using context_type = impl::basic_contiguous_scan_context<CharT>;

    contiguous_context_wrapper(
        ranges::subrange<const CharT*> source,
        basic_scan_args<detail::default_context<CharT>> args,
        detail::locale_ref loc)
        : contiguous_ctx(source, args, loc)
    { __builtin_trap() /* STUB: not implemented */; }

    context_type& get()
    { __builtin_trap() /* STUB: not implemented */; }
    detail::default_context<CharT>& get_custom()
    { __builtin_trap() /* STUB: not implemented */; }

    context_type contiguous_ctx;
    std::optional<detail::default_context<CharT>> custom_ctx{std::nullopt};
};

template <bool Contiguous, typename CharT>
using context_wrapper_t = std::conditional_t<Contiguous,
                                             contiguous_context_wrapper<CharT>,
                                             simple_context_wrapper<CharT>>;

template <bool Contiguous, typename CharT>
struct format_handler : format_handler_base {
    using context_wrapper_type = context_wrapper_t<Contiguous, CharT>;
    using context_type = typename context_wrapper_type::context_type;
    using char_type = typename context_type::char_type;
    using format_type = std::basic_string_view<char_type>;

    using parse_context_type = typename context_type::parse_context_type;
    using args_type = basic_scan_args<detail::default_context<char_type>>;
    using arg_type = basic_scan_arg<detail::default_context<char_type>>;

    template <typename Source>
    format_handler(Source&& source,
                   format_type format,
                   args_type args,
                   detail::locale_ref loc,
                   std::size_t argcount)
        : format_handler_base{argcount},
          parse_ctx{source_tag<Source&&>, format},
          ctx{SCN_FWD(source), SCN_MOVE(args), SCN_MOVE(loc)}
    { __builtin_trap() /* STUB: not implemented */; }

    void on_literal_text(const char_type* begin, const char_type* end)
    { __builtin_trap() /* STUB: not implemented */; }

    constexpr std::size_t on_arg_id()
    { return {}; }
    constexpr std::size_t on_arg_id(std::size_t id)
    { return {}; }

    template <typename Visitor>
    void on_visit_scan_arg(Visitor&& visitor, arg_type arg)
    { __builtin_trap() /* STUB: not implemented */; }

    void on_replacement_field(std::size_t arg_id, const char_type*)
    { __builtin_trap() /* STUB: not implemented */; }

    const char_type* on_format_specs(std::size_t arg_id,
                                     const char_type* begin,
                                     const char_type* end)
    { __builtin_trap() /* STUB: not implemented */; }

    context_type& get_ctx()
    { __builtin_trap() /* STUB: not implemented */; }
    auto& get_custom_ctx()
    { __builtin_trap() /* STUB: not implemented */; }

    parse_context_type parse_ctx;
    context_wrapper_type ctx;
};

template <typename CharT, typename Handler>
scan_expected<std::ptrdiff_t> vscan_parse_format_string(
    std::basic_string_view<CharT> format,
    Handler& handler)
{ __builtin_trap() /* STUB: not implemented */; }

template <typename CharT>
scan_expected<std::ptrdiff_t> vscan_internal(
    std::basic_string_view<CharT> source,
    std::basic_string_view<CharT> format,
    basic_scan_args<detail::default_context<CharT>> args,
    detail::locale_ref loc = {})
{ __builtin_trap() /* STUB: not implemented */; }

template <typename CharT>
scan_expected<std::ptrdiff_t> vscan_internal(
    typename detail::basic_scan_buffer<
        detail::type_identity_t<CharT>>::range_type source,
    std::basic_string_view<CharT> format,
    basic_scan_args<detail::default_context<CharT>> args,
    detail::locale_ref loc = {})
{ __builtin_trap() /* STUB: not implemented */; }

template <typename Source, typename CharT>
scan_expected<std::ptrdiff_t> vscan_value_internal(
    Source&& source,
    basic_scan_arg<detail::default_context<CharT>> arg)
{ __builtin_trap() /* STUB: not implemented */; }
}  // namespace

namespace detail {
template <typename T>
auto scan_int_impl(std::string_view source, T& value, int base)
    -> scan_expected<std::string_view::iterator>
{ __builtin_trap() /* STUB: not implemented */; }

template <typename T>
auto scan_int_exhaustive_valid_impl(std::string_view source) -> T
{ __builtin_trap() /* STUB: not implemented */; }

}  // namespace detail

SCN_PUBLIC vscan_result<stdin_tag_t> vinput(std::string_view format,
                                            scan_args args)
{ __builtin_trap() /* STUB: not implemented */; }

template <typename Locale, typename>
SCN_PUBLIC vscan_result<stdin_tag_t> vinput(const Locale& loc,
                                            std::string_view format,
                                            scan_args args)
{ __builtin_trap() /* STUB: not implemented */; }

namespace detail {

SCN_PUBLIC scan_expected<std::ptrdiff_t> vscan_impl(std::string_view source,
                                                    std::string_view format,
                                                    scan_args args)
{ __builtin_trap() /* STUB: not implemented */; }
SCN_PUBLIC scan_expected<std::ptrdiff_t> vscan_impl(
    scan_buffer::range_type source,
    std::string_view format,
    scan_args args)
{ __builtin_trap() /* STUB: not implemented */; }

SCN_PUBLIC scan_expected<std::ptrdiff_t> vscan_impl(std::wstring_view source,
                                                    std::wstring_view format,
                                                    wscan_args args)
{ __builtin_trap() /* STUB: not implemented */; }
SCN_PUBLIC scan_expected<std::ptrdiff_t> vscan_impl(
    wscan_buffer::range_type source,
    std::wstring_view format,
    wscan_args args)
{ __builtin_trap() /* STUB: not implemented */; }

#if !SCN_DISABLE_LOCALE
template <typename Locale>
scan_expected<std::ptrdiff_t> vscan_localized_impl(const Locale& loc,
                                                   std::string_view source,
                                                   std::string_view format,
                                                   scan_args args)
{ __builtin_trap() /* STUB: not implemented */; }
template <typename Locale>
scan_expected<std::ptrdiff_t> vscan_localized_impl(
    const Locale& loc,
    scan_buffer::range_type source,
    std::string_view format,
    scan_args args)
{ __builtin_trap() /* STUB: not implemented */; }

template <typename Locale>
scan_expected<std::ptrdiff_t> vscan_localized_impl(const Locale& loc,
                                                   std::wstring_view source,
                                                   std::wstring_view format,
                                                   wscan_args args)
{ __builtin_trap() /* STUB: not implemented */; }
template <typename Locale>
scan_expected<std::ptrdiff_t> vscan_localized_impl(
    const Locale& loc,
    wscan_buffer::range_type source,
    std::wstring_view format,
    wscan_args args)
{ __builtin_trap() /* STUB: not implemented */; }

template SCN_PUBLIC auto vscan_localized_impl<std::locale>(const std::locale&,
                                                           std::string_view,
                                                           std::string_view,
                                                           scan_args)
    -> scan_expected<std::ptrdiff_t>;
template SCN_PUBLIC auto vscan_localized_impl<std::locale>(
    const std::locale&,
    scan_buffer::range_type,
    std::string_view,
    scan_args) -> scan_expected<std::ptrdiff_t>;
template SCN_PUBLIC auto vscan_localized_impl<std::locale>(const std::locale&,
                                                           std::wstring_view,
                                                           std::wstring_view,
                                                           wscan_args)
    -> scan_expected<std::ptrdiff_t>;
template SCN_PUBLIC auto vscan_localized_impl<std::locale>(
    const std::locale&,
    wscan_buffer::range_type,
    std::wstring_view,
    wscan_args) -> scan_expected<std::ptrdiff_t>;
#endif

SCN_PUBLIC scan_expected<std::ptrdiff_t> vscan_value_impl(
    std::string_view source,
    basic_scan_arg<scan_context> arg)
{ __builtin_trap() /* STUB: not implemented */; }
SCN_PUBLIC scan_expected<std::ptrdiff_t> vscan_value_impl(
    scan_buffer::range_type source,
    basic_scan_arg<scan_context> arg)
{ __builtin_trap() /* STUB: not implemented */; }

SCN_PUBLIC scan_expected<std::ptrdiff_t> vscan_value_impl(
    std::wstring_view source,
    basic_scan_arg<wscan_context> arg)
{ __builtin_trap() /* STUB: not implemented */; }
SCN_PUBLIC scan_expected<std::ptrdiff_t> vscan_value_impl(
    wscan_buffer::range_type source,
    basic_scan_arg<wscan_context> arg)
{ __builtin_trap() /* STUB: not implemented */; }

#if !SCN_DISABLE_TYPE_SCHAR
template SCN_PUBLIC auto scan_int_impl(std::string_view, signed char&, int)
    -> scan_expected<std::string_view::iterator>;
template SCN_PUBLIC auto scan_int_exhaustive_valid_impl(std::string_view)
    -> signed char;
#endif
#if !SCN_DISABLE_TYPE_SHORT
template SCN_PUBLIC auto scan_int_impl(std::string_view, short&, int)
    -> scan_expected<std::string_view::iterator>;
template SCN_PUBLIC auto scan_int_exhaustive_valid_impl(std::string_view)
    -> short;
#endif
#if !SCN_DISABLE_TYPE_INT
template SCN_PUBLIC auto scan_int_impl(std::string_view, int&, int)
    -> scan_expected<std::string_view::iterator>;
template SCN_PUBLIC auto scan_int_exhaustive_valid_impl(std::string_view)
    -> int;
#endif
#if !SCN_DISABLE_TYPE_LONG
template SCN_PUBLIC auto scan_int_impl(std::string_view, long&, int)
    -> scan_expected<std::string_view::iterator>;
template SCN_PUBLIC auto scan_int_exhaustive_valid_impl(std::string_view)
    -> long;
#endif
#if !SCN_DISABLE_TYPE_LONG_LONG
template SCN_PUBLIC auto scan_int_impl(std::string_view, long long&, int)
    -> scan_expected<std::string_view::iterator>;
template SCN_PUBLIC auto scan_int_exhaustive_valid_impl(std::string_view)
    -> long long;
#endif
#if !SCN_DISABLE_TYPE_UCHAR
template SCN_PUBLIC auto scan_int_impl(std::string_view, unsigned char&, int)
    -> scan_expected<std::string_view::iterator>;
template SCN_PUBLIC auto scan_int_exhaustive_valid_impl(std::string_view)
    -> unsigned char;
#endif
#if !SCN_DISABLE_TYPE_USHORT
template SCN_PUBLIC auto scan_int_impl(std::string_view, unsigned short&, int)
    -> scan_expected<std::string_view::iterator>;
template SCN_PUBLIC auto scan_int_exhaustive_valid_impl(std::string_view)
    -> unsigned short;
#endif
#if !SCN_DISABLE_TYPE_UINT
template SCN_PUBLIC auto scan_int_impl(std::string_view, unsigned int&, int)
    -> scan_expected<std::string_view::iterator>;
template SCN_PUBLIC auto scan_int_exhaustive_valid_impl(std::string_view)
    -> unsigned int;
#endif
#if !SCN_DISABLE_TYPE_ULONG
template SCN_PUBLIC auto scan_int_impl(std::string_view, unsigned long&, int)
    -> scan_expected<std::string_view::iterator>;
template SCN_PUBLIC auto scan_int_exhaustive_valid_impl(std::string_view)
    -> unsigned long;
#endif
#if !SCN_DISABLE_TYPE_ULONG_LONG
template SCN_PUBLIC auto scan_int_impl(std::string_view,
                                       unsigned long long&,
                                       int)
    -> scan_expected<std::string_view::iterator>;
template SCN_PUBLIC auto scan_int_exhaustive_valid_impl(std::string_view)
    -> unsigned long long;
#endif

#if SCN_HAS_INT128

#if !SCN_DISABLE_TYPE_INT128
template SCN_PUBLIC auto scan_int_impl(std::string_view, int128&, int)
    -> scan_expected<std::string_view::iterator>;
#endif

#if !SCN_DISABLE_TYPE_UINT128
template SCN_PUBLIC auto scan_int_impl(std::string_view, uint128&, int)
    -> scan_expected<std::string_view::iterator>;
#endif

#endif

///////////////////////////////////////////////////////////////////////////////
// <chrono> scanning
///////////////////////////////////////////////////////////////////////////////

#if !SCN_DISABLE_CHRONO

template <typename T>
struct datetime_setter;

template <typename T>
struct unreachable_datetime_setter {
    template <typename Handler>
    static void set_subsec(Handler&, T&, setter_state&, double)
    { __builtin_trap() /* STUB: not implemented */; }

    template <typename Handler>
    static void set_sec(Handler&, T&, setter_state&, int)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_min(Handler&, T&, setter_state&, int)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_hour24(Handler&, T&, setter_state&, int)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_hour12(Handler&, T&, setter_state&, int)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_mday(Handler&, T&, setter_state&, int)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_mon(Handler&, T&, setter_state&, int)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_full_year(Handler&, T&, setter_state&, int)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_century(Handler&, T&, setter_state&, int)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_short_year(Handler&, T&, setter_state&, int)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_wday(Handler&, T&, setter_state&, int)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_yday(Handler&, T&, setter_state&, int)
    { __builtin_trap() /* STUB: not implemented */; }

    template <typename Handler>
    static void set_tz_offset(Handler&, T&, setter_state&, std::chrono::minutes)
    { __builtin_trap() /* STUB: not implemented */; }

    template <typename Handler>
    static void set_tz_name(Handler&, T&, setter_state&, const std::string&)
    { __builtin_trap() /* STUB: not implemented */; }

    static void handle_am_pm(T&, setter_state&)
    { __builtin_trap() /* STUB: not implemented */; }

    static void handle_short_year_and_century(T&, setter_state&)
    { __builtin_trap() /* STUB: not implemented */; }
};

template <>
struct datetime_setter<std::tm> {
    template <typename Handler>
    static void set_subsec(Handler& h, std::tm&, setter_state&, double)
    { __builtin_trap() /* STUB: not implemented */; }

    template <typename Handler>
    static void set_sec(Handler& h, std::tm& t, setter_state& st, int s)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_min(Handler& h, std::tm& t, setter_state& st, int m)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_hour24(Handler& hdl, std::tm& t, setter_state& st, int h)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_hour12(Handler& hdl, std::tm& t, setter_state& st, int h)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_mday(Handler& h, std::tm& t, setter_state& st, int d)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_mon(Handler& h, std::tm& t, setter_state& st, int m)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_full_year(Handler& h, std::tm& t, setter_state& st, int y)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_century(Handler& h, std::tm&, setter_state& st, int c)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_short_year(Handler& h, std::tm&, setter_state& st, int y)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_wday(Handler& h, std::tm& t, setter_state& st, int d)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_yday(Handler& h, std::tm& t, setter_state& st, int d)
    { __builtin_trap() /* STUB: not implemented */; }

    template <typename Handler>
    static void set_tz_offset(Handler& h,
                              std::tm& t,
                              setter_state&,
                              std::chrono::minutes o)
    { __builtin_trap() /* STUB: not implemented */; }

    template <typename Handler>
    static void set_tz_name(Handler& h,
                            std::tm&,
                            setter_state&,
                            const std::string&)
    { __builtin_trap() /* STUB: not implemented */; }

    static void handle_am_pm(std::tm& t, setter_state& st)
    { __builtin_trap() /* STUB: not implemented */; }

    static void handle_short_year_and_century(std::tm& t, setter_state& st)
    { __builtin_trap() /* STUB: not implemented */; }
};

template <>
struct datetime_setter<datetime_components> {
    template <typename Handler>
    static void set_subsec(Handler& h,
                           datetime_components& t,
                           setter_state& st,
                           double s)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_sec(Handler& h,
                        datetime_components& t,
                        setter_state& st,
                        int s)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_min(Handler& h,
                        datetime_components& t,
                        setter_state& st,
                        int m)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_hour24(Handler& hdl,
                           datetime_components& t,
                           setter_state& st,
                           int h)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_hour12(Handler& hdl,
                           datetime_components& t,
                           setter_state& st,
                           int h)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_mday(Handler& h,
                         datetime_components& t,
                         setter_state& st,
                         int d)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_mon(Handler& h,
                        datetime_components& t,
                        setter_state& st,
                        int m)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_full_year(Handler& h,
                              datetime_components& t,
                              setter_state& st,
                              int y)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_century(Handler& h,
                            datetime_components& t,
                            setter_state& st,
                            int c)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_short_year(Handler& h,
                               datetime_components& t,
                               setter_state& st,
                               int y)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_wday(Handler& h,
                         datetime_components& t,
                         setter_state& st,
                         int d)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_yday(Handler& h,
                         datetime_components& t,
                         setter_state& st,
                         int d)
    { __builtin_trap() /* STUB: not implemented */; }

    template <typename Handler>
    static void set_tz_offset(Handler& h,
                              datetime_components& t,
                              setter_state& st,
                              std::chrono::minutes o)
    { __builtin_trap() /* STUB: not implemented */; }

    template <typename Handler>
    static void set_tz_name(Handler& h,
                            datetime_components& t,
                            setter_state& st,
                            std::string n)
    { __builtin_trap() /* STUB: not implemented */; }

    static void handle_am_pm(datetime_components& t, setter_state& st)
    { __builtin_trap() /* STUB: not implemented */; }

    static void handle_short_year_and_century(datetime_components& t,
                                              setter_state& st)
    { __builtin_trap() /* STUB: not implemented */; }
};

template <>
struct datetime_setter<tm_with_tz> : datetime_setter<std::tm> {
    template <typename Handler>
    static void set_tz_offset(Handler& h,
                              tm_with_tz& t,
                              setter_state& st,
                              std::chrono::minutes o)
    { __builtin_trap() /* STUB: not implemented */; }

    template <typename Handler>
    static void set_tz_name(Handler& h,
                            tm_with_tz& t,
                            setter_state& st,
                            std::string n)
    { __builtin_trap() /* STUB: not implemented */; }
};

template <>
struct datetime_setter<weekday> : unreachable_datetime_setter<weekday> {
    template <typename Handler>
    static void set_wday(Handler& h, weekday& t, setter_state& st, int d)
    { __builtin_trap() /* STUB: not implemented */; }
};

template <>
struct datetime_setter<day> : unreachable_datetime_setter<day> {
    template <typename Handler>
    static void set_mday(Handler& h, day& t, setter_state& st, int d)
    { __builtin_trap() /* STUB: not implemented */; }
};

template <>
struct datetime_setter<month> : unreachable_datetime_setter<month> {
    template <typename Handler>
    static void set_mon(Handler& h, month& t, setter_state& st, int m)
    { __builtin_trap() /* STUB: not implemented */; }
};

template <>
struct datetime_setter<year> : unreachable_datetime_setter<year> {
    template <typename Handler>
    static void set_full_year(Handler& h, year& t, setter_state& st, int y)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_century(Handler& h, year& t, setter_state& st, int c)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_short_year(Handler& h, year& t, setter_state& st, int y)
    { __builtin_trap() /* STUB: not implemented */; }
};

template <>
struct datetime_setter<month_day> : unreachable_datetime_setter<month_day> {
    template <typename Handler>
    static void set_mon(Handler& h, month_day& t, setter_state& st, int m)
    { __builtin_trap() /* STUB: not implemented */; }

    template <typename Handler>
    static void set_mday(Handler& h, month_day& t, setter_state& st, int d)
    { __builtin_trap() /* STUB: not implemented */; }
};

template <>
struct datetime_setter<year_month> : unreachable_datetime_setter<year_month> {
    template <typename Handler>
    static void set_full_year(Handler& h,
                              year_month& t,
                              setter_state& st,
                              int y)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_century(Handler& h, year_month& t, setter_state& st, int c)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_short_year(Handler& h,
                               year_month& t,
                               setter_state& st,
                               int y)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_mon(Handler& h, year_month& t, setter_state& st, int m)
    { __builtin_trap() /* STUB: not implemented */; }
};

template <>
struct datetime_setter<year_month_day>
    : unreachable_datetime_setter<year_month_day> {
    template <typename Handler>
    static void set_full_year(Handler& h,
                              year_month_day& t,
                              setter_state& st,
                              int y)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_century(Handler& h,
                            year_month_day& t,
                            setter_state& st,
                            int c)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_short_year(Handler& h,
                               year_month_day& t,
                               setter_state& st,
                               int y)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_mon(Handler& h, year_month_day& t, setter_state& st, int m)
    { __builtin_trap() /* STUB: not implemented */; }
    template <typename Handler>
    static void set_mday(Handler& h, year_month_day& t, setter_state& st, int d)
    { __builtin_trap() /* STUB: not implemented */; }
};

template <typename T, typename Range, typename CharT>
class tm_reader {
public:
    using type = T;
    using setter = datetime_setter<T>;
    using iterator = ranges::iterator_t<Range>;

    tm_reader(Range r, T& t, locale_ref loc)
        : m_range(SCN_MOVE(r)),
          m_begin(ranges::begin(m_range)),
          m_tm(t),
          m_loc(loc)
    { __builtin_trap() /* STUB: not implemented */; }

    void on_text(const CharT* beg, const CharT* end)
    { __builtin_trap() /* STUB: not implemented */; }
    void on_whitespace()
    { __builtin_trap() /* STUB: not implemented */; }

    void on_localized()
    { __builtin_trap() /* STUB: not implemented */; }

    void on_full_year(numeric_system sys = numeric_system::standard)
    { __builtin_trap() /* STUB: not implemented */; }
    void on_short_year(numeric_system sys = numeric_system::standard)
    { __builtin_trap() /* STUB: not implemented */; }
    void on_century(numeric_system sys = numeric_system::standard)
    { __builtin_trap() /* STUB: not implemented */; }
    void on_iso_week_based_year()
    { __builtin_trap() /* STUB: not implemented */; }
    void on_iso_week_based_short_year()
    { __builtin_trap() /* STUB: not implemented */; }
    void on_loc_offset_year()
    { __builtin_trap() /* STUB: not implemented */; }

    void on_month_name()
    { __builtin_trap() /* STUB: not implemented */; }
    void on_dec_month(numeric_system sys = numeric_system::standard)
    { __builtin_trap() /* STUB: not implemented */; }

    void on_dec0_week_of_year(numeric_system = numeric_system::standard)
    { __builtin_trap() /* STUB: not implemented */; }
    void on_dec1_week_of_year()
    { __builtin_trap() /* STUB: not implemented */; }
    void on_iso_week_of_year()
    { __builtin_trap() /* STUB: not implemented */; }
    void on_day_of_year()
    { __builtin_trap() /* STUB: not implemented */; }
    void on_day_of_month(numeric_system sys = numeric_system::standard)
    { __builtin_trap() /* STUB: not implemented */; }

    void on_weekday_name()
    { __builtin_trap() /* STUB: not implemented */; }
    void on_dec0_weekday(numeric_system sys = numeric_system::standard)
    { __builtin_trap() /* STUB: not implemented */; }
    void on_dec1_weekday(numeric_system sys = numeric_system::standard)
    { __builtin_trap() /* STUB: not implemented */; }

    void on_24_hour(numeric_system sys = numeric_system::standard)
    { __builtin_trap() /* STUB: not implemented */; }
    void on_12_hour(numeric_system sys = numeric_system::standard)
    { __builtin_trap() /* STUB: not implemented */; }
    void on_minute(numeric_system sys = numeric_system::standard)
    { __builtin_trap() /* STUB: not implemented */; }
    void on_second(numeric_system sys = numeric_system::standard)
    { __builtin_trap() /* STUB: not implemented */; }
    void on_subsecond(numeric_system sys = numeric_system::standard)
    { __builtin_trap() /* STUB: not implemented */; }

    void on_tz_offset(numeric_system sys = numeric_system::standard)
    { __builtin_trap() /* STUB: not implemented */; }
    void on_tz_name()
    { __builtin_trap() /* STUB: not implemented */; }

    void on_loc_datetime(numeric_system sys = numeric_system::standard)
    { __builtin_trap() /* STUB: not implemented */; }
    void on_loc_date(numeric_system sys = numeric_system::standard)
    { __builtin_trap() /* STUB: not implemented */; }
    void on_loc_time(numeric_system sys = numeric_system::standard)
    { __builtin_trap() /* STUB: not implemented */; }
    void on_us_date()
    { __builtin_trap() /* STUB: not implemented */; }
    void on_iso_date()
    { __builtin_trap() /* STUB: not implemented */; }
    void on_loc_12_hour_time()
    { __builtin_trap() /* STUB: not implemented */; }
    void on_24_hour_time()
    { __builtin_trap() /* STUB: not implemented */; }
    void on_iso_time()
    { __builtin_trap() /* STUB: not implemented */; }
    void on_am_pm()
    { __builtin_trap() /* STUB: not implemented */; }

    void on_epoch_offset()
    { __builtin_trap() /* STUB: not implemented */; }
    void on_duration_tick_count()
    { __builtin_trap() /* STUB: not implemented */; }
    void on_duration_suffix()
    { __builtin_trap() /* STUB: not implemented */; }

    void verify()
    { __builtin_trap() /* STUB: not implemented */; }

    scan_expected<void> get_error() const
    { __builtin_trap() /* STUB: not implemented */; }

    void on_error(const char* msg)
    { __builtin_trap() /* STUB: not implemented */; }

    void set_error(scan_error e)
    { __builtin_trap() /* STUB: not implemented */; }

    iterator get_iterator() const
    { __builtin_trap() /* STUB: not implemented */; }

private:
    void unimplemented()
    { __builtin_trap() /* STUB: not implemented */; }

    int read_classic_unsigned_integer(int min_digits, int max_digits)
    { __builtin_trap() /* STUB: not implemented */; }

    bool consume_ch(char ch)
    { __builtin_trap() /* STUB: not implemented */; }

    bool consume_code_unit(CharT ch)
    { __builtin_trap() /* STUB: not implemented */; }

    template <typename OptT, std::size_t N>
    std::optional<OptT> try_one_of_str_nocase(
        std::array<std::pair<std::string_view, OptT>, N>& options)
    { __builtin_trap() /* STUB: not implemented */; }

#if !SCN_DISABLE_LOCALE
    struct localized_read_state {
        using facet_iterator_type =
            ranges::iterator_t<decltype(ranges::views::common(
                SCN_DECLVAL(Range&)))>;
        using time_facet_type = std::time_get<CharT, facet_iterator_type>;
        using numpunct_facet_type = std::numpunct<CharT>;

        std::locale locale;
        const time_facet_type* time_facet;
        const numpunct_facet_type* numpunct_facet;
        std::basic_stringstream<CharT> dummy_stream;
    };

    localized_read_state& get_localized_read_state()
    { __builtin_trap() /* STUB: not implemented */; }

    std::optional<std::tm> do_read_localized(std::basic_string_view<CharT> fmt)
    { __builtin_trap() /* STUB: not implemented */; }

    std::optional<std::tm> read_localized(std::string_view fmt,
                                          std::wstring_view wfmt)
    { __builtin_trap() /* STUB: not implemented */; }

    std::optional<localized_read_state> m_loc_state;
#else
    std::optional<std::tm> read_localized(std::string_view, std::wstring_view)
    { __builtin_trap() /* STUB: not implemented */; }
#endif  // !SCN_DISABLE_LOCALE

    Range m_range;
    iterator m_begin;
    T& m_tm;
    setter_state m_st{};
    locale_ref m_loc{};
    scan_expected<void> m_error{};
};

template <typename CharT, typename T, typename Context>
auto chrono_scan_inner_impl(std::basic_string_view<CharT> fmt,
                            T& t,
                            Context& ctx)
    -> scan_expected<typename Context::iterator>
{ __builtin_trap() /* STUB: not implemented */; }

template <typename CharT, typename T, typename Context>
auto chrono_scan_impl(std::basic_string_view<CharT> fmt_str, T& t, Context& ctx)
    -> scan_expected<typename Context::iterator>
{ __builtin_trap() /* STUB: not implemented */; }

template auto chrono_scan_impl(std::string_view, std::tm&, scan_context&)
    -> scan_expected<scan_context::iterator>;
template auto chrono_scan_impl(std::string_view, tm_with_tz&, scan_context&)
    -> scan_expected<scan_context::iterator>;
template auto chrono_scan_impl(std::string_view,
                               datetime_components&,
                               scan_context&)
    -> scan_expected<scan_context::iterator>;

template auto chrono_scan_impl(std::wstring_view, std::tm&, wscan_context&)
    -> scan_expected<wscan_context::iterator>;
template auto chrono_scan_impl(std::wstring_view, tm_with_tz&, wscan_context&)
    -> scan_expected<wscan_context::iterator>;
template auto chrono_scan_impl(std::wstring_view,
                               datetime_components&,
                               wscan_context&)
    -> scan_expected<wscan_context::iterator>;

}  // namespace detail

#endif  // !SCN_DISABLE_CHRONO

#if !SCN_DISABLE_IOSTREAM

namespace detail {

template <typename CharT>
SCN_PUBLIC basic_scan_istream_buffer<CharT>::basic_scan_istream_buffer(
    std::basic_istream<CharT>& strm) noexcept
    : base(typename base::non_contiguous_tag{}), m_stream(&strm)
{
}

template <typename CharT>
SCN_PUBLIC basic_scan_istream_buffer<CharT>::~basic_scan_istream_buffer() =
    default;

template <typename CharT>
SCN_PUBLIC bool basic_scan_istream_buffer<CharT>::do_fill()
{ __builtin_trap() /* STUB: not implemented */; }

template <typename CharT>
SCN_PUBLIC bool basic_scan_istream_buffer<CharT>::do_sync(
    std::ptrdiff_t position)
{ __builtin_trap() /* STUB: not implemented */; }

template basic_scan_istream_buffer<char>::basic_scan_istream_buffer(
    std::istream&) noexcept;
template basic_scan_istream_buffer<wchar_t>::basic_scan_istream_buffer(
    std::wistream&) noexcept;

template basic_scan_istream_buffer<char>::~basic_scan_istream_buffer();
template basic_scan_istream_buffer<wchar_t>::~basic_scan_istream_buffer();

}  // namespace detail

#endif  // !SCN_DISABLE_IOSTREAM

SCN_END_NAMESPACE
}  // namespace scn
