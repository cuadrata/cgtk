/* GLIB - Library of useful routines for C programming
 * Copyright (C) 1995-1997  Peter Mattis, Spencer Kimball and Josh MacDonald
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this library; if not, see
 * <https://www.gnu.org/licenses/>.
 */

/*
 * Modified by the GLib Team and others 1997-1999. See the AUTHORS
 * file for a list of people on the GLib Team. See the ChangeLog
 * files for a list of changes. These files are distributed with
 * GLib at ftp://ftp.gtk.org/pub/gtk/.
 */

#ifndef __G_LIB_H__
#define __G_LIB_H__

/* system specific config file glibconfig.h provides definitions for
 * the extrema of many of the standard types. These are:
 *
 *  G_MINSHORT, G_MAXSHORT
 *  G_MININT, G_MAXINT
 *  G_MINLONG, G_MAXLONG
 *  G_MINFLOAT, G_MAXFLOAT
 *  G_MINDOUBLE, G_MAXDOUBLE
 *
 * It also provides the following typedefs:
 *
 *  gint8, guint8
 *  gint16, guint16
 *  gint32, guint32
 *  gint64, guint64
 *
 * It defines the G_BYTE_ORDER symbol to one of G_*_ENDIAN (see later in
 * this file).
 *
 * And it provides a way to store and retrieve a `gint' in/from a `gpointer'.
 * This is useful to pass an integer instead of a pointer to a callback.
 *
 *  GINT_TO_POINTER(i), GUINT_TO_POINTER(i)
 *  GPOINTER_TO_INT(p), GPOINTER_TO_UINT(p)
 *
 * Finally, it provide the following wrappers to STDC functions:
 *
 *  g_ATEXIT
 *    To register hooks which are executed on exit().
 *    Usually a wrapper for STDC atexit.
 *
 *  void *g_memmove(void *dest, const void *src, guint count);
 *    A wrapper for STDC memmove, or an implementation, if memmove doesn't
 *    exist. The prototype looks like the above, give or take a const,
 *    or size_t.
 */
#include <glibconfig.h>

/* include varargs functions for assertment macros
 */
#include <stdarg.h>
#include <stddef.h>     /* offsetof() */
#include <sys/types.h>  /* ssize_t */

/* optionally feature DMALLOC memory allocation debugger
 */
#ifdef USE_DMALLOC
#include "dmalloc.h"
#endif



/* Unix */

#define G_DIR_SEPARATOR '/'
#define G_DIR_SEPARATOR_S "/"
#define G_SEARCHPATH_SEPARATOR ':'
#define G_SEARCHPATH_SEPARATOR_S ":"



#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/* Provide definitions for some commonly used macros.
 *  Some of them are only provided if they haven't already
 *  been defined. It is assumed that if they are already
 *  defined then the current definition is correct.
 */
#ifndef NULL
#define NULL    ((void*) 0)
#endif

#ifndef FALSE
#define FALSE   (0)
#endif

#ifndef TRUE
#define TRUE    (!FALSE)
#endif

#undef  MAX
#define MAX(a, b)  (((a) > (b)) ? (a) : (b))

#undef  MIN
#define MIN(a, b)  (((a) < (b)) ? (a) : (b))

#undef  ABS
#define ABS(a)     (((a) < 0) ? -(a) : (a))

#undef  CLAMP
#define CLAMP(x, low, high)  (((x) > (high)) ? (high) : (((x) < (low)) ? (low) : (x)))


/* G_VA_COPY() copies a va_list: C99's va_copy(), or before C99 the
 * __va_copy() that GCC and Clang provide.
 */
#if defined (__STDC_VERSION__) && __STDC_VERSION__ >= 199901L
#  define G_VA_COPY(ap1, ap2)     va_copy ((ap1), (ap2))
#else
#  define G_VA_COPY(ap1, ap2)     __va_copy ((ap1), (ap2))
#endif


/* Provide convenience macros for handling structure
 * fields through their offsets.
 */
#define G_STRUCT_OFFSET(struct_type, member)    \
    ((gulong) offsetof (struct_type, member))
#define G_STRUCT_MEMBER_P(struct_p, struct_offset)   \
    ((gpointer) ((gchar*) (struct_p) + (gulong) (struct_offset)))
#define G_STRUCT_MEMBER(member_type, struct_p, struct_offset)   \
    (*(member_type*) G_STRUCT_MEMBER_P ((struct_p), (struct_offset)))


/* inline is a keyword from C99 on. Programs built against CGTK as C89
 * get GCC's and Clang's __inline__ instead, and no inlining from other
 * compilers. G_CAN_INLINE says whether inline function bodies are worth
 * compiling; G_INLINE_FUNC, below, how to declare them.
 */
#ifndef G_INLINE_FUNC
#  define G_CAN_INLINE 1
#endif
#if !defined (__STDC_VERSION__) || __STDC_VERSION__ < 199901L
#  if defined (__GNUC__)
#    undef inline
#    define inline __inline__
#  elif !defined (__cplusplus)
#    undef inline
#    define inline /* don't inline, then */
#    ifndef G_INLINE_FUNC
#      undef G_CAN_INLINE
#    endif
#  endif
#endif
/* GCC used to get "extern inline", which under GNU89 semantics never
 * emits an out-of-line copy. Under C99 semantics it emits an external
 * definition in every translation unit, so linking fails with duplicate
 * symbols. Use static inline everywhere; gutils.c still defines
 * G_INLINE_FUNC as extern to provide the exported out-of-line copies.
 */
#ifndef G_INLINE_FUNC
#  ifdef G_CAN_INLINE
#    define G_INLINE_FUNC static inline
#  else
#    define G_INLINE_FUNC extern
#  endif
#endif /* !G_INLINE_FUNC */


/* Provide simple macro statement wrappers (adapted from Perl):
 *  G_STMT_START { statements; } G_STMT_END;
 *  can be used as a single statement, as in
 *  if (x) G_STMT_START { ... } G_STMT_END; else ...
 *
 *  The statements are wrapped within `do' and `while (0)', which is
 *  ISO C for every compiler.
 */
#if !(defined (G_STMT_START) && defined (G_STMT_END))
#  define G_STMT_START  do
#  define G_STMT_END    while (0)
#endif


/* Provide macros to feature the GCC function attribute.
 */
#if     __GNUC__ > 2 || (__GNUC__ == 2 && __GNUC_MINOR__ > 4)
#define G_GNUC_PRINTF( format_idx, arg_idx )    \
  __attribute__((format (printf, format_idx, arg_idx)))
#define G_GNUC_SCANF( format_idx, arg_idx )     \
  __attribute__((format (scanf, format_idx, arg_idx)))
#define G_GNUC_FORMAT( arg_idx )                \
  __attribute__((format_arg (arg_idx)))
#define G_GNUC_NORETURN                         \
  __attribute__((noreturn))
#define G_GNUC_CONST                            \
  __attribute__((const))
#define G_GNUC_UNUSED                           \
  __attribute__((unused))
#else   /* !__GNUC__ */
#define G_GNUC_PRINTF( format_idx, arg_idx )
#define G_GNUC_SCANF( format_idx, arg_idx )
#define G_GNUC_FORMAT( arg_idx )
#define G_GNUC_NORETURN
#define G_GNUC_CONST
#define G_GNUC_UNUSED
#endif  /* !__GNUC__ */


/* These used to wrap GCC's __FUNCTION__ and __PRETTY_FUNCTION__, which
 * were string literals in GCC 2.x and could be concatenated with other
 * literals. Since GCC 3.4 they are variables (like C99's __func__), so
 * no single definition can serve both concatenating and %s-argument
 * callers. Keep them as empty literals so existing code that pastes
 * them onto strings still compiles; new code should use __func__.
 */
#define G_GNUC_FUNCTION         ""
#define G_GNUC_PRETTY_FUNCTION  ""

/* The name of the function it is used in, as a string, for messages.
 * This one is a variable and cannot be pasted onto a literal.
 */
#define G_STRFUNC               ((const char *) (__func__))

/* A function taking a list of pointers that must end in NULL. */
#if defined (__GNUC__) && __GNUC__ >= 4
#  define G_GNUC_NULL_TERMINATED __attribute__((__sentinel__))
#else
#  define G_GNUC_NULL_TERMINATED
#endif

/* we try to provide a usefull equivalent for ATEXIT if it is
 * not defined, but use is actually abandoned. people should
 * use g_atexit() instead.
 */
#ifndef ATEXIT
# define ATEXIT(proc)   g_ATEXIT(proc)
#else
# define G_NATIVE_ATEXIT
#endif /* ATEXIT */

/* Hacker macro to place breakpoints for elected machines.
 * Actual use is strongly deprecated of course ;)
 * It used inline assembly on i386 and Alpha and expanded to nothing
 * everywhere else; it now expands to nothing everywhere.
 */
#define G_BREAKPOINT()


/* Provide macros for easily allocating memory. The macros
 *  will cast the allocated memory to the specified type
 *  in order to avoid compiler warnings. (Makes the code neater).
 */

#ifdef __DMALLOC_H__
#  define g_new(type, count)            (ALLOC (type, count))
#  define g_new0(type, count)           (CALLOC (type, count))
#  define g_renew(type, mem, count)     (REALLOC (mem, type, count))
#else /* __DMALLOC_H__ */
#  define g_new(type, count)      \
      ((type *) g_malloc ((unsigned) sizeof (type) * (count)))
#  define g_new0(type, count)     \
      ((type *) g_malloc0 ((unsigned) sizeof (type) * (count)))
#  define g_renew(type, mem, count)       \
      ((type *) g_realloc (mem, (unsigned) sizeof (type) * (count)))
#endif /* __DMALLOC_H__ */

#define g_mem_chunk_create(type, pre_alloc, alloc_type) ( \
  g_mem_chunk_new (#type " mem chunks (" #pre_alloc ")", \
                   sizeof (type), \
                   sizeof (type) * (pre_alloc), \
                   (alloc_type)) \
)
#define g_chunk_new(type, chunk)        ( \
  (type *) g_mem_chunk_alloc (chunk) \
)
#define g_chunk_new0(type, chunk)       ( \
  (type *) g_mem_chunk_alloc0 (chunk) \
)
#define g_chunk_free(mem, mem_chunk)    G_STMT_START { \
  g_mem_chunk_free ((mem_chunk), (mem)); \
} G_STMT_END


#define g_string(x) #x


/* Provide macros for error handling. The "assert" macros will
 *  exit on failure. The "return" macros will exit the current
 *  function. Two different definitions are given for the macros:
 *  C99 and later report the enclosing function through __func__,
 *  older compilers get the same message without it.
 */

#ifdef G_DISABLE_ASSERT

#define g_assert(expr)
#define g_assert_not_reached()

#else /* !G_DISABLE_ASSERT */

#if defined (__STDC_VERSION__) && __STDC_VERSION__ >= 199901L

#define g_assert(expr)                  G_STMT_START{           \
     if (!(expr))                                               \
       g_log (G_LOG_DOMAIN,                                     \
              G_LOG_LEVEL_ERROR,                                \
              "file %s: line %d (%s): assertion failed: (%s)",  \
              __FILE__,                                         \
              __LINE__,                                         \
              __func__,                         \
              #expr);                   }G_STMT_END

#define g_assert_not_reached()          G_STMT_START{           \
     g_log (G_LOG_DOMAIN,                                       \
            G_LOG_LEVEL_ERROR,                                  \
            "file %s: line %d (%s): should not be reached",     \
            __FILE__,                                           \
            __LINE__,                                           \
            __func__);  }G_STMT_END

#else /* pre-C99: no __func__ */

#define g_assert(expr)                  G_STMT_START{           \
     if (!(expr))                                               \
       g_log (G_LOG_DOMAIN,                                     \
              G_LOG_LEVEL_ERROR,                                \
              "file %s: line %d: assertion failed: (%s)",       \
              __FILE__,                                         \
              __LINE__,                                         \
              #expr);                   }G_STMT_END

#define g_assert_not_reached()          G_STMT_START{   \
     g_log (G_LOG_DOMAIN,                               \
            G_LOG_LEVEL_ERROR,                          \
            "file %s: line %d: should not be reached",  \
            __FILE__,                                   \
            __LINE__);          }G_STMT_END

#endif /* C99 */

#endif /* !G_DISABLE_ASSERT */


#ifdef G_DISABLE_CHECKS

#define g_return_if_fail(expr)
#define g_return_val_if_fail(expr,val)

#else /* !G_DISABLE_CHECKS */

#if defined (__STDC_VERSION__) && __STDC_VERSION__ >= 199901L

#define g_return_if_fail(expr)          G_STMT_START{                   \
     if (!(expr))                                                       \
       {                                                                \
         g_log (G_LOG_DOMAIN,                                           \
                G_LOG_LEVEL_CRITICAL,                                   \
                "file %s: line %d (%s): assertion `%s' failed.",        \
                __FILE__,                                               \
                __LINE__,                                               \
                __func__,                                       \
                #expr);                                                 \
         return;                                                        \
       };                               }G_STMT_END

#define g_return_val_if_fail(expr,val)  G_STMT_START{                   \
     if (!(expr))                                                       \
       {                                                                \
         g_log (G_LOG_DOMAIN,                                           \
                G_LOG_LEVEL_CRITICAL,                                   \
                "file %s: line %d (%s): assertion `%s' failed.",        \
                __FILE__,                                               \
                __LINE__,                                               \
                __func__,                                       \
                #expr);                                                 \
         return val;                                                    \
       };                               }G_STMT_END

#else /* pre-C99: no __func__ */

#define g_return_if_fail(expr)          G_STMT_START{           \
     if (!(expr))                                               \
       {                                                        \
         g_log (G_LOG_DOMAIN,                                   \
                G_LOG_LEVEL_CRITICAL,                           \
                "file %s: line %d: assertion `%s' failed.",     \
                __FILE__,                                       \
                __LINE__,                                       \
                #expr);                                         \
         return;                                                \
       };                               }G_STMT_END

#define g_return_val_if_fail(expr, val) G_STMT_START{           \
     if (!(expr))                                               \
       {                                                        \
         g_log (G_LOG_DOMAIN,                                   \
                G_LOG_LEVEL_CRITICAL,                           \
                "file %s: line %d: assertion `%s' failed.",     \
                __FILE__,                                       \
                __LINE__,                                       \
                #expr);                                         \
         return val;                                            \
       };                               }G_STMT_END

#endif /* C99 */

#endif /* !G_DISABLE_CHECKS */


/* Provide type definitions for commonly used types.
 *  These are useful because a "gint8" can be adjusted
 *  to be 1 byte (8 bits) on all platforms. Similarly and
 *  more importantly, "gint32" can be adjusted to be
 *  4 bytes (32 bits) on all platforms.
 */

typedef char   gchar;
typedef short  gshort;
typedef long   glong;
typedef int    gint;
typedef gint   gboolean;

typedef unsigned char   guchar;
typedef unsigned short  gushort;
typedef unsigned long   gulong;
typedef unsigned int    guint;

typedef float   gfloat;
typedef double  gdouble;

typedef void* gpointer;
typedef const void *gconstpointer;


/* The size of a thing in memory and its signed twin, as GLib 2 has
 * them. GLib 1.2 had 32 bits for both, wherever it was. */
typedef ssize_t gssize;
typedef size_t  gsize;
typedef guint32 GQuark;
typedef gint32  GTime;


/* Portable endian checks and conversions
 *
 * glibconfig.h defines G_BYTE_ORDER which expands to one of
 * the below macros.
 */
#define G_LITTLE_ENDIAN 1234
#define G_BIG_ENDIAN    4321
#define G_PDP_ENDIAN    3412            /* unused, need specific PDP check */


/* Basic bit swapping functions
 */
#define GUINT16_SWAP_LE_BE_CONSTANT(val)        ((guint16) ( \
    (((guint16) (val) & (guint16) 0x00ffU) << 8) | \
    (((guint16) (val) & (guint16) 0xff00U) >> 8)))
#define GUINT32_SWAP_LE_BE_CONSTANT(val)        ((guint32) ( \
    (((guint32) (val) & (guint32) 0x000000ffU) << 24) | \
    (((guint32) (val) & (guint32) 0x0000ff00U) <<  8) | \
    (((guint32) (val) & (guint32) 0x00ff0000U) >>  8) | \
    (((guint32) (val) & (guint32) 0xff000000U) >> 24)))

#define GUINT16_SWAP_LE_BE(val) (GUINT16_SWAP_LE_BE_CONSTANT (val))
#define GUINT32_SWAP_LE_BE(val) (GUINT32_SWAP_LE_BE_CONSTANT (val))

#ifdef G_HAVE_GINT64
#  define GUINT64_SWAP_LE_BE_CONSTANT(val)      ((guint64) ( \
      (((guint64) (val) &                                               \
        (guint64) G_GINT64_CONSTANT(0x00000000000000ffU)) << 56) |      \
      (((guint64) (val) &                                               \
        (guint64) G_GINT64_CONSTANT(0x000000000000ff00U)) << 40) |      \
      (((guint64) (val) &                                               \
        (guint64) G_GINT64_CONSTANT(0x0000000000ff0000U)) << 24) |      \
      (((guint64) (val) &                                               \
        (guint64) G_GINT64_CONSTANT(0x00000000ff000000U)) <<  8) |      \
      (((guint64) (val) &                                               \
        (guint64) G_GINT64_CONSTANT(0x000000ff00000000U)) >>  8) |      \
      (((guint64) (val) &                                               \
        (guint64) G_GINT64_CONSTANT(0x0000ff0000000000U)) >> 24) |      \
      (((guint64) (val) &                                               \
        (guint64) G_GINT64_CONSTANT(0x00ff000000000000U)) >> 40) |      \
      (((guint64) (val) &                                               \
        (guint64) G_GINT64_CONSTANT(0xff00000000000000U)) >> 56)))
#  define GUINT64_SWAP_LE_BE(val) (GUINT64_SWAP_LE_BE_CONSTANT (val))
#endif

#define GUINT16_SWAP_LE_PDP(val)        ((guint16) (val))
#define GUINT16_SWAP_BE_PDP(val)        (GUINT16_SWAP_LE_BE (val))
#define GUINT32_SWAP_LE_PDP(val)        ((guint32) ( \
    (((guint32) (val) & (guint32) 0x0000ffffU) << 16) | \
    (((guint32) (val) & (guint32) 0xffff0000U) >> 16)))
#define GUINT32_SWAP_BE_PDP(val)        ((guint32) ( \
    (((guint32) (val) & (guint32) 0x00ff00ffU) << 8) | \
    (((guint32) (val) & (guint32) 0xff00ff00U) >> 8)))

/* The G*_TO_?E() macros are defined in glibconfig.h.
 * The transformation is symmetric, so the FROM just maps to the TO.
 */
#define GINT16_FROM_LE(val)     (GINT16_TO_LE (val))
#define GUINT16_FROM_LE(val)    (GUINT16_TO_LE (val))
#define GINT16_FROM_BE(val)     (GINT16_TO_BE (val))
#define GUINT16_FROM_BE(val)    (GUINT16_TO_BE (val))
#define GINT32_FROM_LE(val)     (GINT32_TO_LE (val))
#define GUINT32_FROM_LE(val)    (GUINT32_TO_LE (val))
#define GINT32_FROM_BE(val)     (GINT32_TO_BE (val))
#define GUINT32_FROM_BE(val)    (GUINT32_TO_BE (val))

#ifdef G_HAVE_GINT64
#define GINT64_FROM_LE(val)     (GINT64_TO_LE (val))
#define GUINT64_FROM_LE(val)    (GUINT64_TO_LE (val))
#define GINT64_FROM_BE(val)     (GINT64_TO_BE (val))
#define GUINT64_FROM_BE(val)    (GUINT64_TO_BE (val))
#endif

#define GLONG_FROM_LE(val)      (GLONG_TO_LE (val))
#define GULONG_FROM_LE(val)     (GULONG_TO_LE (val))
#define GLONG_FROM_BE(val)      (GLONG_TO_BE (val))
#define GULONG_FROM_BE(val)     (GULONG_TO_BE (val))

#define GINT_FROM_LE(val)       (GINT_TO_LE (val))
#define GUINT_FROM_LE(val)      (GUINT_TO_LE (val))
#define GINT_FROM_BE(val)       (GINT_TO_BE (val))
#define GUINT_FROM_BE(val)      (GUINT_TO_BE (val))


/* Portable versions of host-network order stuff
 */
#define g_ntohl(val) (GUINT32_FROM_BE (val))
#define g_ntohs(val) (GUINT16_FROM_BE (val))
#define g_htonl(val) (GUINT32_TO_BE (val))
#define g_htons(val) (GUINT16_TO_BE (val))


/* Glib version.
 * we prefix variable declarations so they can
 * properly get exported in windows dlls.
 */
#  define GUTILS_C_VAR extern

GUTILS_C_VAR const guint glib_major_version;
GUTILS_C_VAR const guint glib_minor_version;
GUTILS_C_VAR const guint glib_micro_version;
GUTILS_C_VAR const guint glib_interface_age;
GUTILS_C_VAR const guint glib_binary_age;

#define GLIB_CHECK_VERSION(major,minor,micro)    \
    (GLIB_MAJOR_VERSION > (major) || \
     (GLIB_MAJOR_VERSION == (major) && GLIB_MINOR_VERSION > (minor)) || \
     (GLIB_MAJOR_VERSION == (major) && GLIB_MINOR_VERSION == (minor) && \
      GLIB_MICRO_VERSION >= (micro)))

/* Forward declarations of glib types.
 */
typedef struct _GAllocator      GAllocator;
typedef struct _GArray          GArray;
typedef struct _GByteArray      GByteArray;
typedef struct _GCache          GCache;
typedef struct _GCompletion     GCompletion;
typedef struct _GData           GData;
typedef struct _GDebugKey       GDebugKey;
typedef struct _GHashTable      GHashTable;
typedef struct _GHook           GHook;
typedef struct _GHookList       GHookList;
typedef struct _GList           GList;
typedef struct _GMemChunk       GMemChunk;
typedef struct _GNode           GNode;
typedef struct _GPtrArray       GPtrArray;
typedef struct _GRelation       GRelation;
typedef struct _GScanner        GScanner;
typedef struct _GScannerConfig  GScannerConfig;
typedef struct _GSList          GSList;
typedef struct _GString         GString;
typedef struct _GStringChunk    GStringChunk;
typedef struct _GTimer          GTimer;
typedef struct _GTree           GTree;
typedef struct _GTuples         GTuples;
typedef union  _GTokenValue     GTokenValue;
typedef struct _GIOChannel      GIOChannel;

/* Tree traverse flags */
typedef enum
{
  G_TRAVERSE_LEAFS      = 1 << 0,
  G_TRAVERSE_NON_LEAFS  = 1 << 1,
  G_TRAVERSE_ALL        = G_TRAVERSE_LEAFS | G_TRAVERSE_NON_LEAFS,
  G_TRAVERSE_MASK       = 0x03
} GTraverseFlags;

/* Tree traverse orders */
typedef enum
{
  G_IN_ORDER,
  G_PRE_ORDER,
  G_POST_ORDER,
  G_LEVEL_ORDER
} GTraverseType;

/* Log level shift offset for user defined
 * log levels (0-7 are used by GLib).
 */
#define G_LOG_LEVEL_USER_SHIFT  (8)

/* Glib log levels and flags.
 */
typedef enum
{
  /* log flags */
  G_LOG_FLAG_RECURSION          = 1 << 0,
  G_LOG_FLAG_FATAL              = 1 << 1,

  /* GLib log levels */
  G_LOG_LEVEL_ERROR             = 1 << 2,       /* always fatal */
  G_LOG_LEVEL_CRITICAL          = 1 << 3,
  G_LOG_LEVEL_WARNING           = 1 << 4,
  G_LOG_LEVEL_MESSAGE           = 1 << 5,
  G_LOG_LEVEL_INFO              = 1 << 6,
  G_LOG_LEVEL_DEBUG             = 1 << 7,

  G_LOG_LEVEL_MASK              = ~(G_LOG_FLAG_RECURSION | G_LOG_FLAG_FATAL)
} GLogLevelFlags;

/* GLib log levels that are considered fatal by default */
#define G_LOG_FATAL_MASK        (G_LOG_FLAG_RECURSION | G_LOG_LEVEL_ERROR)


typedef gpointer        (*GCacheNewFunc)        (gpointer       key);
typedef gpointer        (*GCacheDupFunc)        (gpointer       value);
typedef void            (*GCacheDestroyFunc)    (gpointer       value);
typedef gint            (*GCompareFunc)         (gconstpointer  a,
                                                 gconstpointer  b);
typedef gchar*          (*GCompletionFunc)      (gpointer);
typedef void            (*GDestroyNotify)       (gpointer       data);
typedef void            (*GDataForeachFunc)     (GQuark         key_id,
                                                 gpointer       data,
                                                 gpointer       user_data);
typedef void            (*GFunc)                (gpointer       data,
                                                 gpointer       user_data);
typedef guint           (*GHashFunc)            (gconstpointer  key);
typedef void            (*GFreeFunc)            (gpointer       data);
typedef void            (*GHFunc)               (gpointer       key,
                                                 gpointer       value,
                                                 gpointer       user_data);
typedef gboolean        (*GHRFunc)              (gpointer       key,
                                                 gpointer       value,
                                                 gpointer       user_data);
typedef gint            (*GHookCompareFunc)     (GHook          *new_hook,
                                                 GHook          *sibling);
typedef gboolean        (*GHookFindFunc)        (GHook          *hook,
                                                 gpointer        data);
typedef void            (*GHookMarshaller)      (GHook          *hook,
                                                 gpointer        data);
typedef gboolean        (*GHookCheckMarshaller) (GHook          *hook,
                                                 gpointer        data);
typedef void            (*GHookFunc)            (gpointer        data);
typedef gboolean        (*GHookCheckFunc)       (gpointer        data);
typedef void            (*GHookFreeFunc)        (GHookList      *hook_list,
                                                 GHook          *hook);
typedef void            (*GLogFunc)             (const gchar   *log_domain,
                                                 GLogLevelFlags log_level,
                                                 const gchar   *message,
                                                 gpointer       user_data);
typedef gboolean        (*GNodeTraverseFunc)    (GNode         *node,
                                                 gpointer       data);
typedef void            (*GNodeForeachFunc)     (GNode         *node,
                                                 gpointer       data);
typedef gint            (*GSearchFunc)          (gpointer       key,
                                                 gpointer       data);
typedef void            (*GScannerMsgFunc)      (GScanner      *scanner,
                                                 gchar         *message,
                                                 gint           error);
typedef gint            (*GTraverseFunc)        (gpointer       key,
                                                 gpointer       value,
                                                 gpointer       data);
typedef void            (*GVoidFunc)            (void);


struct _GList
{
  gpointer data;
  GList *next;
  GList *prev;
};

struct _GSList
{
  gpointer data;
  GSList *next;
};

struct _GString
{
  gchar *str;
  gint len;
  gint allocated_len;   /* the bytes str has room for, as in GLib 2 */
};

struct _GArray
{
  gchar *data;
  guint len;
};

struct _GByteArray
{
  guint8 *data;
  guint   len;
};

struct _GPtrArray
{
  gpointer *pdata;
  guint     len;
};

struct _GTuples
{
  guint len;
};

struct _GDebugKey
{
  gchar *key;
  guint  value;
};


/* Doubly linked lists
 */
void   g_list_push_allocator    (GAllocator     *allocator);
void   g_list_pop_allocator     (void);
GList* g_list_alloc             (void);
void   g_list_free              (GList          *list);
void   g_list_free_1            (GList          *list);
GList* g_list_append            (GList          *list,
                                 gpointer        data);
GList* g_list_prepend           (GList          *list,
                                 gpointer        data);
GList* g_list_insert            (GList          *list,
                                 gpointer        data,
                                 gint            position);
GList* g_list_insert_sorted     (GList          *list,
                                 gpointer        data,
                                 GCompareFunc    func);
GList* g_list_concat            (GList          *list1,
                                 GList          *list2);
GList* g_list_remove            (GList          *list,
                                 gpointer        data);
GList* g_list_remove_link       (GList          *list,
                                 GList          *llink);
GList* g_list_reverse           (GList          *list);
GList* g_list_copy              (GList          *list);
GList* g_list_nth               (GList          *list,
                                 guint           n);
GList* g_list_find              (GList          *list,
                                 gpointer        data);
GList* g_list_find_custom       (GList          *list,
                                 gpointer        data,
                                 GCompareFunc    func);
gint   g_list_position          (GList          *list,
                                 GList          *llink);
gint   g_list_index             (GList          *list,
                                 gpointer        data);
GList* g_list_last              (GList          *list);
GList* g_list_first             (GList          *list);
guint  g_list_length            (GList          *list);
void   g_list_foreach           (GList          *list,
                                 GFunc           func,
                                 gpointer        user_data);
GList* g_list_sort              (GList          *list,
                                 GCompareFunc    compare_func);
gpointer g_list_nth_data        (GList          *list,
                                 guint           n);
#define g_list_previous(list)   ((list) ? (((GList *)(list))->prev) : NULL)
#define g_list_next(list)       ((list) ? (((GList *)(list))->next) : NULL)


/* Singly linked lists
 */
void    g_slist_push_allocator  (GAllocator     *allocator);
void    g_slist_pop_allocator   (void);
GSList* g_slist_alloc           (void);
void    g_slist_free            (GSList         *list);
void    g_slist_free_1          (GSList         *list);
GSList* g_slist_append          (GSList         *list,
                                 gpointer        data);
GSList* g_slist_prepend         (GSList         *list,
                                 gpointer        data);
GSList* g_slist_insert          (GSList         *list,
                                 gpointer        data,
                                 gint            position);
GSList* g_slist_insert_sorted   (GSList         *list,
                                 gpointer        data,
                                 GCompareFunc    func);
GSList* g_slist_concat          (GSList         *list1,
                                 GSList         *list2);
GSList* g_slist_remove          (GSList         *list,
                                 gpointer        data);
GSList* g_slist_remove_link     (GSList         *list,
                                 GSList         *llink);
GSList* g_slist_reverse         (GSList         *list);
GSList* g_slist_copy            (GSList         *list);
GSList* g_slist_nth             (GSList         *list,
                                 guint           n);
GSList* g_slist_find            (GSList         *list,
                                 gpointer        data);
GSList* g_slist_find_custom     (GSList         *list,
                                 gpointer        data,
                                 GCompareFunc    func);
gint    g_slist_position        (GSList         *list,
                                 GSList         *llink);
gint    g_slist_index           (GSList         *list,
                                 gpointer        data);
GSList* g_slist_last            (GSList         *list);
guint   g_slist_length          (GSList         *list);
void    g_slist_foreach         (GSList         *list,
                                 GFunc           func,
                                 gpointer        user_data);
GSList*  g_slist_sort           (GSList          *list,
                                 GCompareFunc    compare_func);
gpointer g_slist_nth_data       (GSList         *list,
                                 guint           n);
#define g_slist_next(slist)     ((slist) ? (((GSList *)(slist))->next) : NULL)


/* Hash tables
 */
GHashTable* g_hash_table_new            (GHashFunc       hash_func,
                                         GCompareFunc    key_compare_func);
void        g_hash_table_destroy        (GHashTable     *hash_table);
void        g_hash_table_insert         (GHashTable     *hash_table,
                                         gpointer        key,
                                         gpointer        value);
void        g_hash_table_remove         (GHashTable     *hash_table,
                                         gconstpointer   key);
gpointer    g_hash_table_lookup         (GHashTable     *hash_table,
                                         gconstpointer   key);
gboolean    g_hash_table_lookup_extended(GHashTable     *hash_table,
                                         gconstpointer   lookup_key,
                                         gpointer       *orig_key,
                                         gpointer       *value);
void        g_hash_table_freeze         (GHashTable     *hash_table);
void        g_hash_table_thaw           (GHashTable     *hash_table);
void        g_hash_table_foreach        (GHashTable     *hash_table,
                                         GHFunc          func,
                                         gpointer        user_data);
guint       g_hash_table_foreach_remove (GHashTable     *hash_table,
                                         GHRFunc         func,
                                         gpointer        user_data);
guint       g_hash_table_size           (GHashTable     *hash_table);


/* Caches
 */
GCache*  g_cache_new           (GCacheNewFunc      value_new_func,
                                GCacheDestroyFunc  value_destroy_func,
                                GCacheDupFunc      key_dup_func,
                                GCacheDestroyFunc  key_destroy_func,
                                GHashFunc          hash_key_func,
                                GHashFunc          hash_value_func,
                                GCompareFunc       key_compare_func);
void     g_cache_destroy       (GCache            *cache);
gpointer g_cache_insert        (GCache            *cache,
                                gpointer           key);
void     g_cache_remove        (GCache            *cache,
                                gpointer           value);
void     g_cache_key_foreach   (GCache            *cache,
                                GHFunc             func,
                                gpointer           user_data);
void     g_cache_value_foreach (GCache            *cache,
                                GHFunc             func,
                                gpointer           user_data);


/* Balanced binary trees
 */
GTree*   g_tree_new      (GCompareFunc   key_compare_func);
void     g_tree_destroy  (GTree         *tree);
void     g_tree_insert   (GTree         *tree,
                          gpointer       key,
                          gpointer       value);
void     g_tree_remove   (GTree         *tree,
                          gpointer       key);
gpointer g_tree_lookup   (GTree         *tree,
                          gpointer       key);
void     g_tree_traverse (GTree         *tree,
                          GTraverseFunc  traverse_func,
                          GTraverseType  traverse_type,
                          gpointer       data);
gpointer g_tree_search   (GTree         *tree,
                          GSearchFunc    search_func,
                          gpointer       data);
gint     g_tree_height   (GTree         *tree);
gint     g_tree_nnodes   (GTree         *tree);



/* N-way tree implementation
 */
struct _GNode
{
  gpointer data;
  GNode   *next;
  GNode   *prev;
  GNode   *parent;
  GNode   *children;
};

#define  G_NODE_IS_ROOT(node)   (((GNode*) (node))->parent == NULL && \
                                 ((GNode*) (node))->prev == NULL && \
                                 ((GNode*) (node))->next == NULL)
#define  G_NODE_IS_LEAF(node)   (((GNode*) (node))->children == NULL)

void     g_node_push_allocator  (GAllocator       *allocator);
void     g_node_pop_allocator   (void);
GNode*   g_node_new             (gpointer          data);
void     g_node_destroy         (GNode            *root);
void     g_node_unlink          (GNode            *node);
GNode*   g_node_insert          (GNode            *parent,
                                 gint              position,
                                 GNode            *node);
GNode*   g_node_insert_before   (GNode            *parent,
                                 GNode            *sibling,
                                 GNode            *node);
GNode*   g_node_prepend         (GNode            *parent,
                                 GNode            *node);
guint    g_node_n_nodes         (GNode            *root,
                                 GTraverseFlags    flags);
GNode*   g_node_get_root        (GNode            *node);
gboolean g_node_is_ancestor     (GNode            *node,
                                 GNode            *descendant);
guint    g_node_depth           (GNode            *node);
GNode*   g_node_find            (GNode            *root,
                                 GTraverseType     order,
                                 GTraverseFlags    flags,
                                 gpointer          data);

/* convenience macros */
#define g_node_append(parent, node)                             \
     g_node_insert_before ((parent), NULL, (node))
#define g_node_insert_data(parent, position, data)              \
     g_node_insert ((parent), (position), g_node_new (data))
#define g_node_insert_data_before(parent, sibling, data)        \
     g_node_insert_before ((parent), (sibling), g_node_new (data))
#define g_node_prepend_data(parent, data)                       \
     g_node_prepend ((parent), g_node_new (data))
#define g_node_append_data(parent, data)                        \
     g_node_insert_before ((parent), NULL, g_node_new (data))

/* traversal function, assumes that `node' is root
 * (only traverses `node' and its subtree).
 * this function is just a high level interface to
 * low level traversal functions, optimized for speed.
 */
void     g_node_traverse        (GNode            *root,
                                 GTraverseType     order,
                                 GTraverseFlags    flags,
                                 gint              max_depth,
                                 GNodeTraverseFunc func,
                                 gpointer          data);

/* return the maximum tree height starting with `node', this is an expensive
 * operation, since we need to visit all nodes. this could be shortened by
 * adding `guint height' to struct _GNode, but then again, this is not very
 * often needed, and would make g_node_insert() more time consuming.
 */
guint    g_node_max_height       (GNode *root);

void     g_node_children_foreach (GNode           *node,
                                  GTraverseFlags   flags,
                                  GNodeForeachFunc func,
                                  gpointer         data);
void     g_node_reverse_children (GNode           *node);
guint    g_node_n_children       (GNode           *node);
GNode*   g_node_nth_child        (GNode           *node,
                                  guint            n);
GNode*   g_node_last_child       (GNode           *node);
GNode*   g_node_find_child       (GNode           *node,
                                  GTraverseFlags   flags,
                                  gpointer         data);
gint     g_node_child_position   (GNode           *node,
                                  GNode           *child);
gint     g_node_child_index      (GNode           *node,
                                  gpointer         data);

GNode*   g_node_first_sibling    (GNode           *node);
GNode*   g_node_last_sibling     (GNode           *node);

#define  g_node_prev_sibling(node)      ((node) ? \
                                         ((GNode*) (node))->prev : NULL)
#define  g_node_next_sibling(node)      ((node) ? \
                                         ((GNode*) (node))->next : NULL)
#define  g_node_first_child(node)       ((node) ? \
                                         ((GNode*) (node))->children : NULL)


/* Callback maintenance functions
 */
#define G_HOOK_FLAG_USER_SHIFT  (4)
typedef enum
{
  G_HOOK_FLAG_ACTIVE    = 1 << 0,
  G_HOOK_FLAG_IN_CALL   = 1 << 1,
  G_HOOK_FLAG_MASK      = 0x0f
} GHookFlagMask;

#define G_HOOK_DEFERRED_DESTROY ((GHookFreeFunc) 0x01)

struct _GHookList
{
  guint          seq_id;
  guint          hook_size;
  guint          is_setup : 1;
  GHook         *hooks;
  GMemChunk     *hook_memchunk;
  GHookFreeFunc  hook_free; /* virtual function */
  GHookFreeFunc  hook_destroy; /* virtual function */
};

struct _GHook
{
  gpointer       data;
  GHook         *next;
  GHook         *prev;
  guint          ref_count;
  guint          hook_id;
  guint          flags;
  gpointer       func;
  GDestroyNotify destroy;
};

#define G_HOOK_ACTIVE(hook)             ((((GHook*) hook)->flags & \
                                          G_HOOK_FLAG_ACTIVE) != 0)
#define G_HOOK_IN_CALL(hook)            ((((GHook*) hook)->flags & \
                                          G_HOOK_FLAG_IN_CALL) != 0)
#define G_HOOK_IS_VALID(hook)           (((GHook*) hook)->hook_id != 0 && \
                                         G_HOOK_ACTIVE (hook))
#define G_HOOK_IS_UNLINKED(hook)        (((GHook*) hook)->next == NULL && \
                                         ((GHook*) hook)->prev == NULL && \
                                         ((GHook*) hook)->hook_id == 0 && \
                                         ((GHook*) hook)->ref_count == 0)

void     g_hook_list_init               (GHookList              *hook_list,
                                         guint                   hook_size);
void     g_hook_list_clear              (GHookList              *hook_list);
GHook*   g_hook_alloc                   (GHookList              *hook_list);
void     g_hook_free                    (GHookList              *hook_list,
                                         GHook                  *hook);
void     g_hook_ref                     (GHookList              *hook_list,
                                         GHook                  *hook);
void     g_hook_unref                   (GHookList              *hook_list,
                                         GHook                  *hook);
gboolean g_hook_destroy                 (GHookList              *hook_list,
                                         guint                   hook_id);
void     g_hook_destroy_link            (GHookList              *hook_list,
                                         GHook                  *hook);
void     g_hook_prepend                 (GHookList              *hook_list,
                                         GHook                  *hook);
void     g_hook_insert_before           (GHookList              *hook_list,
                                         GHook                  *sibling,
                                         GHook                  *hook);
void     g_hook_insert_sorted           (GHookList              *hook_list,
                                         GHook                  *hook,
                                         GHookCompareFunc        func);
GHook*   g_hook_get                     (GHookList              *hook_list,
                                         guint                   hook_id);
GHook*   g_hook_find                    (GHookList              *hook_list,
                                         gboolean                need_valids,
                                         GHookFindFunc           func,
                                         gpointer                data);
GHook*   g_hook_find_data               (GHookList              *hook_list,
                                         gboolean                need_valids,
                                         gpointer                data);
GHook*   g_hook_find_func               (GHookList              *hook_list,
                                         gboolean                need_valids,
                                         gpointer                func);
GHook*   g_hook_find_func_data          (GHookList              *hook_list,
                                         gboolean                need_valids,
                                         gpointer                func,
                                         gpointer                data);
/* return the first valid hook, and increment its reference count */
GHook*   g_hook_first_valid             (GHookList              *hook_list,
                                         gboolean                may_be_in_call);
/* return the next valid hook with incremented reference count, and
 * decrement the reference count of the original hook
 */
GHook*   g_hook_next_valid              (GHookList              *hook_list,
                                         GHook                  *hook,
                                         gboolean                may_be_in_call);

/* GHookCompareFunc implementation to insert hooks sorted by their id */
gint     g_hook_compare_ids             (GHook                  *new_hook,
                                         GHook                  *sibling);

/* convenience macros */
#define  g_hook_append( hook_list, hook )  \
     g_hook_insert_before ((hook_list), NULL, (hook))

/* invoke all valid hooks with the (*GHookFunc) signature.
 */
void     g_hook_list_invoke             (GHookList              *hook_list,
                                         gboolean                may_recurse);
/* invoke all valid hooks with the (*GHookCheckFunc) signature,
 * and destroy the hook if FALSE is returned.
 */
void     g_hook_list_invoke_check       (GHookList              *hook_list,
                                         gboolean                may_recurse);
/* invoke a marshaller on all valid hooks.
 */
void     g_hook_list_marshal            (GHookList              *hook_list,
                                         gboolean                may_recurse,
                                         GHookMarshaller         marshaller,
                                         gpointer                data);
void     g_hook_list_marshal_check      (GHookList              *hook_list,
                                         gboolean                may_recurse,
                                         GHookCheckMarshaller    marshaller,
                                         gpointer                data);


/* Fatal error handlers.
 * g_on_error_query() will prompt the user to either
 * [E]xit, [H]alt, [P]roceed or show [S]tack trace.
 * g_on_error_stack_trace() invokes gdb, which attaches to the current
 * process and shows a stack trace.
 * These function may cause different actions on non-unix platforms.
 * The prg_name arg is required by gdb to find the executable, if it is
 * passed as NULL, g_on_error_query() will try g_get_prgname().
 */
void g_on_error_query (const gchar *prg_name);
void g_on_error_stack_trace (const gchar *prg_name);


/* Logging mechanism
 */
extern          const gchar             *g_log_domain_glib;
guint           g_log_set_handler       (const gchar    *log_domain,
                                         GLogLevelFlags  log_levels,
                                         GLogFunc        log_func,
                                         gpointer        user_data);
void            g_log_remove_handler    (const gchar    *log_domain,
                                         guint           handler_id);
void            g_log_default_handler   (const gchar    *log_domain,
                                         GLogLevelFlags  log_level,
                                         const gchar    *message,
                                         gpointer        unused_data);
void            g_log                   (const gchar    *log_domain,
                                         GLogLevelFlags  log_level,
                                         const gchar    *format,
                                         ...) G_GNUC_PRINTF (3, 4);
void            g_logv                  (const gchar    *log_domain,
                                         GLogLevelFlags  log_level,
                                         const gchar    *format,
                                         va_list         args);
GLogLevelFlags  g_log_set_fatal_mask    (const gchar    *log_domain,
                                         GLogLevelFlags  fatal_mask);
GLogLevelFlags  g_log_set_always_fatal  (GLogLevelFlags  fatal_mask);
#ifndef G_LOG_DOMAIN
#define G_LOG_DOMAIN    ((gchar*) 0)
#endif  /* G_LOG_DOMAIN */
#if defined (__STDC_VERSION__) && __STDC_VERSION__ >= 199901L
#define g_error(...)    g_log (G_LOG_DOMAIN,         \
                               G_LOG_LEVEL_ERROR,    \
                               __VA_ARGS__)
#define g_message(...)  g_log (G_LOG_DOMAIN,         \
                               G_LOG_LEVEL_MESSAGE,  \
                               __VA_ARGS__)
#define g_critical(...) g_log (G_LOG_DOMAIN,         \
                               G_LOG_LEVEL_CRITICAL, \
                               __VA_ARGS__)
#define g_warning(...)  g_log (G_LOG_DOMAIN,         \
                               G_LOG_LEVEL_WARNING,  \
                               __VA_ARGS__)
#elif defined (__GNUC__)
#define g_error(format...)      g_log (G_LOG_DOMAIN,         \
                                       G_LOG_LEVEL_ERROR,    \
                                       format)
#define g_message(format...)    g_log (G_LOG_DOMAIN,         \
                                       G_LOG_LEVEL_MESSAGE,  \
                                       format)
#define g_critical(format...)   g_log (G_LOG_DOMAIN,         \
                                       G_LOG_LEVEL_CRITICAL, \
                                       format)
#define g_warning(format...)    g_log (G_LOG_DOMAIN,         \
                                       G_LOG_LEVEL_WARNING,  \
                                       format)
#else   /* !__GNUC__ */
static void
g_error (const gchar *format,
         ...)
{
  va_list args;
  va_start (args, format);
  g_logv (G_LOG_DOMAIN, G_LOG_LEVEL_ERROR, format, args);
  va_end (args);
}
static void
g_message (const gchar *format,
           ...)
{
  va_list args;
  va_start (args, format);
  g_logv (G_LOG_DOMAIN, G_LOG_LEVEL_MESSAGE, format, args);
  va_end (args);
}
static void
g_warning (const gchar *format,
           ...)
{
  va_list args;
  va_start (args, format);
  g_logv (G_LOG_DOMAIN, G_LOG_LEVEL_WARNING, format, args);
  va_end (args);
}
#endif  /* !__GNUC__ */

typedef void    (*GPrintFunc)           (const gchar    *string);
void            g_print                 (const gchar    *format,
                                         ...) G_GNUC_PRINTF (1, 2);
GPrintFunc      g_set_print_handler     (GPrintFunc      func);
void            g_printerr              (const gchar    *format,
                                         ...) G_GNUC_PRINTF (1, 2);
GPrintFunc      g_set_printerr_handler  (GPrintFunc      func);

/* deprecated compatibility functions, use g_log_set_handler() instead */
typedef void            (*GErrorFunc)           (const gchar *str);
typedef void            (*GWarningFunc)         (const gchar *str);
GErrorFunc   g_set_error_handler   (GErrorFunc   func);
GWarningFunc g_set_warning_handler (GWarningFunc func);
GPrintFunc   g_set_message_handler (GPrintFunc func);


/* Memory allocation and debugging
 */
#ifdef USE_DMALLOC

#define g_malloc(size)       ((gpointer) MALLOC (size))
#define g_malloc0(size)      ((gpointer) CALLOC (char, size))
#define g_realloc(mem,size)  ((gpointer) REALLOC (mem, char, size))
#define g_free(mem)          FREE (mem)

#else /* !USE_DMALLOC */

gpointer g_malloc      (gulong    size);
gpointer g_malloc0     (gulong    size);
gpointer g_realloc     (gpointer  mem,
                        gulong    size);
void     g_free        (gpointer  mem);

#endif /* !USE_DMALLOC */

void     g_mem_profile (void);
void     g_mem_check   (gpointer  mem);

/* Generic allocators
 */
GAllocator* g_allocator_new   (const gchar  *name,
                               guint         n_preallocs);
void        g_allocator_free  (GAllocator   *allocator);

#define G_ALLOCATOR_LIST        (1)
#define G_ALLOCATOR_SLIST       (2)
#define G_ALLOCATOR_NODE        (3)


/* "g_mem_chunk_new" creates a new memory chunk.
 * Memory chunks are used to allocate pieces of memory which are
 *  always the same size. Lists are a good example of such a data type.
 * The memory chunk allocates and frees blocks of memory as needed.
 *  Just be sure to call "g_mem_chunk_free" and not "g_free" on data
 *  allocated in a mem chunk. ("g_free" will most likely cause a seg
 *  fault...somewhere).
 *
 * Oh yeah, GMemChunk is an opaque data type. (You don't really
 *  want to know what's going on inside do you?)
 */

/* ALLOC_ONLY MemChunk's can only allocate memory. The free operation
 *  is interpreted as a no op. ALLOC_ONLY MemChunk's save 4 bytes per
 *  atom. (They are also useful for lists which use MemChunk to allocate
 *  memory but are also part of the MemChunk implementation).
 * ALLOC_AND_FREE MemChunk's can allocate and free memory.
 */

#define G_ALLOC_ONLY      1
#define G_ALLOC_AND_FREE  2

GMemChunk* g_mem_chunk_new     (gchar     *name,
                                gint       atom_size,
                                gulong     area_size,
                                gint       type);
void       g_mem_chunk_destroy (GMemChunk *mem_chunk);
gpointer   g_mem_chunk_alloc   (GMemChunk *mem_chunk);
gpointer   g_mem_chunk_alloc0  (GMemChunk *mem_chunk);
void       g_mem_chunk_free    (GMemChunk *mem_chunk,
                                gpointer   mem);
void       g_mem_chunk_clean   (GMemChunk *mem_chunk);
void       g_mem_chunk_reset   (GMemChunk *mem_chunk);
void       g_mem_chunk_print   (GMemChunk *mem_chunk);
void       g_mem_chunk_info    (void);

/* Ah yes...we have a "g_blow_chunks" function.
 * "g_blow_chunks" simply compresses all the chunks. This operation
 *  consists of freeing every memory area that should be freed (but
 *  which we haven't gotten around to doing yet). And, no,
 *  "g_blow_chunks" doesn't follow the naming scheme, but it is a
 *  much better name than "g_mem_chunk_clean_all" or something
 *  similar.
 */
void g_blow_chunks (void);


/* Timer
 */
GTimer* g_timer_new     (void);
void    g_timer_destroy (GTimer  *timer);
void    g_timer_start   (GTimer  *timer);
void    g_timer_stop    (GTimer  *timer);
void    g_timer_reset   (GTimer  *timer);
gdouble g_timer_elapsed (GTimer  *timer,
                         gulong  *microseconds);


/* String utility functions that modify a string argument or
 * return a constant string that must not be freed.
 */
#define  G_STR_DELIMITERS       "_-|> <."
gchar*   g_strdelimit           (gchar       *string,
                                 const gchar *delimiters,
                                 gchar        new_delimiter);
gdouble  g_strtod               (const gchar *nptr,
                                 gchar      **endptr);
gchar*   g_strerror             (gint         errnum);
gchar*   g_strsignal            (gint         signum);
gint     g_strcasecmp           (const gchar *s1,
                                 const gchar *s2);
gint     g_strncasecmp          (const gchar *s1,
                                 const gchar *s2,
                                 guint        n);
void     g_strdown              (gchar       *string);
void     g_strup                (gchar       *string);
/* Case conversion and comparison of ASCII letters only, whatever the
 * locale. For protocol keywords, file name extensions and the like.
 */
gchar    g_ascii_tolower        (gchar        c);
gchar    g_ascii_toupper        (gchar        c);
gint     g_ascii_strcasecmp     (const gchar *s1,
                                 const gchar *s2);
gint     g_ascii_strncasecmp    (const gchar *s1,
                                 const gchar *s2,
                                 gsize        n);
void     g_strreverse           (gchar       *string);
/* removes leading spaces */
gchar*   g_strchug              (gchar        *string);
/* removes trailing spaces */
gchar*  g_strchomp              (gchar        *string);
/* removes leading & trailing spaces */
#define g_strstrip( string )    g_strchomp (g_strchug (string))

/* String utility functions that return a newly allocated string which
 * ought to be freed from the caller at some point.
 */
gchar*   g_strdup               (const gchar *str);
gchar*   g_strdup_printf        (const gchar *format,
                                 ...) G_GNUC_PRINTF (1, 2);
gchar*   g_strdup_vprintf       (const gchar *format,
                                 va_list      args);
gchar*   g_strndup              (const gchar *str,
                                 guint        n);
gchar*   g_strnfill             (guint        length,
                                 gchar        fill_char);
gchar*   g_strconcat            (const gchar *string1,
                                 ...); /* NULL terminated */
gchar*   g_strjoin              (const gchar  *separator,
                                 ...); /* NULL terminated */
gchar*   g_strescape            (gchar        *string);
gpointer g_memdup               (gconstpointer mem,
                                 guint         byte_size);

/* NULL terminated string arrays.
 * g_strsplit() splits up string into max_tokens tokens at delim and
 * returns a newly allocated string array.
 * g_strjoinv() concatenates all of str_array's strings, sliding in an
 * optional separator, the returned string is newly allocated.
 * g_strfreev() frees the array itself and all of its strings.
 */
gchar**  g_strsplit             (const gchar  *string,
                                 const gchar  *delimiter,
                                 gint          max_tokens);
gchar*   g_strjoinv             (const gchar  *separator,
                                 gchar       **str_array);
void     g_strfreev             (gchar       **str_array);



/* calculate a string size, guarranteed to fit format + args.
 */
guint   g_printf_string_upper_bound (const gchar* format,
                                     va_list      args);


/* Retrive static string info
 */
gchar*  g_get_user_name         (void);
gchar*  g_get_real_name         (void);
gchar*  g_get_home_dir          (void);
gchar*  g_get_tmp_dir           (void);
gchar*  g_get_prgname           (void);
void    g_set_prgname           (const gchar *prgname);


/* Miscellaneous utility functions
 */
guint   g_parse_debug_string    (const gchar *string,
                                 GDebugKey   *keys,
                                 guint        nkeys);
gint    g_snprintf              (gchar       *string,
                                 gulong       n,
                                 gchar const *format,
                                 ...) G_GNUC_PRINTF (3, 4);
gint    g_vsnprintf             (gchar       *string,
                                 gulong       n,
                                 gchar const *format,
                                 va_list      args);
gchar*  g_basename              (const gchar *file_name);
/* Check if a file name is an absolute path */
gboolean g_path_is_absolute     (const gchar *file_name);
/* In case of absolute paths, skip the root part */
gchar*  g_path_skip_root        (gchar       *file_name);

/* strings are newly allocated with g_malloc() */
gchar*  g_dirname               (const gchar *file_name);
gchar*  g_get_current_dir       (void);

/* return the environment string for the variable. The returned memory
 * must not be freed. */
gchar*  g_getenv                (const gchar *variable);


/* we use a GLib function as a replacement for ATEXIT, so
 * the programmer is not required to check the return value
 * (if there is any in the implementation) and doesn't encounter
 * missing include files.
 */
void    g_atexit                (GVoidFunc    func);


/* Bit tests
 */
G_INLINE_FUNC gint      g_bit_nth_lsf (guint32 mask,
                                       gint    nth_bit);
#ifdef  G_CAN_INLINE
G_INLINE_FUNC gint
g_bit_nth_lsf (guint32 mask,
               gint    nth_bit)
{
  do
    {
      nth_bit++;
      if (mask & ((guint32) 1 << nth_bit))
        return nth_bit;
    }
  while (nth_bit < 32);
  return -1;
}
#endif  /* G_CAN_INLINE */

G_INLINE_FUNC gint      g_bit_nth_msf (guint32 mask,
                                       gint    nth_bit);
#ifdef G_CAN_INLINE
G_INLINE_FUNC gint
g_bit_nth_msf (guint32 mask,
               gint    nth_bit)
{
  if (nth_bit < 0)
    nth_bit = 32;
  do
    {
      nth_bit--;
      if (mask & ((guint32) 1 << nth_bit))
        return nth_bit;
    }
  while (nth_bit > 0);
  return -1;
}
#endif  /* G_CAN_INLINE */

G_INLINE_FUNC guint     g_bit_storage (guint number);
#ifdef G_CAN_INLINE
G_INLINE_FUNC guint
g_bit_storage (guint number)
{
  register guint n_bits = 0;

  do
    {
      n_bits++;
      number >>= 1;
    }
  while (number);
  return n_bits;
}
#endif  /* G_CAN_INLINE */

/* String Chunks
 */
GStringChunk* g_string_chunk_new           (gint size);
void          g_string_chunk_free          (GStringChunk *chunk);
gchar*        g_string_chunk_insert        (GStringChunk *chunk,
                                            const gchar  *string);
gchar*        g_string_chunk_insert_const  (GStringChunk *chunk,
                                            const gchar  *string);


/* Strings
 */
GString* g_string_new       (const gchar *init);
GString* g_string_sized_new (guint        dfl_size);
/* Frees the GString, and its text too unless free_segment is FALSE:
 * then the text is returned, the caller's to g_free(). Otherwise NULL.
 * (GLib 1.2 returned nothing; this is GLib 2's.)
 */
gchar*   g_string_free      (GString     *string,
                             gint         free_segment);
GString* g_string_assign    (GString     *lval,
                             const gchar *rval);
GString* g_string_truncate  (GString     *string,
                             gint         len);
GString* g_string_append    (GString     *string,
                             const gchar *val);
GString* g_string_append_c  (GString     *string,
                             gchar        c);
GString* g_string_prepend   (GString     *string,
                             const gchar *val);
GString* g_string_prepend_c (GString     *string,
                             gchar        c);
GString* g_string_insert    (GString     *string,
                             gint         pos,
                             const gchar *val);
GString* g_string_insert_c  (GString     *string,
                             gint         pos,
                             gchar        c);
GString* g_string_erase     (GString     *string,
                             gint         pos,
                             gint         len);
GString* g_string_down      (GString     *string);
GString* g_string_up        (GString     *string);
void     g_string_sprintf   (GString     *string,
                             const gchar *format,
                             ...) G_GNUC_PRINTF (2, 3);
void     g_string_sprintfa  (GString     *string,
                             const gchar *format,
                             ...) G_GNUC_PRINTF (2, 3);


/* Resizable arrays, remove fills any cleared spot and shortens the
 * array, while preserving the order. remove_fast will distort the
 * order by moving the last element to the position of the removed
 */

#define g_array_append_val(a,v)   g_array_append_vals (a, &(v), 1)
#define g_array_prepend_val(a,v)  g_array_prepend_vals (a, &(v), 1)
#define g_array_insert_val(a,i,v) g_array_insert_vals (a, i, &(v), 1)
#define g_array_index(a,t,i)      (((t*) (a)->data) [(i)])

GArray* g_array_new               (gboolean         zero_terminated,
                                   gboolean         clear,
                                   guint            element_size);
void    g_array_free              (GArray          *array,
                                   gboolean         free_segment);
GArray* g_array_append_vals       (GArray          *array,
                                   gconstpointer    data,
                                   guint            len);
GArray* g_array_prepend_vals      (GArray          *array,
                                   gconstpointer    data,
                                   guint            len);
GArray* g_array_insert_vals       (GArray          *array,
                                   guint            index,
                                   gconstpointer    data,
                                   guint            len);
GArray* g_array_set_size          (GArray          *array,
                                   guint            length);
GArray* g_array_remove_index      (GArray          *array,
                                   guint            index);
GArray* g_array_remove_index_fast (GArray          *array,
                                   guint            index);

/* Resizable pointer array. This interface is much less complicated
 * than the above. Add appends appends a pointer. Remove fills any
 * cleared spot and shortens the array. remove_fast will again distort
 * order.
 */
#define     g_ptr_array_index(array,index) (array->pdata)[index]
GPtrArray*  g_ptr_array_new                (void);
void        g_ptr_array_free               (GPtrArray   *array,
                                            gboolean     free_seg);
void        g_ptr_array_set_size           (GPtrArray   *array,
                                            gint         length);
gpointer    g_ptr_array_remove_index       (GPtrArray   *array,
                                            guint        index);
gpointer    g_ptr_array_remove_index_fast  (GPtrArray   *array,
                                            guint        index);
gboolean    g_ptr_array_remove             (GPtrArray   *array,
                                            gpointer     data);
gboolean    g_ptr_array_remove_fast        (GPtrArray   *array,
                                            gpointer     data);
void        g_ptr_array_add                (GPtrArray   *array,
                                            gpointer     data);

/* Byte arrays, an array of guint8. Implemented as a GArray,
 * but type-safe.
 */

GByteArray* g_byte_array_new               (void);
void        g_byte_array_free              (GByteArray   *array,
                                            gboolean      free_segment);
GByteArray* g_byte_array_append            (GByteArray   *array,
                                            const guint8 *data,
                                            guint         len);
GByteArray* g_byte_array_prepend           (GByteArray   *array,
                                            const guint8 *data,
                                            guint         len);
GByteArray* g_byte_array_set_size          (GByteArray   *array,
                                            guint         length);
GByteArray* g_byte_array_remove_index      (GByteArray   *array,
                                            guint         index);
GByteArray* g_byte_array_remove_index_fast (GByteArray   *array,
                                            guint         index);


/* Hash Functions
 */
gint  g_str_equal (gconstpointer   v,
                   gconstpointer   v2);
guint g_str_hash  (gconstpointer   v);

gint  g_int_equal (gconstpointer   v,
                   gconstpointer   v2);
guint g_int_hash  (gconstpointer   v);

/* This "hash" function will just return the key's adress as an
 * unsigned integer. Useful for hashing on plain adresses or
 * simple integer values.
 * passing NULL into g_hash_table_new() as GHashFunc has the
 * same effect as passing g_direct_hash().
 */
guint g_direct_hash  (gconstpointer v);
gint  g_direct_equal (gconstpointer v,
                      gconstpointer v2);


/* Quarks (string<->id association)
 */
GQuark    g_quark_try_string            (const gchar    *string);
GQuark    g_quark_from_static_string    (const gchar    *string);
GQuark    g_quark_from_string           (const gchar    *string);
gchar*    g_quark_to_string             (GQuark          quark);


/* Keyed Data List
 * NOTE: these functions are scheduled for a rename in GLib 1.3
 */
void      g_datalist_init                (GData          **datalist);
void      g_datalist_clear               (GData          **datalist);
gpointer  g_datalist_id_get_data         (GData          **datalist,
                                          GQuark           key_id);
void      g_datalist_id_set_data_full    (GData          **datalist,
                                          GQuark           key_id,
                                          gpointer         data,
                                          GDestroyNotify   destroy_func);
void      g_datalist_id_remove_no_notify (GData          **datalist,
                                          GQuark           key_id);
void      g_datalist_foreach             (GData          **datalist,
                                          GDataForeachFunc func,
                                          gpointer         user_data);
#define   g_datalist_id_set_data(dl, q, d)      \
     g_datalist_id_set_data_full ((dl), (q), (d), NULL)
#define   g_datalist_id_remove_data(dl, q)      \
     g_datalist_id_set_data ((dl), (q), NULL)
#define   g_datalist_get_data(dl, k)            \
     (g_datalist_id_get_data ((dl), g_quark_try_string (k)))
#define   g_datalist_set_data_full(dl, k, d, f) \
     g_datalist_id_set_data_full ((dl), g_quark_from_string (k), (d), (f))
#define   g_datalist_remove_no_notify(dl, k)    \
     g_datalist_id_remove_no_notify ((dl), g_quark_try_string (k))
#define   g_datalist_set_data(dl, k, d)         \
     g_datalist_set_data_full ((dl), (k), (d), NULL)
#define   g_datalist_remove_data(dl, k)         \
     g_datalist_id_set_data ((dl), g_quark_try_string (k), NULL)


/* Location Associated Keyed Data
 * NOTE: these functions are scheduled for a rename in GLib 1.3
 */
void      g_dataset_destroy             (gconstpointer    dataset_location);
gpointer  g_dataset_id_get_data         (gconstpointer    dataset_location,
                                         GQuark           key_id);
void      g_dataset_id_set_data_full    (gconstpointer    dataset_location,
                                         GQuark           key_id,
                                         gpointer         data,
                                         GDestroyNotify   destroy_func);
void      g_dataset_id_remove_no_notify (gconstpointer    dataset_location,
                                         GQuark           key_id);
void      g_dataset_foreach             (gconstpointer    dataset_location,
                                         GDataForeachFunc func,
                                         gpointer         user_data);
#define   g_dataset_id_set_data(l, k, d)        \
     g_dataset_id_set_data_full ((l), (k), (d), NULL)
#define   g_dataset_id_remove_data(l, k)        \
     g_dataset_id_set_data ((l), (k), NULL)
#define   g_dataset_get_data(l, k)              \
     (g_dataset_id_get_data ((l), g_quark_try_string (k)))
#define   g_dataset_set_data_full(l, k, d, f)   \
     g_dataset_id_set_data_full ((l), g_quark_from_string (k), (d), (f))
#define   g_dataset_remove_no_notify(l, k)      \
     g_dataset_id_remove_no_notify ((l), g_quark_try_string (k))
#define   g_dataset_set_data(l, k, d)           \
     g_dataset_set_data_full ((l), (k), (d), NULL)
#define   g_dataset_remove_data(l, k)           \
     g_dataset_id_set_data ((l), g_quark_try_string (k), NULL)


/* GScanner: Flexible lexical scanner for general purpose.
 */

/* Character sets */
#define G_CSET_A_2_Z    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define G_CSET_a_2_z    "abcdefghijklmnopqrstuvwxyz"
#define G_CSET_LATINC   "\300\301\302\303\304\305\306"\
                        "\307\310\311\312\313\314\315\316\317\320"\
                        "\321\322\323\324\325\326"\
                        "\330\331\332\333\334\335\336"
#define G_CSET_LATINS   "\337\340\341\342\343\344\345\346"\
                        "\347\350\351\352\353\354\355\356\357\360"\
                        "\361\362\363\364\365\366"\
                        "\370\371\372\373\374\375\376\377"

/* Error types */
typedef enum
{
  G_ERR_UNKNOWN,
  G_ERR_UNEXP_EOF,
  G_ERR_UNEXP_EOF_IN_STRING,
  G_ERR_UNEXP_EOF_IN_COMMENT,
  G_ERR_NON_DIGIT_IN_CONST,
  G_ERR_DIGIT_RADIX,
  G_ERR_FLOAT_RADIX,
  G_ERR_FLOAT_MALFORMED
} GErrorType;

/* Token types */
typedef enum
{
  G_TOKEN_EOF                   =   0,

  G_TOKEN_LEFT_PAREN            = '(',
  G_TOKEN_RIGHT_PAREN           = ')',
  G_TOKEN_LEFT_CURLY            = '{',
  G_TOKEN_RIGHT_CURLY           = '}',
  G_TOKEN_LEFT_BRACE            = '[',
  G_TOKEN_RIGHT_BRACE           = ']',
  G_TOKEN_EQUAL_SIGN            = '=',
  G_TOKEN_COMMA                 = ',',

  G_TOKEN_NONE                  = 256,

  G_TOKEN_ERROR,

  G_TOKEN_CHAR,
  G_TOKEN_BINARY,
  G_TOKEN_OCTAL,
  G_TOKEN_INT,
  G_TOKEN_HEX,
  G_TOKEN_FLOAT,
  G_TOKEN_STRING,

  G_TOKEN_SYMBOL,
  G_TOKEN_IDENTIFIER,
  G_TOKEN_IDENTIFIER_NULL,

  G_TOKEN_COMMENT_SINGLE,
  G_TOKEN_COMMENT_MULTI,
  G_TOKEN_LAST
} GTokenType;

union   _GTokenValue
{
  gpointer      v_symbol;
  gchar         *v_identifier;
  gulong        v_binary;
  gulong        v_octal;
  gulong        v_int;
  gdouble       v_float;
  gulong        v_hex;
  gchar         *v_string;
  gchar         *v_comment;
  guchar        v_char;
  guint         v_error;
};

struct  _GScannerConfig
{
  /* Character sets
   */
  gchar         *cset_skip_characters;          /* default: " \t\n" */
  gchar         *cset_identifier_first;
  gchar         *cset_identifier_nth;
  gchar         *cpair_comment_single;          /* default: "#\n" */

  /* Should symbol lookup work case sensitive?
   */
  guint         case_sensitive : 1;

  /* Boolean values to be adjusted "on the fly"
   * to configure scanning behaviour.
   */
  guint         skip_comment_multi : 1;         /* C like comment */
  guint         skip_comment_single : 1;        /* single line comment */
  guint         scan_comment_multi : 1;         /* scan multi line comments? */
  guint         scan_identifier : 1;
  guint         scan_identifier_1char : 1;
  guint         scan_identifier_NULL : 1;
  guint         scan_symbols : 1;
  guint         scan_binary : 1;
  guint         scan_octal : 1;
  guint         scan_float : 1;
  guint         scan_hex : 1;                   /* `0x0ff0' */
  guint         scan_hex_dollar : 1;            /* `$0ff0' */
  guint         scan_string_sq : 1;             /* string: 'anything' */
  guint         scan_string_dq : 1;             /* string: "\\-escapes!\n" */
  guint         numbers_2_int : 1;              /* bin, octal, hex => int */
  guint         int_2_float : 1;                /* int => G_TOKEN_FLOAT? */
  guint         identifier_2_string : 1;
  guint         char_2_token : 1;               /* return G_TOKEN_CHAR? */
  guint         symbol_2_token : 1;
  guint         scope_0_fallback : 1;           /* try scope 0 on lookups? */
};

struct  _GScanner
{
  /* unused fields */
  gpointer              user_data;
  guint                 max_parse_errors;

  /* g_scanner_error() increments this field */
  guint                 parse_errors;

  /* name of input stream, featured by the default message handler */
  const gchar           *input_name;

  /* data pointer for derived structures */
  gpointer              derived_data;

  /* link into the scanner configuration */
  GScannerConfig        *config;

  /* fields filled in after g_scanner_get_next_token() */
  GTokenType            token;
  GTokenValue           value;
  guint                 line;
  guint                 position;

  /* fields filled in after g_scanner_peek_next_token() */
  GTokenType            next_token;
  GTokenValue           next_value;
  guint                 next_line;
  guint                 next_position;

  /* to be considered private */
  GHashTable            *symbol_table;
  gint                  input_fd;
  const gchar           *text;
  const gchar           *text_end;
  gchar                 *buffer;
  guint                 scope_id;

  /* handler function for _warn and _error */
  GScannerMsgFunc       msg_handler;
};

GScanner*       g_scanner_new                   (GScannerConfig *config_templ);
void            g_scanner_destroy               (GScanner       *scanner);
void            g_scanner_input_file            (GScanner       *scanner,
                                                 gint           input_fd);
void            g_scanner_sync_file_offset      (GScanner       *scanner);
void            g_scanner_input_text            (GScanner       *scanner,
                                                 const  gchar   *text,
                                                 guint          text_len);
GTokenType      g_scanner_get_next_token        (GScanner       *scanner);
GTokenType      g_scanner_peek_next_token       (GScanner       *scanner);
GTokenType      g_scanner_cur_token             (GScanner       *scanner);
GTokenValue     g_scanner_cur_value             (GScanner       *scanner);
guint           g_scanner_cur_line              (GScanner       *scanner);
guint           g_scanner_cur_position          (GScanner       *scanner);
gboolean        g_scanner_eof                   (GScanner       *scanner);
guint           g_scanner_set_scope             (GScanner       *scanner,
                                                 guint           scope_id);
void            g_scanner_scope_add_symbol      (GScanner       *scanner,
                                                 guint           scope_id,
                                                 const gchar    *symbol,
                                                 gpointer       value);
void            g_scanner_scope_remove_symbol   (GScanner       *scanner,
                                                 guint           scope_id,
                                                 const gchar    *symbol);
gpointer        g_scanner_scope_lookup_symbol   (GScanner       *scanner,
                                                 guint           scope_id,
                                                 const gchar    *symbol);
void            g_scanner_scope_foreach_symbol  (GScanner       *scanner,
                                                 guint           scope_id,
                                                 GHFunc          func,
                                                 gpointer        user_data);
gpointer        g_scanner_lookup_symbol         (GScanner       *scanner,
                                                 const gchar    *symbol);
void            g_scanner_freeze_symbol_table   (GScanner       *scanner);
void            g_scanner_thaw_symbol_table     (GScanner       *scanner);
void            g_scanner_unexp_token           (GScanner       *scanner,
                                                 GTokenType     expected_token,
                                                 const gchar    *identifier_spec,
                                                 const gchar    *symbol_spec,
                                                 const gchar    *symbol_name,
                                                 const gchar    *message,
                                                 gint            is_error);
void            g_scanner_error                 (GScanner       *scanner,
                                                 const gchar    *format,
                                                 ...) G_GNUC_PRINTF (2,3);
void            g_scanner_warn                  (GScanner       *scanner,
                                                 const gchar    *format,
                                                 ...) G_GNUC_PRINTF (2,3);
gint            g_scanner_stat_mode             (const gchar    *filename);
/* keep downward source compatibility */
#define         g_scanner_add_symbol( scanner, symbol, value )  G_STMT_START { \
  g_scanner_scope_add_symbol ((scanner), 0, (symbol), (value)); \
} G_STMT_END
#define         g_scanner_remove_symbol( scanner, symbol )      G_STMT_START { \
  g_scanner_scope_remove_symbol ((scanner), 0, (symbol)); \
} G_STMT_END
#define         g_scanner_foreach_symbol( scanner, func, data ) G_STMT_START { \
  g_scanner_scope_foreach_symbol ((scanner), 0, (func), (data)); \
} G_STMT_END


/* GCompletion
 */

struct _GCompletion
{
  GList* items;
  GCompletionFunc func;

  gchar* prefix;
  GList* cache;
};

GCompletion* g_completion_new          (GCompletionFunc func);
void         g_completion_add_items    (GCompletion*    cmp,
                                        GList*          items);
void         g_completion_remove_items (GCompletion*    cmp,
                                        GList*          items);
void         g_completion_clear_items  (GCompletion*    cmp);
GList*       g_completion_complete     (GCompletion*    cmp,
                                        gchar*          prefix,
                                        gchar**         new_prefix);
void         g_completion_free         (GCompletion*    cmp);


/* GDate
 *
 * Date calculations (not time for now, to be resolved). These are a
 * mutant combination of Steffen Beyer's DateCalc routines
 * (http://www.perl.com/CPAN/authors/id/STBEY/) and Jon Trowbridge's
 * date routines (written for in-house software). Written by Havoc
 * Pennington <hp@pobox.com>
 */

typedef guint16 GDateYear;
typedef guint8  GDateDay;   /* day of the month */
typedef struct _GDate GDate;
/* make struct tm known without having to include time.h */
struct tm;

/* enum used to specify order of appearance in parsed date strings */
typedef enum
{
  G_DATE_DAY   = 0,
  G_DATE_MONTH = 1,
  G_DATE_YEAR  = 2
} GDateDMY;

/* actual week and month values */
typedef enum
{
  G_DATE_BAD_WEEKDAY  = 0,
  G_DATE_MONDAY       = 1,
  G_DATE_TUESDAY      = 2,
  G_DATE_WEDNESDAY    = 3,
  G_DATE_THURSDAY     = 4,
  G_DATE_FRIDAY       = 5,
  G_DATE_SATURDAY     = 6,
  G_DATE_SUNDAY       = 7
} GDateWeekday;
typedef enum
{
  G_DATE_BAD_MONTH = 0,
  G_DATE_JANUARY   = 1,
  G_DATE_FEBRUARY  = 2,
  G_DATE_MARCH     = 3,
  G_DATE_APRIL     = 4,
  G_DATE_MAY       = 5,
  G_DATE_JUNE      = 6,
  G_DATE_JULY      = 7,
  G_DATE_AUGUST    = 8,
  G_DATE_SEPTEMBER = 9,
  G_DATE_OCTOBER   = 10,
  G_DATE_NOVEMBER  = 11,
  G_DATE_DECEMBER  = 12
} GDateMonth;

#define G_DATE_BAD_JULIAN 0U
#define G_DATE_BAD_DAY    0U
#define G_DATE_BAD_YEAR   0U

/* Note: directly manipulating structs is generally a bad idea, but
 * in this case it's an *incredibly* bad idea, because all or part
 * of this struct can be invalid at any given time. Use the functions,
 * or you will get hosed, I promise.
 */
struct _GDate
{
  guint julian_days : 32; /* julian days representation - we use a
                           *  bitfield hoping that 64 bit platforms
                           *  will pack this whole struct in one big
                           *  int
                           */

  guint julian : 1;    /* julian is valid */
  guint dmy    : 1;    /* dmy is valid */

  /* DMY representation */
  guint day    : 6;
  guint month  : 4;
  guint year   : 16;
};

/* g_date_new() returns an invalid date, you then have to _set() stuff
 * to get a usable object. You can also allocate a GDate statically,
 * then call g_date_clear() to initialize.
 */
GDate*       g_date_new                   (void);
GDate*       g_date_new_dmy               (GDateDay     day,
                                           GDateMonth   month,
                                           GDateYear    year);
GDate*       g_date_new_julian            (guint32      julian_day);
void         g_date_free                  (GDate       *date);

/* check g_date_valid() after doing an operation that might fail, like
 * _parse. Almost all g_date operations are undefined on invalid
 * dates (the exceptions are the mutators, since you need those to
 * return to validity).
 */
gboolean     g_date_valid                 (GDate       *date);
gboolean     g_date_valid_day             (GDateDay     day);
gboolean     g_date_valid_month           (GDateMonth   month);
gboolean     g_date_valid_year            (GDateYear    year);
gboolean     g_date_valid_weekday         (GDateWeekday weekday);
gboolean     g_date_valid_julian          (guint32      julian_date);
gboolean     g_date_valid_dmy             (GDateDay     day,
                                           GDateMonth   month,
                                           GDateYear    year);

GDateWeekday g_date_weekday               (GDate       *date);
GDateMonth   g_date_month                 (GDate       *date);
GDateYear    g_date_year                  (GDate       *date);
GDateDay     g_date_day                   (GDate       *date);
guint32      g_date_julian                (GDate       *date);
guint        g_date_day_of_year           (GDate       *date);

/* First monday/sunday is the start of week 1; if we haven't reached
 * that day, return 0. These are not ISO weeks of the year; that
 * routine needs to be added.
 * these functions return the number of weeks, starting on the
 * corrsponding day
 */
guint        g_date_monday_week_of_year   (GDate      *date);
guint        g_date_sunday_week_of_year   (GDate      *date);

/* If you create a static date struct you need to clear it to get it
 * in a sane state before use. You can clear a whole array at
 * once with the ndates argument.
 */
void         g_date_clear                 (GDate       *date,
                                           guint        n_dates);

/* The parse routine is meant for dates typed in by a user, so it
 * permits many formats but tries to catch common typos. If your data
 * needs to be strictly validated, it is not an appropriate function.
 */
void         g_date_set_parse             (GDate       *date,
                                           const gchar *str);
void         g_date_set_time              (GDate       *date,
                                           GTime        time);
void         g_date_set_time_t            (GDate       *date,
                                           time_t       timet);
void         g_date_set_month             (GDate       *date,
                                           GDateMonth   month);
void         g_date_set_day               (GDate       *date,
                                           GDateDay     day);
void         g_date_set_year              (GDate       *date,
                                           GDateYear    year);
void         g_date_set_dmy               (GDate       *date,
                                           GDateDay     day,
                                           GDateMonth   month,
                                           GDateYear    y);
void         g_date_set_julian            (GDate       *date,
                                           guint32      julian_date);
gboolean     g_date_is_first_of_month     (GDate       *date);
gboolean     g_date_is_last_of_month      (GDate       *date);

/* To go forward by some number of weeks just go forward weeks*7 days */
void         g_date_add_days              (GDate       *date,
                                           guint        n_days);
void         g_date_subtract_days         (GDate       *date,
                                           guint        n_days);

/* If you add/sub months while day > 28, the day might change */
void         g_date_add_months            (GDate       *date,
                                           guint        n_months);
void         g_date_subtract_months       (GDate       *date,
                                           guint        n_months);

/* If it's feb 29, changing years can move you to the 28th */
void         g_date_add_years             (GDate       *date,
                                           guint        n_years);
void         g_date_subtract_years        (GDate       *date,
                                           guint        n_years);
gboolean     g_date_is_leap_year          (GDateYear    year);
guint8       g_date_days_in_month         (GDateMonth   month,
                                           GDateYear    year);
guint8       g_date_monday_weeks_in_year  (GDateYear    year);
guint8       g_date_sunday_weeks_in_year  (GDateYear    year);

/* qsort-friendly (with a cast...) */
gint         g_date_compare               (GDate       *lhs,
                                           GDate       *rhs);
void         g_date_to_struct_tm          (GDate       *date,
                                           struct tm   *tm);

/* Just like strftime() except you can only use date-related formats.
 *   Using a time format is undefined.
 */
gsize        g_date_strftime              (gchar       *s,
                                           gsize        slen,
                                           const gchar *format,
                                           GDate       *date);


/* GRelation
 *
 * Indexed Relations. Imagine a really simple table in a
 * database. Relations are not ordered. This data type is meant for
 * maintaining a N-way mapping.
 *
 * g_relation_new() creates a relation with FIELDS fields
 *
 * g_relation_destroy() frees all resources
 * g_tuples_destroy() frees the result of g_relation_select()
 *
 * g_relation_index() indexes relation FIELD with the provided
 *   equality and hash functions. this must be done before any
 *   calls to insert are made.
 *
 * g_relation_insert() inserts a new tuple. you are expected to
 *   provide the right number of fields.
 *
 * g_relation_delete() deletes all relations with KEY in FIELD
 * g_relation_select() returns ...
 * g_relation_count() counts ...
 */

GRelation* g_relation_new     (gint         fields);
void       g_relation_destroy (GRelation   *relation);
void       g_relation_index   (GRelation   *relation,
                               gint         field,
                               GHashFunc    hash_func,
                               GCompareFunc key_compare_func);
void       g_relation_insert  (GRelation   *relation,
                               ...);
gint       g_relation_delete  (GRelation   *relation,
                               gconstpointer  key,
                               gint         field);
GTuples*   g_relation_select  (GRelation   *relation,
                               gconstpointer  key,
                               gint         field);
gint       g_relation_count   (GRelation   *relation,
                               gconstpointer  key,
                               gint         field);
gboolean   g_relation_exists  (GRelation   *relation,
                               ...);
void       g_relation_print   (GRelation   *relation);

void       g_tuples_destroy   (GTuples     *tuples);
gpointer   g_tuples_index     (GTuples     *tuples,
                               gint         index,
                               gint         field);


/* Prime numbers.
 */

/* This function returns prime numbers spaced by approximately 1.5-2.0
 * and is for use in resizing data structures which prefer
 * prime-valued sizes.  The closest spaced prime function returns the
 * next largest prime, or the highest it knows about which is about
 * MAXINT/4.
 */
guint      g_spaced_primes_closest (guint num);


/* GIOChannel
 */

typedef struct _GIOFuncs GIOFuncs;
typedef enum
{
  G_IO_ERROR_NONE,
  G_IO_ERROR_AGAIN,
  G_IO_ERROR_INVAL,
  G_IO_ERROR_UNKNOWN
} GIOError;
typedef enum
{
  G_SEEK_CUR,
  G_SEEK_SET,
  G_SEEK_END
} GSeekType;
typedef enum
{
  G_IO_IN       GLIB_SYSDEF_POLLIN,
  G_IO_OUT      GLIB_SYSDEF_POLLOUT,
  G_IO_PRI      GLIB_SYSDEF_POLLPRI,
  G_IO_ERR      GLIB_SYSDEF_POLLERR,
  G_IO_HUP      GLIB_SYSDEF_POLLHUP,
  G_IO_NVAL     GLIB_SYSDEF_POLLNVAL
} GIOCondition;

struct _GIOChannel
{
  guint channel_flags;
  guint ref_count;
  GIOFuncs *funcs;
};

typedef gboolean (*GIOFunc) (GIOChannel   *source,
                             GIOCondition  condition,
                             gpointer      data);
struct _GIOFuncs
{
  GIOError (*io_read)   (GIOChannel     *channel,
                         gchar          *buf,
                         guint           count,
                         guint          *bytes_read);
  GIOError (*io_write)  (GIOChannel     *channel,
                         gchar          *buf,
                         guint           count,
                         guint          *bytes_written);
  GIOError (*io_seek)   (GIOChannel     *channel,
                         gint            offset,
                         GSeekType       type);
  void (*io_close)      (GIOChannel     *channel);
  guint (*io_add_watch) (GIOChannel     *channel,
                         gint            priority,
                         GIOCondition    condition,
                         GIOFunc         func,
                         gpointer        user_data,
                         GDestroyNotify  notify);
  void (*io_free)       (GIOChannel     *channel);
};

void        g_io_channel_init   (GIOChannel    *channel);
void        g_io_channel_ref    (GIOChannel    *channel);
void        g_io_channel_unref  (GIOChannel    *channel);
GIOError    g_io_channel_read   (GIOChannel    *channel,
                                 gchar         *buf,
                                 guint          count,
                                 guint         *bytes_read);
GIOError  g_io_channel_write    (GIOChannel    *channel,
                                 gchar         *buf,
                                 guint          count,
                                 guint         *bytes_written);
GIOError  g_io_channel_seek     (GIOChannel    *channel,
                                 gint           offset,
                                 GSeekType      type);
void      g_io_channel_close    (GIOChannel    *channel);
guint     g_io_add_watch_full   (GIOChannel    *channel,
                                 gint           priority,
                                 GIOCondition   condition,
                                 GIOFunc        func,
                                 gpointer       user_data,
                                 GDestroyNotify notify);
guint    g_io_add_watch         (GIOChannel    *channel,
                                 GIOCondition   condition,
                                 GIOFunc        func,
                                 gpointer       user_data);


/* Main loop
 */
typedef struct _GTimeVal        GTimeVal;
typedef struct _GSourceFuncs    GSourceFuncs;
typedef struct _GMainLoop       GMainLoop;      /* Opaque */

struct _GTimeVal
{
  glong tv_sec;
  glong tv_usec;
};
struct _GSourceFuncs
{
  gboolean (*prepare)  (gpointer  source_data,
                        GTimeVal *current_time,
                        gint     *timeout,
                        gpointer  user_data);
  gboolean (*check)    (gpointer  source_data,
                        GTimeVal *current_time,
                        gpointer  user_data);
  gboolean (*dispatch) (gpointer  source_data,
                        GTimeVal *dispatch_time,
                        gpointer  user_data);
  GDestroyNotify destroy;
};

/* Standard priorities */

#define G_PRIORITY_HIGH            -100
#define G_PRIORITY_DEFAULT          0
#define G_PRIORITY_HIGH_IDLE        100
#define G_PRIORITY_DEFAULT_IDLE     200
#define G_PRIORITY_LOW              300

typedef gboolean (*GSourceFunc) (gpointer data);

/* Hooks for adding to the main loop */
guint    g_source_add                        (gint           priority,
                                              gboolean       can_recurse,
                                              GSourceFuncs  *funcs,
                                              gpointer       source_data,
                                              gpointer       user_data,
                                              GDestroyNotify notify);
gboolean g_source_remove                     (guint          tag);
gboolean g_source_remove_by_user_data        (gpointer       user_data);
gboolean g_source_remove_by_source_data      (gpointer       source_data);
gboolean g_source_remove_by_funcs_user_data  (GSourceFuncs  *funcs,
                                              gpointer       user_data);

void g_get_current_time                 (GTimeVal       *result);

/* Running the main loop */
GMainLoop*      g_main_new              (gboolean        is_running);
void            g_main_run              (GMainLoop      *loop);
void            g_main_quit             (GMainLoop      *loop);
void            g_main_destroy          (GMainLoop      *loop);
gboolean        g_main_is_running       (GMainLoop      *loop);

/* Run a single iteration of the mainloop. If block is FALSE,
 * will never block
 */
gboolean        g_main_iteration        (gboolean       may_block);

/* See if any events are pending */
gboolean        g_main_pending          (void);

/* Idles and timeouts */
guint           g_timeout_add_full      (gint           priority,
                                         guint          interval,
                                         GSourceFunc    function,
                                         gpointer       data,
                                         GDestroyNotify notify);
guint           g_timeout_add           (guint          interval,
                                         GSourceFunc    function,
                                         gpointer       data);
guint           g_idle_add              (GSourceFunc    function,
                                         gpointer       data);
guint           g_idle_add_full         (gint           priority,
                                         GSourceFunc    function,
                                         gpointer       data,
                                         GDestroyNotify destroy);
gboolean        g_idle_remove_by_data   (gpointer       data);

/* GPollFD
 *
 * System-specific IO and main loop calls
 *
 */

typedef struct _GPollFD GPollFD;
typedef gint    (*GPollFunc)    (GPollFD *ufds,
                                 guint    nfsd,
                                 gint     timeout);
struct _GPollFD
{
  gint          fd;
  gushort       events;
  gushort       revents;
};

void        g_main_add_poll          (GPollFD    *fd,
                                      gint        priority);
void        g_main_remove_poll       (GPollFD    *fd);
void        g_main_set_poll_func     (GPollFunc   func);

/* On Unix, IO channels created with this function for any file
 * descriptor or socket.
 *
 * On Win32, use this only for plain files opened with the MSVCRT (the
 * Microsoft run-time C library) _open(), including file descriptors
 * 0, 1 and 2 (corresponding to stdin, stdout and stderr).
 * Actually, don't do even that, this code isn't done yet.
 *
 * The term file descriptor as used in the context of Win32 refers to
 * the emulated Unix-like file descriptors MSVCRT provides.
 */
GIOChannel* g_io_channel_unix_new    (int         fd);
gint        g_io_channel_unix_get_fd (GIOChannel *channel);


/* Windows emulation stubs for common Unix functions
 */


/* GLib Thread support
 */
typedef struct _GMutex          GMutex;
typedef struct _GCond           GCond;
typedef struct _GPrivate        GPrivate;
typedef struct _GStaticPrivate  GStaticPrivate;
typedef struct _GThreadFunctions GThreadFunctions;
struct _GThreadFunctions
{
  GMutex*  (*mutex_new)       (void);
  void     (*mutex_lock)      (GMutex           *mutex);
  gboolean (*mutex_trylock)   (GMutex           *mutex);
  void     (*mutex_unlock)    (GMutex           *mutex);
  void     (*mutex_free)      (GMutex           *mutex);
  GCond*   (*cond_new)        (void);
  void     (*cond_signal)     (GCond            *cond);
  void     (*cond_broadcast)  (GCond            *cond);
  void     (*cond_wait)       (GCond            *cond,
                               GMutex           *mutex);
  gboolean (*cond_timed_wait) (GCond            *cond,
                               GMutex           *mutex,
                               GTimeVal         *end_time);
  void      (*cond_free)      (GCond            *cond);
  GPrivate* (*private_new)    (GDestroyNotify    destructor);
  gpointer  (*private_get)    (GPrivate         *private_key);
  void      (*private_set)    (GPrivate         *private_key,
                               gpointer          data);
};

GUTILS_C_VAR GThreadFunctions   g_thread_functions_for_glib_use;
GUTILS_C_VAR gboolean           g_thread_use_default_impl;
GUTILS_C_VAR gboolean           g_threads_got_initialized;

/* initializes the mutex/cond/private implementation for glib, might
 * only be called once, and must not be called directly or indirectly
 * from another glib-function, e.g. as a callback.
 */
void   g_thread_init   (GThreadFunctions       *vtable);

/* internal function for fallback static mutex implementation */
GMutex* g_static_mutex_get_mutex_impl   (GMutex **mutex);

/* shorthands for conditional and unconditional function calls */
#define G_THREAD_UF(name, arglist) \
    (*g_thread_functions_for_glib_use . name) arglist
#define G_THREAD_CF(name, fail, arg) \
    (g_thread_supported () ? G_THREAD_UF (name, arg) : (fail))
/* keep in mind, all those mutexes and static mutexes are not
 * recursive in general, don't rely on that
 */
#define g_thread_supported()    (g_threads_got_initialized)
#define g_mutex_new()            G_THREAD_UF (mutex_new,      ())
#define g_mutex_lock(mutex)      G_THREAD_CF (mutex_lock,     (void)0, (mutex))
#define g_mutex_trylock(mutex)   G_THREAD_CF (mutex_trylock,  TRUE,    (mutex))
#define g_mutex_unlock(mutex)    G_THREAD_CF (mutex_unlock,   (void)0, (mutex))
#define g_mutex_free(mutex)      G_THREAD_CF (mutex_free,     (void)0, (mutex))
#define g_cond_new()             G_THREAD_UF (cond_new,       ())
#define g_cond_signal(cond)      G_THREAD_CF (cond_signal,    (void)0, (cond))
#define g_cond_broadcast(cond)   G_THREAD_CF (cond_broadcast, (void)0, (cond))
#define g_cond_wait(cond, mutex) G_THREAD_CF (cond_wait,      (void)0, (cond, \
                                                                        mutex))
#define g_cond_free(cond)        G_THREAD_CF (cond_free,      (void)0, (cond))
#define g_cond_timed_wait(cond, mutex, abs_time) G_THREAD_CF (cond_timed_wait, \
                                                              TRUE, \
                                                              (cond, mutex, \
                                                               abs_time))
#define g_private_new(destructor)         G_THREAD_UF (private_new, (destructor))
#define g_private_get(private_key)        G_THREAD_CF (private_get, \
                                                       ((gpointer)private_key), \
                                                       (private_key))
#define g_private_set(private_key, value) G_THREAD_CF (private_set, \
                                                       (void) (private_key = \
                                                        (GPrivate*) (value)), \
                                                       (private_key, value))
/* GStaticMutexes can be statically initialized with the value
 * G_STATIC_MUTEX_INIT, and then they can directly be used, that is
 * much easier, than having to explicitly allocate the mutex before
 * use
 */
#define g_static_mutex_lock(mutex) \
    g_mutex_lock (g_static_mutex_get_mutex (mutex))
#define g_static_mutex_trylock(mutex) \
    g_mutex_trylock (g_static_mutex_get_mutex (mutex))
#define g_static_mutex_unlock(mutex) \
    g_mutex_unlock (g_static_mutex_get_mutex (mutex))
struct _GStaticPrivate
{
  guint index;
};
#define G_STATIC_PRIVATE_INIT { 0 }
gpointer g_static_private_get (GStaticPrivate   *private_key);
void     g_static_private_set (GStaticPrivate   *private_key,
                               gpointer          data,
                               GDestroyNotify    notify);

/* these are some convenience macros for StaticMutexes.
 * you define them with G_LOCK_DEFINE_STATIC (name) or G_LOCK_DEFINE (name)
 * if you need to export the mutex. With G_LOCK_EXTERN (name) you can
 * declare such an globally defined lock. name is a unique identifier
 * for the protected varibale or code portion. locking, testing and
 * unlocking of such mutexes can be done with G_LOCK(), G_UNLOCK() and
 * G_TRYLOCK() respectively.
 */
extern void glib_dummy_decl (void);
#define G_LOCK_NAME(name)               (g__ ## name ## _lock)
#  define G_LOCK_DEFINE_STATIC(name)    static G_LOCK_DEFINE (name)
#  define G_LOCK_DEFINE(name)           \
    GStaticMutex G_LOCK_NAME (name) = G_STATIC_MUTEX_INIT
#  define G_LOCK_EXTERN(name)           extern GStaticMutex G_LOCK_NAME (name)

#  ifdef G_DEBUG_LOCKS
#    define G_LOCK(name)                G_STMT_START{             \
        g_log (G_LOG_DOMAIN, G_LOG_LEVEL_DEBUG,                   \
               "file %s: line %d (%s): locking: %s ",             \
               __FILE__,        __LINE__, __func__,               \
               #name);                                            \
        g_static_mutex_lock (&G_LOCK_NAME (name));                \
     }G_STMT_END
#    define G_UNLOCK(name)              G_STMT_START{             \
        g_log (G_LOG_DOMAIN, G_LOG_LEVEL_DEBUG,                   \
               "file %s: line %d (%s): unlocking: %s ",           \
               __FILE__,        __LINE__, __func__,               \
               #name);                                            \
       g_static_mutex_unlock (&G_LOCK_NAME (name));               \
     }G_STMT_END
#    define G_TRYLOCK(name)             G_STMT_START{             \
        g_log (G_LOG_DOMAIN, G_LOG_LEVEL_DEBUG,                   \
               "file %s: line %d (%s): try locking: %s ",         \
               __FILE__,        __LINE__, __func__,               \
               #name);                                            \
     }G_STMT_END,       g_static_mutex_trylock (&G_LOCK_NAME (name))
#  else  /* !G_DEBUG_LOCKS */
#    define G_LOCK(name) g_static_mutex_lock       (&G_LOCK_NAME (name))
#    define G_UNLOCK(name) g_static_mutex_unlock   (&G_LOCK_NAME (name))
#    define G_TRYLOCK(name) g_static_mutex_trylock (&G_LOCK_NAME (name))
#  endif /* !G_DEBUG_LOCKS */

/*
 * What follows GLib 1.2 did not have. The names, the arguments and
 * what is returned are GLib 2's, so that code and habits from there
 * carry over; not everything GLib 2 has by these names is here.
 */

/* How many things an array holds, where it is declared as one. */
#define G_N_ELEMENTS(arr) (sizeof (arr) / sizeof ((arr)[0]))

/* GError: what went wrong, for a caller that can do something about
 * it. A function that can fail takes a GError ** last, which may be
 * NULL; on failure it puts an error there, which the caller frees
 * with g_error_free(), and returns FALSE or NULL. domain says which
 * set of codes code is one of.
 */
typedef struct _GError GError;

struct _GError
{
  GQuark  domain;
  gint    code;
  gchar  *message;
};

GError*  g_error_new         (GQuark        domain,
                              gint          code,
                              const gchar  *format,
                              ...) G_GNUC_PRINTF (3, 4);
GError*  g_error_new_literal (GQuark        domain,
                              gint          code,
                              const gchar  *message);
void     g_error_free        (GError       *error);
GError*  g_error_copy        (const GError *error);
gboolean g_error_matches     (const GError *error,
                              GQuark        domain,
                              gint          code);
void     g_set_error         (GError      **err,
                              GQuark        domain,
                              gint          code,
                              const gchar  *format,
                              ...) G_GNUC_PRINTF (4, 5);
void     g_propagate_error   (GError      **dest,
                              GError       *src);
void     g_clear_error       (GError      **err);

/* UTF-8. A gunichar is one character, by its number in Unicode.
 * Lengths are in bytes and negative for "to the nul"; offsets are in
 * characters. What is a letter and what its capital is, the C library
 * says, for the locale the program has set.
 */
typedef guint32 gunichar;

extern const gchar * const g_utf8_skip;

/* The character after the one at p, which must be UTF-8. */
#define g_utf8_next_char(p) ((gchar *) (p) + g_utf8_skip[*(const guchar *) (p)])

gunichar g_utf8_get_char           (const gchar  *p);
gunichar g_utf8_get_char_validated (const gchar  *p,
                                    gssize        max_len);
gboolean g_utf8_validate           (const gchar  *str,
                                    gssize        max_len,
                                    const gchar **end);
gchar*   g_utf8_prev_char          (const gchar  *p);
gchar*   g_utf8_find_next_char     (const gchar  *p,
                                    const gchar  *end);
gchar*   g_utf8_find_prev_char     (const gchar  *str,
                                    const gchar  *p);
glong    g_utf8_strlen             (const gchar  *p,
                                    gssize        max);
gchar*   g_utf8_offset_to_pointer  (const gchar  *str,
                                    glong         offset);
glong    g_utf8_pointer_to_offset  (const gchar  *str,
                                    const gchar  *pos);
gchar*   g_utf8_strncpy            (gchar        *dest,
                                    const gchar  *src,
                                    gsize         n);
gchar*   g_utf8_strchr             (const gchar  *p,
                                    gssize        len,
                                    gunichar      c);
gchar*   g_utf8_strrchr            (const gchar  *p,
                                    gssize        len,
                                    gunichar      c);
gchar*   g_utf8_strup              (const gchar  *str,
                                    gssize        len);
gchar*   g_utf8_strdown            (const gchar  *str,
                                    gssize        len);
gchar*   g_utf8_casefold           (const gchar  *str,
                                    gssize        len);
gint     g_utf8_collate            (const gchar  *str1,
                                    const gchar  *str2);

gint      g_unichar_to_utf8   (gunichar        c,
                               gchar          *outbuf);
gunichar* g_utf8_to_ucs4_fast (const gchar    *str,
                               glong           len,
                               glong          *items_written);
gunichar* g_utf8_to_ucs4      (const gchar    *str,
                               glong           len,
                               glong          *items_read,
                               glong          *items_written,
                               GError        **error);
gchar*    g_ucs4_to_utf8      (const gunichar *str,
                               glong           len,
                               glong          *items_read,
                               glong          *items_written,
                               GError        **error);

gboolean g_unichar_validate (gunichar c);
gboolean g_unichar_isalnum  (gunichar c);
gboolean g_unichar_isalpha  (gunichar c);
gboolean g_unichar_iscntrl  (gunichar c);
gboolean g_unichar_isdigit  (gunichar c);
gboolean g_unichar_isgraph  (gunichar c);
gboolean g_unichar_islower  (gunichar c);
gboolean g_unichar_isprint  (gunichar c);
gboolean g_unichar_ispunct  (gunichar c);
gboolean g_unichar_isspace  (gunichar c);
gboolean g_unichar_isupper  (gunichar c);
gboolean g_unichar_isxdigit (gunichar c);
gunichar g_unichar_toupper  (gunichar c);
gunichar g_unichar_tolower  (gunichar c);

/* Text from one character set to another, by the system's iconv().
 * What is returned is to be freed with g_free().
 */
typedef enum
{
  G_CONVERT_ERROR_NO_CONVERSION,
  G_CONVERT_ERROR_ILLEGAL_SEQUENCE,
  G_CONVERT_ERROR_FAILED,
  G_CONVERT_ERROR_PARTIAL_INPUT,
  G_CONVERT_ERROR_BAD_URI,
  G_CONVERT_ERROR_NOT_ABSOLUTE_PATH
} GConvertError;

#define G_CONVERT_ERROR g_convert_error_quark ()
GQuark   g_convert_error_quark   (void);

gboolean g_get_charset           (const gchar **charset);
gchar*   g_convert               (const gchar  *str,
                                  gssize        len,
                                  const gchar  *to_codeset,
                                  const gchar  *from_codeset,
                                  gsize        *bytes_read,
                                  gsize        *bytes_written,
                                  GError      **error);
typedef struct _GIConv *GIConv;

GIConv   g_iconv_open            (const gchar  *to_codeset,
                                  const gchar  *from_codeset);
gsize    g_iconv                 (GIConv        converter,
                                  gchar       **inbuf,
                                  gsize        *inbytes_left,
                                  gchar       **outbuf,
                                  gsize        *outbytes_left);
gint     g_iconv_close           (GIConv        converter);
gchar*   g_convert_with_iconv    (const gchar  *str,
                                  gssize        len,
                                  GIConv        converter,
                                  gsize        *bytes_read,
                                  gsize        *bytes_written,
                                  GError      **error);
gchar*   g_convert_with_fallback (const gchar  *str,
                                  gssize        len,
                                  const gchar  *to_codeset,
                                  const gchar  *from_codeset,
                                  const gchar  *fallback,
                                  gsize        *bytes_read,
                                  gsize        *bytes_written,
                                  GError      **error);
gchar*   g_locale_to_utf8        (const gchar  *opsysstring,
                                  gssize        len,
                                  gsize        *bytes_read,
                                  gsize        *bytes_written,
                                  GError      **error);
gchar*   g_locale_from_utf8      (const gchar  *utf8string,
                                  gssize        len,
                                  gsize        *bytes_read,
                                  gsize        *bytes_written,
                                  GError      **error);

/* The names of files. They are UTF-8 unless G_FILENAME_ENCODING in
 * the environment says otherwise.
 */
gchar*   g_filename_to_utf8      (const gchar  *opsysstring,
                                  gssize        len,
                                  gsize        *bytes_read,
                                  gsize        *bytes_written,
                                  GError      **error);
gchar*   g_filename_from_utf8    (const gchar  *utf8string,
                                  gssize        len,
                                  gsize        *bytes_read,
                                  gsize        *bytes_written,
                                  GError      **error);
gchar*   g_filename_display_name (const gchar  *filename);
gchar*   g_filename_to_uri       (const gchar  *filename,
                                  const gchar  *hostname,
                                  GError      **error);
gchar*   g_filename_from_uri     (const gchar  *uri,
                                  gchar       **hostname,
                                  GError      **error);

/* Files.
 */
typedef enum
{
  G_FILE_ERROR_EXIST,
  G_FILE_ERROR_ISDIR,
  G_FILE_ERROR_ACCES,
  G_FILE_ERROR_NAMETOOLONG,
  G_FILE_ERROR_NOENT,
  G_FILE_ERROR_NOTDIR,
  G_FILE_ERROR_NXIO,
  G_FILE_ERROR_NODEV,
  G_FILE_ERROR_ROFS,
  G_FILE_ERROR_TXTBSY,
  G_FILE_ERROR_FAULT,
  G_FILE_ERROR_LOOP,
  G_FILE_ERROR_NOSPC,
  G_FILE_ERROR_NOMEM,
  G_FILE_ERROR_MFILE,
  G_FILE_ERROR_NFILE,
  G_FILE_ERROR_BADF,
  G_FILE_ERROR_INVAL,
  G_FILE_ERROR_PIPE,
  G_FILE_ERROR_AGAIN,
  G_FILE_ERROR_INTR,
  G_FILE_ERROR_IO,
  G_FILE_ERROR_PERM,
  G_FILE_ERROR_NOSYS,
  G_FILE_ERROR_FAILED
} GFileError;

typedef enum
{
  G_FILE_TEST_IS_REGULAR    = 1 << 0,
  G_FILE_TEST_IS_SYMLINK    = 1 << 1,
  G_FILE_TEST_IS_DIR        = 1 << 2,
  G_FILE_TEST_IS_EXECUTABLE = 1 << 3,
  G_FILE_TEST_EXISTS        = 1 << 4
} GFileTest;

#define G_FILE_ERROR g_file_error_quark ()
GQuark     g_file_error_quark      (void);
GFileError g_file_error_from_errno (gint          err_no);

gboolean g_file_test            (const gchar  *filename,
                                 GFileTest     test);
gboolean g_file_get_contents    (const gchar  *filename,
                                 gchar       **contents,
                                 gsize        *length,
                                 GError      **error);
gboolean g_file_set_contents    (const gchar  *filename,
                                 const gchar  *contents,
                                 gssize        length,
                                 GError      **error);
gint     g_mkdir_with_parents   (const gchar  *pathname,
                                 gint          mode);
gchar*   g_build_path           (const gchar  *separator,
                                 const gchar  *first_element,
                                 ...);
gchar*   g_build_filename       (const gchar  *first_element,
                                 ...);
gchar*   g_path_get_basename    (const gchar  *file_name);
gchar*   g_path_get_dirname     (const gchar  *file_name);
gchar*   g_find_program_in_path (const gchar  *program);

/* Where a user's files of each kind go, and where what is installed
 * for everyone is looked for, by the XDG Base Directory Specification.
 * What is returned is GLib's.
 */
const gchar*         g_get_user_config_dir    (void);
const gchar*         g_get_user_data_dir      (void);
const gchar*         g_get_user_cache_dir     (void);
const gchar*         g_get_user_runtime_dir   (void);
const gchar* const * g_get_system_data_dirs   (void);
const gchar* const * g_get_system_config_dirs (void);

/* Programs started and waited for, and command lines as a shell reads
 * them: gspawn.c.
 */
typedef enum
{
  G_SPAWN_ERROR_FORK,
  G_SPAWN_ERROR_READ,
  G_SPAWN_ERROR_CHDIR,
  G_SPAWN_ERROR_ACCES,
  G_SPAWN_ERROR_PERM,
  G_SPAWN_ERROR_TOO_BIG,
  G_SPAWN_ERROR_NOEXEC,
  G_SPAWN_ERROR_NAMETOOLONG,
  G_SPAWN_ERROR_NOENT,
  G_SPAWN_ERROR_NOMEM,
  G_SPAWN_ERROR_NOTDIR,
  G_SPAWN_ERROR_LOOP,
  G_SPAWN_ERROR_TXTBUSY,
  G_SPAWN_ERROR_IO,
  G_SPAWN_ERROR_NFILE,
  G_SPAWN_ERROR_MFILE,
  G_SPAWN_ERROR_INVAL,
  G_SPAWN_ERROR_ISDIR,
  G_SPAWN_ERROR_LIBBAD,
  G_SPAWN_ERROR_FAILED
} GSpawnError;

typedef enum
{
  G_SPAWN_LEAVE_DESCRIPTORS_OPEN = 1 << 0,
  G_SPAWN_DO_NOT_REAP_CHILD      = 1 << 1,
  G_SPAWN_SEARCH_PATH            = 1 << 2,
  G_SPAWN_STDOUT_TO_DEV_NULL     = 1 << 3,
  G_SPAWN_STDERR_TO_DEV_NULL     = 1 << 4,
  G_SPAWN_CHILD_INHERITS_STDIN   = 1 << 5,
  G_SPAWN_FILE_AND_ARGV_ZERO     = 1 << 6
} GSpawnFlags;

typedef enum
{
  G_SHELL_ERROR_BAD_QUOTING,
  G_SHELL_ERROR_EMPTY_STRING,
  G_SHELL_ERROR_FAILED
} GShellError;

typedef gint GPid;
typedef void (*GSpawnChildSetupFunc) (gpointer user_data);
typedef void (*GChildWatchFunc)      (GPid     pid,
                                      gint     status,
                                      gpointer data);

#define G_SPAWN_ERROR      g_spawn_error_quark ()
#define G_SPAWN_EXIT_ERROR g_spawn_exit_error_quark ()
#define G_SHELL_ERROR      g_shell_error_quark ()
GQuark   g_spawn_error_quark      (void);
GQuark   g_spawn_exit_error_quark (void);
GQuark   g_shell_error_quark      (void);

gboolean g_spawn_async            (const gchar          *working_directory,
                                   gchar               **argv,
                                   gchar               **envp,
                                   GSpawnFlags           flags,
                                   GSpawnChildSetupFunc  child_setup,
                                   gpointer              user_data,
                                   GPid                 *child_pid,
                                   GError              **error);
gboolean g_spawn_async_with_pipes (const gchar          *working_directory,
                                   gchar               **argv,
                                   gchar               **envp,
                                   GSpawnFlags           flags,
                                   GSpawnChildSetupFunc  child_setup,
                                   gpointer              user_data,
                                   GPid                 *child_pid,
                                   gint                 *standard_input,
                                   gint                 *standard_output,
                                   gint                 *standard_error,
                                   GError              **error);
gboolean g_spawn_sync             (const gchar          *working_directory,
                                   gchar               **argv,
                                   gchar               **envp,
                                   GSpawnFlags           flags,
                                   GSpawnChildSetupFunc  child_setup,
                                   gpointer              user_data,
                                   gchar               **standard_output,
                                   gchar               **standard_error,
                                   gint                 *exit_status,
                                   GError              **error);
gboolean g_spawn_command_line_async (const gchar        *command_line,
                                     GError            **error);
gboolean g_spawn_command_line_sync  (const gchar        *command_line,
                                     gchar             **standard_output,
                                     gchar             **standard_error,
                                     gint               *exit_status,
                                     GError            **error);
gboolean g_spawn_check_exit_status  (gint                exit_status,
                                     GError            **error);
void     g_spawn_close_pid          (GPid                pid);

gboolean g_shell_parse_argv       (const gchar          *command_line,
                                   gint                 *argcp,
                                   gchar              ***argvp,
                                   GError              **error);
gchar*   g_shell_quote            (const gchar          *unquoted_string);
gchar*   g_shell_unquote          (const gchar          *quoted_string,
                                   GError              **error);

guint    g_child_watch_add        (GPid                  pid,
                                   GChildWatchFunc       function,
                                   gpointer              data);
guint    g_child_watch_add_full   (gint                  priority,
                                   GPid                  pid,
                                   GChildWatchFunc       function,
                                   gpointer              data,
                                   GDestroyNotify        notify);

/* A file of groups of keys and values, as .desktop files and many
 * files of settings are: gkeyfile.c.
 */
typedef struct _GKeyFile GKeyFile;

typedef enum
{
  G_KEY_FILE_ERROR_UNKNOWN_ENCODING,
  G_KEY_FILE_ERROR_PARSE,
  G_KEY_FILE_ERROR_NOT_FOUND,
  G_KEY_FILE_ERROR_KEY_NOT_FOUND,
  G_KEY_FILE_ERROR_GROUP_NOT_FOUND,
  G_KEY_FILE_ERROR_INVALID_VALUE
} GKeyFileError;

typedef enum
{
  G_KEY_FILE_NONE              = 0,
  G_KEY_FILE_KEEP_COMMENTS     = 1 << 0,
  G_KEY_FILE_KEEP_TRANSLATIONS = 1 << 1
} GKeyFileFlags;

#define G_KEY_FILE_ERROR g_key_file_error_quark ()
GQuark    g_key_file_error_quark       (void);

GKeyFile* g_key_file_new               (void);
void      g_key_file_free              (GKeyFile       *key_file);
void      g_key_file_set_list_separator (GKeyFile      *key_file,
                                        gchar           separator);
gboolean  g_key_file_load_from_data    (GKeyFile       *key_file,
                                        const gchar    *data,
                                        gsize           length,
                                        GKeyFileFlags   flags,
                                        GError        **error);
gboolean  g_key_file_load_from_file    (GKeyFile       *key_file,
                                        const gchar    *file,
                                        GKeyFileFlags   flags,
                                        GError        **error);
gchar*    g_key_file_to_data           (GKeyFile       *key_file,
                                        gsize          *length,
                                        GError        **error);
gboolean  g_key_file_save_to_file      (GKeyFile       *key_file,
                                        const gchar    *filename,
                                        GError        **error);
gchar*    g_key_file_get_start_group   (GKeyFile       *key_file);
gchar**   g_key_file_get_groups        (GKeyFile       *key_file,
                                        gsize          *length);
gchar**   g_key_file_get_keys          (GKeyFile       *key_file,
                                        const gchar    *group_name,
                                        gsize          *length,
                                        GError        **error);
gboolean  g_key_file_has_group         (GKeyFile       *key_file,
                                        const gchar    *group_name);
gboolean  g_key_file_has_key           (GKeyFile       *key_file,
                                        const gchar    *group_name,
                                        const gchar    *key,
                                        GError        **error);
gchar*    g_key_file_get_value         (GKeyFile       *key_file,
                                        const gchar    *group_name,
                                        const gchar    *key,
                                        GError        **error);
void      g_key_file_set_value         (GKeyFile       *key_file,
                                        const gchar    *group_name,
                                        const gchar    *key,
                                        const gchar    *value);
gchar*    g_key_file_get_string        (GKeyFile       *key_file,
                                        const gchar    *group_name,
                                        const gchar    *key,
                                        GError        **error);
void      g_key_file_set_string        (GKeyFile       *key_file,
                                        const gchar    *group_name,
                                        const gchar    *key,
                                        const gchar    *string);
gchar*    g_key_file_get_locale_string (GKeyFile       *key_file,
                                        const gchar    *group_name,
                                        const gchar    *key,
                                        const gchar    *locale,
                                        GError        **error);
void      g_key_file_set_locale_string (GKeyFile       *key_file,
                                        const gchar    *group_name,
                                        const gchar    *key,
                                        const gchar    *locale,
                                        const gchar    *string);
gboolean  g_key_file_get_boolean       (GKeyFile       *key_file,
                                        const gchar    *group_name,
                                        const gchar    *key,
                                        GError        **error);
void      g_key_file_set_boolean       (GKeyFile       *key_file,
                                        const gchar    *group_name,
                                        const gchar    *key,
                                        gboolean        value);
gint      g_key_file_get_integer       (GKeyFile       *key_file,
                                        const gchar    *group_name,
                                        const gchar    *key,
                                        GError        **error);
void      g_key_file_set_integer       (GKeyFile       *key_file,
                                        const gchar    *group_name,
                                        const gchar    *key,
                                        gint            value);
gdouble   g_key_file_get_double        (GKeyFile       *key_file,
                                        const gchar    *group_name,
                                        const gchar    *key,
                                        GError        **error);
void      g_key_file_set_double        (GKeyFile       *key_file,
                                        const gchar    *group_name,
                                        const gchar    *key,
                                        gdouble         value);
gchar**   g_key_file_get_string_list   (GKeyFile       *key_file,
                                        const gchar    *group_name,
                                        const gchar    *key,
                                        gsize          *length,
                                        GError        **error);
void      g_key_file_set_string_list   (GKeyFile       *key_file,
                                        const gchar    *group_name,
                                        const gchar    *key,
                                        const gchar * const list[],
                                        gsize           length);
gchar**   g_key_file_get_locale_string_list (GKeyFile  *key_file,
                                        const gchar    *group_name,
                                        const gchar    *key,
                                        const gchar    *locale,
                                        gsize          *length,
                                        GError        **error);
gboolean  g_key_file_remove_key        (GKeyFile       *key_file,
                                        const gchar    *group_name,
                                        const gchar    *key,
                                        GError        **error);
gboolean  g_key_file_remove_group      (GKeyFile       *key_file,
                                        const gchar    *group_name,
                                        GError        **error);

/* A number as C writes it, whatever the locale would have for the
 * point; and how many strings an array that ends in NULL has.
 */
gdouble   g_ascii_strtod               (const gchar    *nptr,
                                        gchar         **endptr);
gchar*    g_ascii_dtostr               (gchar          *buffer,
                                        gint            buf_len,
                                        gdouble         d);
guint     g_strv_length                (gchar         **str_array);

/* Small things that code written for GLib 2 takes for granted.
 */

/* What a header puts round its declarations for C++. */
#ifdef __cplusplus
#  define G_BEGIN_DECLS extern "C" {
#  define G_END_DECLS   }
#else
#  define G_BEGIN_DECLS
#  define G_END_DECLS
#endif

/* A test that nearly always goes one way, for the compiler to know. */
#if defined (__GNUC__) && __GNUC__ >= 3
#  define G_LIKELY(expr)   (__builtin_expect (!!(expr), 1))
#  define G_UNLIKELY(expr) (__builtin_expect (!!(expr), 0))
#else
#  define G_LIKELY(expr)   (expr)
#  define G_UNLIKELY(expr) (expr)
#endif

/* gsize and gssize: their limit, and for printf(). */
#define G_MAXSIZE         ((gsize) -1)
#define G_GSIZE_MODIFIER  "z"
#define G_GSIZE_FORMAT    "zu"
#define G_GSSIZE_FORMAT   "zi"

/* An array of strings that ends in NULL. */
typedef gchar **GStrv;

/* strcmp() that takes NULL, which sorts before any string and equals
 * itself; whether a string starts or ends with another.
 */
gint      g_strcmp0                    (const gchar    *str1,
                                        const gchar    *str2);
gboolean  g_str_has_prefix             (const gchar    *str,
                                        const gchar    *prefix);
gboolean  g_str_has_suffix             (const gchar    *str,
                                        const gchar    *suffix);

/* Copy and append into an array of dest_size bytes, never writing
 * past it and always ending the text there, as strlcpy() and
 * strlcat() of the BSDs do. Returned is the length the result would
 * have had with room enough, so truncation is "returned >= dest_size".
 */
gsize     g_strlcpy                    (gchar          *dest,
                                        const gchar    *src,
                                        gsize           dest_size);
gsize     g_strlcat                    (gchar          *dest,
                                        const gchar    *src,
                                        gsize           dest_size);

/* strtoull() and strtoll() for 64 bits whatever a long is, reading
 * ASCII digits only. Out of range gives the limit and sets errno to
 * ERANGE; no digits gives 0 and leaves *endptr at nptr.
 */
guint64   g_ascii_strtoull             (const gchar    *nptr,
                                        gchar         **endptr,
                                        guint           base);
gint64    g_ascii_strtoll              (const gchar    *nptr,
                                        gchar         **endptr,
                                        guint           base);

/* Free a list and, with free_func, what each of its elements holds. */
void      g_list_free_full             (GList          *list,
                                        GDestroyNotify  free_func);
void      g_slist_free_full            (GSList         *list,
                                        GDestroyNotify  free_func);

/* GString: len bytes appended, which may hold zero bytes, or all of
 * val up to its end where len is negative; and GLib 2's names for
 * g_string_sprintf() and g_string_sprintfa().
 */
GString*  g_string_append_len          (GString        *string,
                                        const gchar    *val,
                                        gssize          len);
#define   g_string_printf               g_string_sprintf
#define   g_string_append_printf        g_string_sprintfa

/* Unlink a link from a list and free it, in one call. */
GList*    g_list_delete_link           (GList          *list,
                                        GList          *link_);
GSList*   g_slist_delete_link          (GSList         *list,
                                        GSList         *link_);

/* The first needle in at most haystack_len bytes of haystack, or all
 * of it up to its end where haystack_len is negative.
 */
gchar*    g_strstr_len                 (const gchar    *haystack,
                                        gssize          haystack_len,
                                        const gchar    *needle);

/* What kind of character an ASCII byte is, whatever the locale: a
 * byte above 127 is none of them. The argument is read once.
 */
typedef enum
{
  G_ASCII_ALNUM  = 1 << 0,
  G_ASCII_ALPHA  = 1 << 1,
  G_ASCII_CNTRL  = 1 << 2,
  G_ASCII_DIGIT  = 1 << 3,
  G_ASCII_GRAPH  = 1 << 4,
  G_ASCII_LOWER  = 1 << 5,
  G_ASCII_PRINT  = 1 << 6,
  G_ASCII_PUNCT  = 1 << 7,
  G_ASCII_SPACE  = 1 << 8,
  G_ASCII_UPPER  = 1 << 9,
  G_ASCII_XDIGIT = 1 << 10
} GAsciiType;

extern const guint16 * const g_ascii_table;

#define g_ascii_isalnum(c)  ((g_ascii_table[(guchar) (c)] & G_ASCII_ALNUM) != 0)
#define g_ascii_isalpha(c)  ((g_ascii_table[(guchar) (c)] & G_ASCII_ALPHA) != 0)
#define g_ascii_iscntrl(c)  ((g_ascii_table[(guchar) (c)] & G_ASCII_CNTRL) != 0)
#define g_ascii_isdigit(c)  ((g_ascii_table[(guchar) (c)] & G_ASCII_DIGIT) != 0)
#define g_ascii_isgraph(c)  ((g_ascii_table[(guchar) (c)] & G_ASCII_GRAPH) != 0)
#define g_ascii_islower(c)  ((g_ascii_table[(guchar) (c)] & G_ASCII_LOWER) != 0)
#define g_ascii_isprint(c)  ((g_ascii_table[(guchar) (c)] & G_ASCII_PRINT) != 0)
#define g_ascii_ispunct(c)  ((g_ascii_table[(guchar) (c)] & G_ASCII_PUNCT) != 0)
#define g_ascii_isspace(c)  ((g_ascii_table[(guchar) (c)] & G_ASCII_SPACE) != 0)
#define g_ascii_isupper(c)  ((g_ascii_table[(guchar) (c)] & G_ASCII_UPPER) != 0)
#define g_ascii_isxdigit(c) ((g_ascii_table[(guchar) (c)] & G_ASCII_XDIGIT) != 0)

/* More of GLib 2's GString. g_string_new_len() and
 * g_string_insert_len() take len bytes, which may hold zero bytes, or
 * all of the text up to its end where len is negative; a pos of -1
 * inserts at the end. g_string_set_size() makes the text len bytes
 * long, the bytes it adds not set, and ends it there.
 */
GString*  g_string_new_len             (const gchar    *init,
                                        gssize          len);
GString*  g_string_insert_len          (GString        *string,
                                        gssize          pos,
                                        const gchar    *val,
                                        gssize          len);
GString*  g_string_set_size            (GString        *string,
                                        gsize           len);
void      g_string_vprintf             (GString        *string,
                                        const gchar    *format,
                                        va_list         args);
void      g_string_append_vprintf      (GString        *string,
                                        const gchar    *format,
                                        va_list         args);

/* The names in a directory, one at a time, in no order, without "."
 * and "..". g_dir_open() gives NULL and an error of G_FILE_ERROR for
 * a directory that cannot be read; flags is 0. A name is the GDir's
 * and lasts until the next call.
 */
typedef struct _GDir GDir;

GDir*        g_dir_open                (const gchar    *path,
                                        guint           flags,
                                        GError        **error);
const gchar* g_dir_read_name           (GDir           *dir);
void         g_dir_rewind              (GDir           *dir);
void         g_dir_close               (GDir           *dir);

#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif /* __G_LIB_H__ */
