#ifndef CFEATURES_H_
#define CFEATURES_H_

/**
 * @file cfeatures.h
 * @brief Core C utilities: compile-time assertions, array helpers,
 * memory zeroing/copying, safe casts, stringification, token concatenation,
 * and platform/compiler attributes.
 */
#include <stdarg.h> /* va_list */
#include <wchar.h>  /* wchar_t */
#include <string.h> /* memcpy, memset */

#include <cplatforms.h>

/* -------------------------------------------------------------
   Stringification and token concatenation
   ------------------------------------------------------------- */
#ifdef DOXYGEN_SECTION
/**
 * @brief Converts a macro argument into a string literal.
 *
 * Example:
 * @code
 * #define FOO 42
 * const char *s = CMAKESTRING(FOO); // s == "42"
 * @endcode
 *
 * @param x The macro argument.
 */
#define CMAKESTRING(x)

/**
 * @brief Concatenates two tokens into a single token.
 *
 * Example:
 * @code
 * int myvar1 = 10;
 * int CCONCAT(myvar, 1) = 20; // creates myvar1
 * @endcode
 *
 * @param a First token.
 * @param b Second token.
 */
#define CCONCAT(a, b)

/**
 * @brief Suppresses unused variable warnings.
 *
 * Example:
 * @code
 * int x;
 * IGNORE(x); // prevents compiler warnings
 * @endcode
 *
 * @param x Variable or expression to ignore.
 */
#define IGNORE(x)
#else
#define CMAKESTRING_IMPL(x) #x
#define CMAKESTRING(x) CMAKESTRING_IMPL(x)

#define CCONCAT_IMPL(a, b) a##b
#define CCONCAT(a, b) CCONCAT_IMPL(a, b)

#define IGNORE(x) ((void)(x))
#endif /* DOXYGEN_SECTION */

/* -------------------------------------------------------------
   Compile-time assertions
   ------------------------------------------------------------- */
#ifdef DOXYGEN_SECTION
/**
 * @brief Compile-time assertion.
 *
 * Example:
 * @code
 * cstatic_assert(sizeof(int) == 4, int_must_be_4_bytes);
 * @endcode
 *
 * @param expr Expression to evaluate.
 * @param diag Diagnostic label for failure message.
 */
#define cstatic_assert(expr, diag)
#else
#ifdef __cplusplus
#if __cplusplus >= 202311L
#define cstatic_assert(expr, diag) static_assert(expr, #diag)
#endif
#elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L)
#define cstatic_assert(expr, diag) _Static_assert(expr, #diag)
#endif

#ifndef cstatic_assert
#define CSA_CONCAT(a, b) CCONCAT(a, b)
#define cstatic_assert(expr, diag)                                             \
    typedef char CSA_CONCAT(_cstatic_assert_, __COUNTER__)[(expr) ? 1 : -1]
#endif
#endif /* DOXYGEN_SECTION */

/* Two's complement check */
cstatic_assert((int)~(int)0 == (int)-1, two_s_complement);

#include <cbool.h>
#include <ctypes.h>

/* -------------------------------------------------------------
   Safe C-style casts
   ------------------------------------------------------------- */
#ifdef DOXYGEN_SECTION
/**
 * @brief Safe static cast.
 *
 * Example:
 * @code
 * int i = 42;
 * double d = cstatic_cast(double, i);
 * @endcode
 */
#define cstatic_cast(type, value)

/**
 * @brief Safe reinterpret cast.
 *
 * Example:
 * @code
 * int i = 0x12345678;
 * void *p = creinterpret_cast(void*, &i);
 * @endcode
 */
#define creinterpret_cast(type, value)

/**
 * @brief Safe const cast.
 *
 * Example:
 * @code
 * const int ci = 42;
 * int *pi = cconst_cast(int*, &ci);
 * @endcode
 */
#define cconst_cast(type, value)
#else
#ifdef __cplusplus
#define cstatic_cast(type, value) static_cast<type>(value)
#define creinterpret_cast(type, value) reinterpret_cast<type>(value)
#define cconst_cast(type, value) const_cast<type>(value)
#else
#define cstatic_cast(type, value) ((type)(value))
#define creinterpret_cast(type, value) ((type)(value))
#define cconst_cast(type, value) ((type)(value))
#endif
#endif /* DOXYGEN_SECTION */

/* -------------------------------------------------------------
   Array utilities
   ------------------------------------------------------------- */
#ifdef DOXYGEN_SECTION
/**
 * @brief Returns the number of elements in an array.
 *
 * Example:
 * @code
 * int arr[10];
 * size_t len = array_length(arr); // len == 10
 * @endcode
 *
 * @note Only works for actual arrays, not pointers.
 */
#define array_length(xs)

/**
 * @brief Returns the last element of an array.
 *
 * Example:
 * @code
 * int arr[3] = {1, 2, 3};
 * int last = array_tail(arr); // last == 3
 * @endcode
 */
#define array_tail(xs)

/**
 * @brief Returns a pointer to one past the last element of an array.
 *
 * Example:
 * @code
 * int arr[3];
 * int *end = array_end(arr); // pointer to arr[3]
 * @endcode
 */
#define array_end(xs)
#else
#define array_length(xs)                                                       \
    (sizeof(xs) / sizeof((xs)[0])                                              \
     + 0 * (int)(sizeof(struct {                                               \
           int _array_static_check[(sizeof(xs) == sizeof(void *) ? -1 : 1)];   \
       })))

#define array_tail(xs) ((xs)[array_length(xs) - 1])
#define array_end(xs) (&(xs)[array_length(xs)])
#endif /* DOXYGEN_SECTION */

/* -------------------------------------------------------------
   Alignment test
   ------------------------------------------------------------- */
typedef struct ALIGNMENT_TEST {
    char c;
    void *p;
} ALIGNMENT_TEST;
cstatic_assert(sizeof(ALIGNMENT_TEST) == sizeof(void *), calignment_test);

/* -------------------------------------------------------------
   C function definitions (C++ safe)
   ------------------------------------------------------------- */

#include <prologue.h>

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------
   Memory operations
   ------------------------------------------------------------- */
#ifdef DOXYGEN_SECTION
/**
 * @brief Copies the value from src to dst.
 *
 * Example:
 * @code
 * int a = 5;
 * int b;
 * ccopyp(&b, &a); // b == 5
 * @endcode
 *
 * @param[out] dst Destination pointer.
 * @param[in] src Source pointer.
 */
#define ccopyp(dst, src)

/**
 * @brief Zeroes the value of a variable.
 *
 * Example:
 * @code
 * int x = 42;
 * czero(x); // x == 0
 * @endcode
 *
 * @param x Variable to zero.
 */
#define czero(x)

/**
 * @brief Zeroes the memory pointed by p.
 *
 * Example:
 * @code
 * int arr[3];
 * czerop(arr); // arr[0..2] == 0
 * @endcode
 *
 * @param p Pointer to memory.
 */
#define czerop(p)

/**
 * @brief Zeroes the contents of an array.
 *
 * Example:
 * @code
 * int arr[5];
 * czeroa(arr); // arr[0..4] == 0
 * @endcode
 *
 * @param xs Array to zero.
 */
#define czeroa(xs)
#else
#define ccopyp(dst, src)                                                       \
    do {                                                                       \
        cstatic_assert(sizeof(*(dst)) == sizeof(*(src)), ccopyp);              \
        memcpy(dst, src, sizeof(*(src)));                                      \
    } while (0)

#define czero(x) memset(&(x), 0x00, sizeof((x)))
#define czerop(p) memset((p), 0x00, sizeof(*(p)))
#define czeroa(xs) memset((xs), 0x00, sizeof((xs)))
#endif /* DOXYGEN_SECTION */

/* -------------------------------------------------------------
   End extern "C" block
   ------------------------------------------------------------- */
#ifdef __cplusplus
}
#endif

#include <epilogue.h>

#endif /* CFEATURES_H_ */
