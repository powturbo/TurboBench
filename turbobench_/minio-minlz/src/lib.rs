//! C bindings for the MinLZ block codec (`minio-minlz` / minlz-rs).
//!
//! Build with:
//!   cargo build --release
//! The resulting `libminlz.so` / `libminlz.a` + `include/minlz.h`
//! can be used from any C/C++ program.

use std::os::raw::{c_int, c_void};
use std::ptr;
use std::slice;

use minlz::{
    append_decoded, append_encoded, decoded_len, is_minlz, max_encoded_len, try_encode, Level,
    MAX_BLOCK_SIZE,
};

/* ------------------------------------------------------------------ */
/*  Status codes (must match minlz.h)                                 */
/* ------------------------------------------------------------------ */

pub const MINLZ_OK: c_int = 0;
pub const MINLZ_ERR_INVALID: c_int = -1;
pub const MINLZ_ERR_TOO_LARGE: c_int = -2;
pub const MINLZ_ERR_CORRUPT: c_int = -3;
pub const MINLZ_ERR_BUFFER: c_int = -4;
pub const MINLZ_ERR_INTERNAL: c_int = -5;

fn map_err(e: minlz::Error) -> c_int {
    use minlz::Error::*;
    match e {
        TooLarge => MINLZ_ERR_TOO_LARGE,
        InvalidLevel => MINLZ_ERR_INVALID,
        Corrupt(_) => MINLZ_ERR_CORRUPT,
        _ => MINLZ_ERR_INTERNAL,
    }
}

fn level_from_i32(v: i32) -> Result<Level, c_int> {
    Level::try_from(v).map_err(|_| MINLZ_ERR_INVALID)
}

/* ------------------------------------------------------------------ */
/*  Utility                                                           */
/* ------------------------------------------------------------------ */

/// Maximum encoded length for a source of `src_len` bytes.
/// Returns 0 when `src_len > MAX_BLOCK_SIZE`.
#[no_mangle]
pub extern "C" fn minlz_max_encoded_len(src_len: usize) -> usize {
    max_encoded_len(src_len).unwrap_or(0)
}

/// Read the uncompressed length from a block header.
#[no_mangle]
pub unsafe extern "C" fn minlz_decoded_len(
    src: *const u8,
    src_len: usize,
    out_len: *mut usize,
) -> c_int {
    if src.is_null() || out_len.is_null() {
        return MINLZ_ERR_INVALID;
    }
    let src = slice::from_raw_parts(src, src_len);
    match decoded_len(src) {
        Ok(n) => {
            *out_len = n;
            MINLZ_OK
        }
        Err(e) => map_err(e),
    }
}

/// Quick heuristic: does the buffer look like a MinLZ block?
#[no_mangle]
pub unsafe extern "C" fn minlz_is_minlz(src: *const u8, src_len: usize) -> c_int {
    if src.is_null() || src_len == 0 {
        return 0;
    }
    let src = slice::from_raw_parts(src, src_len);
    match is_minlz(src) {
        Ok(Some(_)) => 1,
        _ => 0,
    }
}

/* ------------------------------------------------------------------ */
/*  Encode                                                            */
/* ------------------------------------------------------------------ */

#[no_mangle]
pub unsafe extern "C" fn minlz_encode(
    dst: *mut u8,
    dst_capacity: usize,
    dst_len: *mut usize,
    src: *const u8,
    src_len: usize,
    level: i32,
) -> c_int {
    if dst.is_null() || dst_len.is_null() || (src.is_null() && src_len != 0) {
        return MINLZ_ERR_INVALID;
    }
    if src_len > MAX_BLOCK_SIZE {
        return MINLZ_ERR_TOO_LARGE;
    }

    let lvl = match level_from_i32(level) {
        Ok(l) => l,
        Err(e) => return e,
    };

    let src = if src_len == 0 {
        &[][..]
    } else {
        slice::from_raw_parts(src, src_len)
    };

    let needed = match max_encoded_len(src_len) {
        Some(n) => n,
        None => return MINLZ_ERR_TOO_LARGE,
    };
    if dst_capacity < needed {
        return MINLZ_ERR_BUFFER;
    }

    // Encode into a temporary Vec then copy (avoids unsafe writes into
    // the caller buffer while the encoder is still running).
    let mut tmp = Vec::with_capacity(needed);
    if let Err(e) = append_encoded(&mut tmp, src, lvl) {
        return map_err(e);
    }

    if tmp.len() > dst_capacity {
        return MINLZ_ERR_BUFFER;
    }

    ptr::copy_nonoverlapping(tmp.as_ptr(), dst, tmp.len());
    *dst_len = tmp.len();
    MINLZ_OK
}

#[no_mangle]
pub unsafe extern "C" fn minlz_try_encode(
    dst: *mut u8,
    dst_capacity: usize,
    dst_len: *mut usize,
    src: *const u8,
    src_len: usize,
    level: i32,
) -> c_int {
    if dst.is_null() || dst_len.is_null() || (src.is_null() && src_len != 0) {
        return MINLZ_ERR_INVALID;
    }
    if src_len > MAX_BLOCK_SIZE {
        return MINLZ_ERR_TOO_LARGE;
    }

    let lvl = match level_from_i32(level) {
        Ok(l) => l,
        Err(e) => return e,
    };

    let src = if src_len == 0 {
        &[][..]
    } else {
        slice::from_raw_parts(src, src_len)
    };

    let needed = match max_encoded_len(src_len) {
        Some(n) => n,
        None => return MINLZ_ERR_TOO_LARGE,
    };
    if dst_capacity < needed {
        return MINLZ_ERR_BUFFER;
    }

    let mut tmp = Vec::with_capacity(needed);
    match try_encode(&mut tmp, src, lvl) {
        Ok(true) => {
            if tmp.len() > dst_capacity {
                return MINLZ_ERR_BUFFER;
            }
            ptr::copy_nonoverlapping(tmp.as_ptr(), dst, tmp.len());
            *dst_len = tmp.len();
            MINLZ_OK
        }
        Ok(false) => {
            *dst_len = 0;
            MINLZ_OK
        }
        Err(e) => map_err(e),
    }
}

/* ------------------------------------------------------------------ */
/*  Decode                                                            */
/* ------------------------------------------------------------------ */

#[no_mangle]
pub unsafe extern "C" fn minlz_decode(
    dst: *mut u8,
    dst_capacity: usize,
    dst_len: *mut usize,
    src: *const u8,
    src_len: usize,
) -> c_int {
    if dst.is_null() || dst_len.is_null() || src.is_null() {
        return MINLZ_ERR_INVALID;
    }

    let src = slice::from_raw_parts(src, src_len);

    let needed = match decoded_len(src) {
        Ok(n) => n,
        Err(e) => return map_err(e),
    };
    if needed > dst_capacity {
        return MINLZ_ERR_BUFFER;
    }

    let mut tmp = Vec::with_capacity(needed);
    if let Err(e) = append_decoded(&mut tmp, src) {
        return map_err(e);
    }

    if tmp.len() > dst_capacity {
        return MINLZ_ERR_BUFFER;
    }

    ptr::copy_nonoverlapping(tmp.as_ptr(), dst, tmp.len());
    *dst_len = tmp.len();
    MINLZ_OK
}

/* ------------------------------------------------------------------ */
/*  Allocating helpers                                                */
/* ------------------------------------------------------------------ */

#[no_mangle]
pub unsafe extern "C" fn minlz_encode_alloc(
    out: *mut *mut u8,
    out_len: *mut usize,
    src: *const u8,
    src_len: usize,
    level: i32,
) -> c_int {
    if out.is_null() || out_len.is_null() || (src.is_null() && src_len != 0) {
        return MINLZ_ERR_INVALID;
    }
    *out = ptr::null_mut();
    *out_len = 0;

    if src_len > MAX_BLOCK_SIZE {
        return MINLZ_ERR_TOO_LARGE;
    }

    let lvl = match level_from_i32(level) {
        Ok(l) => l,
        Err(e) => return e,
    };

    let src = if src_len == 0 {
        &[][..]
    } else {
        slice::from_raw_parts(src, src_len)
    };

    let mut tmp = Vec::new();
    if let Err(e) = append_encoded(&mut tmp, src, lvl) {
        return map_err(e);
    }

    let len = tmp.len();
    let ptr = tmp.as_mut_ptr();
    std::mem::forget(tmp); // ownership transferred to C

    *out = ptr;
    *out_len = len;
    MINLZ_OK
}

#[no_mangle]
pub unsafe extern "C" fn minlz_decode_alloc(
    out: *mut *mut u8,
    out_len: *mut usize,
    src: *const u8,
    src_len: usize,
) -> c_int {
    if out.is_null() || out_len.is_null() || src.is_null() {
        return MINLZ_ERR_INVALID;
    }
    *out = ptr::null_mut();
    *out_len = 0;

    let src = slice::from_raw_parts(src, src_len);

    let mut tmp = Vec::new();
    if let Err(e) = append_decoded(&mut tmp, src) {
        return map_err(e);
    }

    let len = tmp.len();
    let ptr = tmp.as_mut_ptr();
    std::mem::forget(tmp);

    *out = ptr;
    *out_len = len;
    MINLZ_OK
}

/// Free a buffer returned by minlz_encode_alloc / minlz_decode_alloc.
///
/// The buffer was allocated by Rust's global allocator (the system
/// allocator).  We release it with the system free().
#[no_mangle]
pub unsafe extern "C" fn minlz_free(p: *mut c_void) {
    if !p.is_null() {
        extern "C" {
            fn free(p: *mut c_void);
        }
        free(p);
    }
}

/* ------------------------------------------------------------------ */
/*  Version                                                           */
/* ------------------------------------------------------------------ */

#[no_mangle]
pub extern "C" fn minlz_version() -> *const i8 {
    b"0.1.0\0".as_ptr() as *const i8
}
