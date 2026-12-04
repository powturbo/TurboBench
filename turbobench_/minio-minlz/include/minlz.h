/**
 * minlz.h — C bindings for the MinLZ block codec
 * (Rust crate: https://github.com/minio/minlz-rs  /  crates.io: minio-minlz)
 *
 * License: Apache-2.0 (same as upstream)
 *
 * This header exposes the block encode/decode API. Blocks are limited to
 * 8 MiB uncompressed. For streaming use the Rust/Go APIs or wrap these
 * block functions yourself.
 */

#ifndef MINLZ_H
#define MINLZ_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ------------------------------------------------------------------ */
/*  Status codes                                                      */
/* ------------------------------------------------------------------ */

typedef enum {
    MINLZ_OK              =  0,   /* success */
    MINLZ_ERR_INVALID     = -1,   /* invalid argument / bad level */
    MINLZ_ERR_TOO_LARGE   = -2,   /* input > MAX_BLOCK_SIZE (8 MiB) */
    MINLZ_ERR_CORRUPT     = -3,   /* malformed / corrupted block */
    MINLZ_ERR_BUFFER      = -4,   /* output buffer too small */
    MINLZ_ERR_INTERNAL    = -5    /* unexpected internal error */
} minlz_status;

/* ------------------------------------------------------------------ */
/*  Compression levels  (match Go / Rust Level discriminants)         */
/* ------------------------------------------------------------------ */

typedef enum {
    MINLZ_LEVEL_SUPER_FAST       = -1,  /* fastest, weaker ratio */
    MINLZ_LEVEL_FASTEST          =  1,  /* classic fast */
    MINLZ_LEVEL_BALANCED         =  2,  /* default classic */
    MINLZ_LEVEL_SMALLEST         =  3,  /* best classic ratio */

    /* SIMD blocks (format v1.1+) — better ratio + much faster decode
       on AVX2/AVX-512/NEON when blocks are ≥ ~64 KiB */
    MINLZ_LEVEL_SUPER_FAST_SIMD  =  4,
    MINLZ_LEVEL_FASTEST_SIMD     =  5,
    MINLZ_LEVEL_BALANCED_SIMD    =  6,
    MINLZ_LEVEL_SMALLEST_SIMD    =  7,

    /* SIMD + delta literals (mainly useful for binary / numeric data) */
    MINLZ_LEVEL_SUPER_FAST_SIMD_DELTA = 260,
    MINLZ_LEVEL_FASTEST_SIMD_DELTA    = 261,
    MINLZ_LEVEL_BALANCED_SIMD_DELTA   = 262
} minlz_level;

/** Maximum uncompressed block size (8 MiB). */
#define MINLZ_MAX_BLOCK_SIZE  (8u * 1024u * 1024u)

/* ------------------------------------------------------------------ */
/*  Utility                                                           */
/* ------------------------------------------------------------------ */

/**
 * Return the maximum possible size of a compressed block for an
 * uncompressed source of `src_len` bytes.
 *
 * Returns 0 if src_len > MINLZ_MAX_BLOCK_SIZE.
 * For src_len == 0 the result is 1.
 */
size_t minlz_max_encoded_len(size_t src_len);

/**
 * Return the uncompressed length stored in a MinLZ block header.
 *
 * On success writes the length to *out_len and returns MINLZ_OK.
 * Does not fully validate the block body.
 */
minlz_status minlz_decoded_len(const uint8_t *src, size_t src_len, size_t *out_len);

/**
 * Quick check whether the buffer looks like a MinLZ block
 * (leading tag byte == 0).
 *
 * Returns 1 if it looks like MinLZ, 0 otherwise.
 * Does not guarantee the block is valid.
 */
int minlz_is_minlz(const uint8_t *src, size_t src_len);

/* ------------------------------------------------------------------ */
/*  Encode                                                            */
/* ------------------------------------------------------------------ */

/**
 * Compress `src` into `dst`.
 *
 * - `dst_capacity` must be at least minlz_max_encoded_len(src_len).
 * - On success *dst_len is set to the number of bytes written and
 *   MINLZ_OK is returned.
 * - The function never writes more than dst_capacity bytes.
 *
 * level: one of the MINLZ_LEVEL_* constants.
 */
minlz_status minlz_encode(
    uint8_t       *dst,
    size_t         dst_capacity,
    size_t        *dst_len,          /* out: bytes written */
    const uint8_t *src,
    size_t         src_len,
    minlz_level    level);

/**
 * Try to compress. Identical to minlz_encode except that if the data
 * does not shrink (or is too small to be worth compressing) the
 * function returns MINLZ_OK and sets *dst_len = 0 (dst is left
 * untouched). Useful when you want to store either compressed or
 * raw data and decide later.
 */
minlz_status minlz_try_encode(
    uint8_t       *dst,
    size_t         dst_capacity,
    size_t        *dst_len,
    const uint8_t *src,
    size_t         src_len,
    minlz_level    level);

/* ------------------------------------------------------------------ */
/*  Decode                                                            */
/* ------------------------------------------------------------------ */

/**
 * Decompress a MinLZ block.
 *
 * - Call minlz_decoded_len() first (or allocate MINLZ_MAX_BLOCK_SIZE)
 *   to size the destination buffer.
 * - On success *dst_len is set to the number of uncompressed bytes
 *   written and MINLZ_OK is returned.
 * - Handles both classic and SIMD blocks.
 */
minlz_status minlz_decode(
    uint8_t       *dst,
    size_t         dst_capacity,
    size_t        *dst_len,
    const uint8_t *src,
    size_t         src_len);

/* ------------------------------------------------------------------ */
/*  Convenience – allocate on the heap (caller must free)             */
/* ------------------------------------------------------------------ */

/**
 * Compress and return a newly allocated buffer.
 * On success *out points to the compressed data and *out_len is its size.
 * The caller must free(*out) with free() / minlz_free().
 * On error *out is set to NULL.
 */
minlz_status minlz_encode_alloc(
    uint8_t      **out,
    size_t        *out_len,
    const uint8_t *src,
    size_t         src_len,
    minlz_level    level);

/**
 * Decompress and return a newly allocated buffer.
 * Caller must free(*out).
 */
minlz_status minlz_decode_alloc(
    uint8_t      **out,
    size_t        *out_len,
    const uint8_t *src,
    size_t         src_len);

/** Free a buffer returned by the *_alloc functions. */
void minlz_free(void *p);

/* ------------------------------------------------------------------ */
/*  Version / info                                                    */
/* ------------------------------------------------------------------ */

/** Library version string (e.g. "0.1.0"). */
const char *minlz_version(void);

#ifdef __cplusplus
}
#endif

#endif /* MINLZ_H */

