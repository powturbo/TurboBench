# minlz-c — C bindings for MinLZ (minio/minlz-rs)

Thin, safe C FFI for the **block** codec of [minio/minlz-rs](https://github.com/minio/minlz-rs)
(crate `minio-minlz` on crates.io).

Streaming (`Writer` / `Reader`) is not exposed yet; the block API is the
simplest and most useful surface for C and covers the vast majority of
use-cases where you compress independent chunks ≤ 8 MiB.

## API overview

| Function | Purpose |
|----------|---------|
| `minlz_max_encoded_len` | Worst-case compressed size |
| `minlz_decoded_len`     | Uncompressed size from header |
| `minlz_is_minlz`        | Quick “looks like MinLZ?” check |
| `minlz_encode`          | Compress into a provided buffer |
| `minlz_try_encode`      | Compress only if it shrinks |
| `minlz_decode`          | Decompress into a provided buffer |
| `minlz_encode_alloc`    | Compress → newly allocated buffer |
| `minlz_decode_alloc`    | Decompress → newly allocated buffer |
| `minlz_free`            | Free a buffer returned by `*_alloc` |

All functions return a `minlz_status` (0 = success).  
Levels match the Go / Rust API (`MINLZ_LEVEL_BALANCED = 2`, SIMD levels 4-7, etc.).

See `include/minlz.h` for the full documentation of every function.

## Build the library

Requires a recent Rust toolchain (MSRV of minio-minlz is currently 1.89).

```bash
cd minlz-c
cargo build --release
```

This produces:

- `target/release/libminlz.so`   (or `.dylib` / `.dll`)
- `target/release/libminlz.a`
- `include/minlz.h`

## Use from C

```c
#include "minlz.h"

/* compress */
size_t max = minlz_max_encoded_len(src_len);
uint8_t *dst = malloc(max);
size_t dst_len = 0;
minlz_status st = minlz_encode(dst, max, &dst_len,
                               src, src_len, MINLZ_LEVEL_BALANCED);
if (st != MINLZ_OK) { /* handle error */ }

/* decompress */
size_t uncomp_len = 0;
minlz_decoded_len(dst, dst_len, &uncomp_len);
uint8_t *out = malloc(uncomp_len);
size_t out_len = 0;
st = minlz_decode(out, uncomp_len, &out_len, dst, dst_len);
```

### Compile a program

```bash
# shared library
gcc -O2 -Iinclude your.c -Ltarget/release -lminlz -lpthread -ldl -lm -o your

# static library
gcc -O2 -Iinclude your.c target/release/libminlz.a \
    -lpthread -ldl -lm -o your
```

On macOS you may also need `-framework Security` or similar depending on the
Rust stdlib version; the linker will tell you.

## Example

```bash
cargo build --release
cd examples
gcc -O2 -I../include example.c \
    -L../target/release -lminlz -lpthread -ldl -lm -o example
LD_LIBRARY_PATH=../target/release ./example
```

You should see a successful round-trip with both the classic and SIMD levels.

## Notes / limitations

- **Block size limit**: 8 MiB uncompressed (`MINLZ_MAX_BLOCK_SIZE`). Larger
  data must be split into blocks (or use the streaming API from Rust/Go).
- **No streaming yet**: `stream::Writer` / `Reader` / multi-threaded writers
  and the index/seek facilities are not exposed. They can be added later
  with opaque handles if needed.
- **Memory**: The binding currently encodes/decodes through a temporary
  Rust `Vec` and then copies. This is safe and simple; a zero-copy path
  that writes directly into the caller buffer is possible but more
  invasive.
- **Thread safety**: All functions are pure (no global mutable state) and
  can be called concurrently from multiple threads.
- **License**: Apache-2.0 (same as upstream minlz-rs). The SIMD histogram
  kernel inside the Rust crate also carries an MIT notice.

## Levels quick reference

| Constant | Value | Notes |
|----------|-------|-------|
| `MINLZ_LEVEL_SUPER_FAST` | -1 | classic, extreme speed |
| `MINLZ_LEVEL_FASTEST` | 1 | classic |
| `MINLZ_LEVEL_BALANCED` | 2 | classic **default** |
| `MINLZ_LEVEL_SMALLEST` | 3 | classic best ratio |
| `MINLZ_LEVEL_SUPER_FAST_SIMD` | 4 | SIMD, fastest |
| `MINLZ_LEVEL_FASTEST_SIMD` | 5 | SIMD |
| `MINLZ_LEVEL_BALANCED_SIMD` | 6 | SIMD (mz default) |
| `MINLZ_LEVEL_SMALLEST_SIMD` | 7 | SIMD best ratio |
| `*_SIMD_DELTA` | 260-262 | SIMD + delta literals |

SIMD blocks require a decoder that understands format v1.1 (this binding does).
Classic levels are readable by every MinLZ implementation.
