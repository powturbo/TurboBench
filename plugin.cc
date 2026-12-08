/**
    Copyright (C) powturbo 2013-2026
    GPL v2 License

    This program is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 2 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License along
    with this program; if not, write to the Free Software Foundation, Inc.,
    51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.

    - homepage : https://sites.google.com/site/powturbo/
    - github   : https://github.com/powturbo
    - twitter  : https://twitter.com/powturbo
    - email    : powturbo [_AT_] gmail [_DOT_] com
**/
//     TurboBench: plugin.cc - compressor plugins
#include <cstdlib>
#include <cstddef>
#include <atomic>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "turbobench_/conf.h"
#include "turbobench_/cpu.h"
#include "plugin.h"

enum {
#define _MEMCPY 1
 P_LMCPY,   // must be 0
 P_MCPY,    // must be 1
 P_NOP,     // must be 2  
#ifndef _ACEAPEX
#define _ACEAPEX 0
#endif
 P_ACE,
 P_ACECUDA,

#ifndef _AOCL
#define _AOCL 0
#endif
 P_AOCL_LZ4,
 P_AOCL_LZ4HC,
 P_AOCL_LZMA,
 P_AOCL_BZIP2,
 P_AOCL_SNAPPY,
 P_AOCL_ZLIB,
 P_AOCL_ZSTD,
#ifndef _AOM
#define _AOM 0
#endif
 P_AOM,
#ifndef _AXZ
#define _AXZ 0
#endif
 P_AXZ,
 
#ifndef _BCM
#define _BCM 0
#endif
 P_BCM,
 P_BCMEC,
#ifndef _BLARIS
#define _BLARIS 0
#endif
 P_BLARIS,
#ifndef _BLAZE
#define _BLAZE 0
#endif
 P_BLAZE,
#ifndef _BPC
#define _BPC 0
#endif
 P_BPC,
#ifndef _BRIEFLZ
#define _BRIEFLZ 0
#endif
 P_BRIEFLZ,
#ifndef _BROTLI
#define _BROTLI 0
#endif
 P_BROTLI,
#ifndef _BZ2_NG
#define _BZ2_NG 0
#endif
 P_BZ2_NG, 
#ifndef _BZIP2
#define _BZIP2 0
#endif
 P_BZIP2, 
#ifndef _BZIP3
#define _BZIP3 0
#endif
 P_BZIP3, 
#ifndef _CHAMELEON
#define _CHAMELEON 0
#endif

 P_CHAMELEON,
#ifndef _BLOSC
#define _BLOSC 0
#endif
 P_BLOSC_LZ,
 P_BLOSC_LZ4,
 P_BLOSC_LZ4HC,
 P_BLOSC_ZLIB,
 P_BLOSC_ZSTD,

#ifndef _CRES
#define _CRES 0
#endif
 P_CRLZP,
#ifndef _CSC
#define _CSC 0
#endif
 P_CSC,
#ifndef _CLICKHOUSE
#define _CLICKHOUSE 0
#endif
 P_CLICKHOUSE,
 
#ifndef _DAALA
#define _DAALA 0
#endif
 P_DAALA,
#ifndef _DENSITY
#define _DENSITY 0
#endif
 P_DENSITY,
#ifndef _DOBOZ
#define _DOBOZ 0
#endif
 P_DOBOZ,
#ifndef _FASTLZ
#define _FASTLZ 0
#endif

 P_FASTLZ,
#ifndef _FLZMA2
#define _FLZMA2 0
#endif
 P_FLZMA2,

#ifndef _GIPFELI
#define _GIPFELI 0
#endif
 P_GIPFELI,
#ifndef _GLZA
#define _GLZA 0
#endif
 P_GLZA,

#ifndef _GLYD
#define _GLYD 0
#endif
 P_GLYD,
 P_GLYDP,

#ifndef _HEATSHRINK
#define _HEATSHRINK 0
#endif
 P_HEATSHRINK,

#ifndef _TURBOPFOR
#define _TURBOPFOR 0
#endif
 P_IC,
#ifndef _IGUANA
#define _IGUANA 0
#endif
 P_IGUANA,
#ifndef _ISA_L
#define _ISA_L 0
#endif
 P_ISA_L,

#ifndef _KANZI
#define _KANZI 0
#endif
 P_KANZI,
 
#ifndef _LIBBSC
#define _LIBBSC 0
#endif
 P_LIBBSC,
 P_LIBBSCC,   //QLFC
 P_ST,        //st 
 P_LIBBSCBWT, //bwt
 P_LIBBSCLZP,
#ifndef _DIVBWT
#define _DIVBWT 0
#endif
 P_DIVBWT,    //bwt
#ifndef _LIB
#define _LIB 0
#endif
 P_LIB, 
#ifndef _LIBDEFLATE
#define _LIBDEFLATE 0
#endif
 P_LIBDEFLATE, 
#ifndef _LIBLZF
#define _LIBLZF 0
#endif
 P_LIBLZF,
#ifndef _LIBLZG
#define _LIBLZG 0
#endif
 P_LIBLZG,

#ifndef _LZRAVEN
#define _LZRAVEN 0
#endif
 P_LZRAVEN,
 
#ifndef _LZ4
#define _LZ4 0
#endif
 P_LZ4,
#ifndef _LZ0
#define _LZ0 0
//#define _ZX0 0
#endif
 P_LZ0,
#ifndef _ZX0
#define _ZX0 0
#endif
 P_ZX0,
#ifndef _LZ4ULTRA
#define _LZ4ULTRA 0
#endif
 P_LZ4ULTRA,
#ifndef _LZAV
#define _LZAV 0
#endif
 P_LZAV,
#ifndef _LZFSE
#define _LZFSE 0
#endif
 P_LZFSE,
#ifndef _LZFSEA
#define _LZFSEA 0
#endif
 P_LZFSEA,
#ifndef _LZHAM
#define _LZHAM 0
#endif
 P_LZHAM,
#ifndef _LIZARD
#define _LIZARD 0
#endif
 P_LIZARD,
#ifndef _LZJODY
#define _LZJODY 0
#endif
 P_LZJODY,
#ifndef _LZLIB
#define _LZLIB 0
#endif
 P_LZLIB,
#ifndef _LZMA
#define _LZMA 0
#endif
 P_LZMA,
#ifndef _LZMAT
#define _LZMAT 0
#endif
 P_LZMAT,
#ifndef _LZO
#define _LZO 0
#endif
 P_LZO1b, P_LZO1c, P_LZO1f, P_LZO1x, P_LZO1y, P_LZO1z, P_LZO2a,
#ifndef _LZOMA
#define _LZOMA 0
#endif
 P_LZOMA,
#ifndef _LZSA
#define _LZSA 0
#endif
 P_LZSA,
#ifndef _LZSSE
#define _LZSSE 0
#endif
 P_LZSSE2,
 P_LZSSE4,
 P_LZSSE8,

#ifndef _MBROTLI
#define _MBROTLI 0
#endif
 P_MBROTLI,
#ifndef _MEMLZ
#define _MEMLZ 0
#endif
 P_MEMLZ,
#ifndef _MINIZ
#define _MINIZ 0
#endif
 P_MINIZ,
#ifndef _MINLZ
#define _MINLZ 0
#endif
 P_MINLZ,
#ifndef _MINLZRS
#define _MINLZRS 0
#endif
 P_MINLZRS,
#ifndef _MINLZC
#define _MINLZC 0
#endif
 P_MINLZC,
#ifndef _CH
#define _CH 0
#endif
 P_MINLZCH,
 P_LZ4CH,
 P_LZMACH,
#ifndef _MISA77
#define _MISA77 0
#endif
 P_MISA77,
#ifndef _MSCOMPRESS
#define _MSCOMPRESS 0
#endif
 P_MSCOMPRESS,
#ifndef _MWLZ
#define _MWLZ 0
#endif
 P_MWLZ,
#ifndef _MZIP
#define _MZIP 0
#endif
 P_MZIP,
#ifndef _MZSTD
#define _MZSTD 0
#endif
 P_MZSTD,

#ifndef _NZ1
#define _NZ1 0
#endif
 P_NZ1,

#ifndef _OPENZL
#define _OPENZL 0
#endif
 P_OPENZL_U8,
 P_OPENZL_I8,
 P_OPENZL_U16,
 P_OPENZL_I16,
 P_OPENZL_U32,
 P_OPENZL_I32,
 P_OPENZL_U64,
 P_OPENZL_I64,
 P_OPENZL_SERIAL,
 P_OPENZL_GENERIC,
 P_OPENZL_ZSTD,
 P_OPENZL_LZ4,
 P_OPENZL_TP,
#ifndef _OZLCSV
#define _OZLCSV 0
#endif
 P_OPENZL_CSV,

#ifndef _ORZ
#define _ORZ 0
#endif
 P_ORZ,

#ifndef _PCODEC
#define _PCODEC 0
#endif
 P_PCODECI8,
 P_PCODECU8,
 P_PCODECI16,
 P_PCODECU16,
 P_PCODECF16,
 P_PCODECI32,
 P_PCODECU32,
 P_PCODECF32,
 P_PCODECI64,
 P_PCODECU64,
 P_PCODECF64,
#ifndef _PITHY
#define _PITHY 0
#endif
 P_PITHY,
#ifndef _PYSAP
#define _PYSAP 0
#endif
 P_PYSAP,
#ifndef _PULSAR
#define _PULSAR 0
#endif
 P_PULSAR,
 
#ifndef _QUICKLZ
#define _QUICKLZ 0
#endif
 P_QUICKLZ,
 
#ifndef _SHRINKER
#define _SHRINKER 0
#endif
 P_SHRINKER,
#ifndef _FIRETRAIL
#define _FIRETRAIL 0
#endif
 P_FIRETRAIL,
#ifndef _LIBSLZ
#define _LIBSLZ 0
#endif
 P_LIBSLZ,
 
#ifndef _OODLE 
#define _OODLE 0
#endif
#ifndef _OODLE_EC 
#define _OODLE_EC 0
#endif
 P_OODLE_HUF,
 P_OODLE_ANS,
#ifndef _OODLESRC 
#define _OODLESRC 0
#endif
 P_OODLE,
 
#ifndef _SHOCO
#define _SHOCO 0
#endif
 P_SHOCO,
#ifndef _SMAZ
#define _SMAZ 0
#endif
 P_SMAZ,
#ifndef _SNAPPY
#define _SNAPPY 0
#endif
 P_SNAPPY,
#ifndef _SNAPPY_C
#define _SNAPPY_C 0
#endif
 P_SNAPPY_C,
#ifndef _SMALLZ4
#define _SMALLZ4 0
#endif
 P_SMALLZ4,
#ifndef _SZSTD
#define _SZSTD 0
#endif
 P_SZSTD,

#ifndef _TAMP
#define _TAMP 0
#endif
 P_TAMP,
#ifndef _TCOBS
#define _TCOBS 0
#endif
 P_TCOBS,
#ifndef _TINYUZ
#define _TINYUZ 0
#endif
 P_TINYUZ,
#ifndef _TORNADO
#define _TORNADO 0
#endif
 P_TORNADO,
#ifndef _TOVYCT
#define _TOVYCT 0
#endif
 P_TOVYCT,
#ifndef _TSQ
#define _TSQ 0
#endif
 P_TSQ,
 
#ifndef _UNISHOX2
#define _UNISHOX2 0
#endif
 P_UNISHOX2,
#ifndef _UNISHOX3
#define _UNISHOX3 0
#endif
 P_UNISHOX3,

#ifndef _VELO
#define _VELO 0
#endif
 P_VELO,
 
#ifndef _WFLZ
#define _WFLZ 0
#endif
 P_WFLZ,
 
#ifndef _WZIP
#define _WZIP 0
#endif
 P_WLZ4,
 P_WLZ4FAST,
 P_WLZ4HC,
 P_WZIP,
 
#ifndef _YALZ77
#define _YALZ77 0
#endif
 P_YALZ77,
#ifndef _YAPPY
#define _YAPPY 0
#endif
 P_YAPPY,
 
#ifndef _ZLIB
#define _ZLIB 0
#endif
 P_ZLIB,
 P_ZRLE,
 P_ZLIBH,
#ifndef _ZLIB_NG
#define _ZLIB_NG 0
#endif
 P_ZLIB_NG,
#ifndef _ZLIB_RS
#define _ZLIB_RS 0
#endif
 P_ZLIB_RS,
#ifndef _ZLIB_TURBO
#define _ZLIB_TURBO 0
#endif
 P_ZLIB_TURBO,
#ifndef _ZLING
#define _ZLING 0
#endif
 P_ZLING,
#ifndef _ZOPFLI
#define _ZOPFLI 0
#endif
 P_ZOPFLI,
#ifndef _ZPAQ
#define _ZPAQ 0
#endif
 P_ZPAQ,
#ifndef _ZSTD
#define _ZSTD 0
#endif
 P_ZSTD,
#ifndef _FSE
#define _FSE 0
#endif
 P_FSE,
#ifndef _FSEHUF
#define _FSEHUF 0
#endif 
 P_FSEH,
#ifndef _XZ
#define _XZ 0
#endif
 P_XZ,
#ifndef _ZXC
#define _ZXC 0
#endif
 P_ZXC,
  // --------- Encoding -------------------
#ifndef _TURBORLE
#define _TURBORLE 0
#endif
 P_RLES,
 P_RLET,

#ifndef _MRLE
#define _MRLE 0
#endif
 P_RLEM,
 
#ifndef _HRLE
#define _HRLE 0
#endif
 P_HRLE,
 P_HRLESH,
 P_HRLEMMTF,
 P_HRLEXMMTF,
 P_HRLELE,
 P_HRLEM,
 P_HRLEU,
  //---------- Transform ------------------

#ifndef _BRC
#define _BRC 0
#endif
 P_BRC,
  // --------- Entropy coders -------------

#ifndef _FASTAC
#define _FASTAC 0
#endif
 P_FASTAC,
#ifndef _FASTARI
#define _FASTARI 0
#endif
 P_FASTARI,
#ifndef _FASTHF
#define _FASTHF 0
#endif
 P_FASTHF,
#ifndef _FREQTAB
#define _FREQTAB 0
#endif
 P_FREQTAB,
#ifndef _FSC
#define _FSC 0
#endif
 P_FSC,
#ifndef _FPC
#define _FPC 0
#endif
 P_FPC,
#ifndef _FQZ0
#define _FQZ0 0
#endif
 P_FQZ0,
#ifndef _JAC
#define _JAC 0
#endif
 P_JAC,
#ifndef _FPAQC
#define _FPAQC 0
#endif
 P_FPAQC,
#ifndef _MARLIN
#define _MARLIN 0
#endif
 P_MARLIN,
#ifndef _NIBRANS
#define _NIBRANS 0
#endif
 P_NIBRANS,
#ifndef _PPMDEC
#define _PPMDEC 0
#endif
 P_PPMDEC,
#ifndef _RECIPARITH
#define _RECIPARITH 0
#endif
 P_RECIPARITH,      
#ifndef _RGC
#define _RGC 0
#endif
 P_RGC,
#ifndef _SHRC
#define _SHRC 0
#endif
 P_SHRC,
#ifndef _VECRC
#define _VECRC 0
#endif
 P_SHRCV,
#ifndef _SUBOTIN
#define _SUBOTIN 0
#endif
 P_SUBOTIN,
#ifndef _SSERC
#define _SSERC 0
#endif
 P_SSERC,
#ifndef _GANS
#define _GANS 0
#endif
 P_GANSR,
 P_GANSW,
#ifndef _POLHF
#define _POLHF 0
#endif
 P_POLHF,
 P_TORNADOHF,
#ifndef _TURBORC
#define _TURBORC 0
#define _BWTSATAN 0
#else
#define _BWTSATAN 1
#endif
 P_TURBORC,
 P_BWTSATAN,

#ifndef _XPACK
#define _XPACK 0
#endif
 P_XPACK,
#ifndef _PIVCOHUF
#define _PIVCOHUF 0
#endif
 P_PIVCOHUF,          // PivCo-Huffman (ph/pha)
#ifndef _PHAZ
#define _PHAZ 0
#endif
 P_PHAZ,              // PHAZ: PivCo-Huffman entropy transplant onto zstd
 P_MYCODEC, // User plugin
  #ifdef _LZ
#include "../lz/x/beplug.h"
  #endif
};

#ifdef __cplusplus
#define EXTERN_C_BEGIN  extern "C" {
#define EXTERN_C_END    }
#else
#define EXTERN_C_BEGIN
#define EXTERN_C_END
#endif
//----------------------------------------------Include --------------------------------------------------------------------------------
//--- A ----------------------------------------
  #if _ACEAPEX
#include "aceapex/src/aceapex.h"
  #endif

  #if _AOCL
#include "aocl-compression/api/aocl_compression.h"
static aocl_compression_desc aocl;
#define AOCL_CODEC(codec, lev) (aocl_compression_type)(((codec == P_AOCL_LZ4 && lev>0)?P_AOCL_LZ4HC:codec) - P_AOCL_LZ4)
  #endif

  #if _AOM
#include "EC/aom_/aom.h"
  #endif

  #if _AXZ
#include "axz/c/include/axz.h"
  #endif

//--- B ---------------------------------------
  #if _BCM
#include "turbobench_/bcm/bcm.h"
  #endif

  #if _BLARIS
#include "turbobench_/blaris/blaris_tb.h"
  #endif

  #if _BLAZE
#define BLAZE_IMPLEMENTATION
#include "Blaze/blaze.h"
  #endif

  #if _BPC
#include "BitPlaneComp/src/BPCompressor.hh"
  #endif

  #if _BRC
#include "Behemoth-Rank-Coding/brc.hpp"
int vsrc_forwards(unsigned char * src, unsigned char * dst, size_t src_size);
int vsrc_reverse(unsigned char * src, unsigned char * dst, size_t src_size);
  #endif

  #if _BRIEFLZ
#include "brieflz/include/brieflz.h"
  #endif

  #if _BROTLI
#include "brotli/c/include/brotli/encode.h"
#include "brotli/c/include/brotli/decode.h"
#include "brotli/c/common/version.h"
  #endif

  #if _BZIP2
#include "bzip2/bzlib.h"
  #endif
  #if _BZ2_NG
EXTERN_C_BEGIN
//#define BZ_API(func) bz2_ng_##func
//#include "bz2-ng/c/bzlib.h"
#ifdef _WIN32
#   ifdef small
      /* windows.h define small to char */
#      undef small
#   endif
#   ifdef BZ_EXPORT
#   define BZ_API(func) WINAPI func
#   define BZ_EXTERN extern
#   else
   /* import windows dll dynamically */
#   define BZ_API(func) (WINAPI * func)
#   define BZ_EXTERN
#   endif
#else
#   define BZ_API(func) func
#   define BZ_EXTERN extern
#endif
BZ_EXTERN int BZ_API(bz2_ng_BZ2_bzBuffToBuffCompress) ( 
      char*         dest, 
      unsigned int* destLen,
      char*         source, 
      unsigned int  sourceLen,
      int           blockSize100k, 
      int           verbosity, 
      int           workFactor 
   );

BZ_EXTERN int BZ_API(bz2_ng_BZ2_bzBuffToBuffDecompress) ( 
      char*         dest, 
      unsigned int* destLen,
      char*         source, 
      unsigned int  sourceLen,
      int           small, 
      int           verbosity 
   );
BZ_EXTERN const char * BZ_API(bz2_ng_BZ2_bzlibVersion) (
      void
   );
EXTERN_C_END
  #endif

  #if _BZIP3
#include "bzip3/include/libbz3.h"
  #endif

//--- C -----------------------------------------------------------
  #if _BLOSC
#include "c-blosc2/include/blosc2.h"  
#include "c-blosc2/include/blosc2/filters-registry.h"

unsigned blosccomp(unsigned char *in, size_t inlen, unsigned char *out, unsigned outsize, unsigned compcode, int codlev, unsigned esize, int filter0, int filter1, int filter2, int threads, int blocksize) {
  blosc2_schunk schunk;
  schunk.typesize    = esize?esize:1;
  blosc2_cparams cp  = BLOSC2_CPARAMS_DEFAULTS;
        cp.typesize  = esize?esize:1;
        cp.blocksize = blocksize;
        cp.compcode  = compcode;                                                        
        cp.clevel    = codlev;                                                          //blocksize=[1,32768[2,65536][3,131072][4,262144][5,262144][6,524288][7,524288][8,524288][9,1048576]
        cp.nthreads  = threads;
        cp.schunk    = &schunk;
        cp.filters[BLOSC2_MAX_FILTERS - 1] = filter0; //BLOSC_NOFILTER, BLOSC_SHUFFLE, BLOSC_BITSHUFFLE
        cp.filters[BLOSC2_MAX_FILTERS - 2] = filter1; //BLOSC_DELTA, BLOSC_FILTER_BYTEDELTA
        cp.filters[BLOSC2_MAX_FILTERS - 3] = filter2; //BLOSC_TRUNC_PREC                       
      //cp.filters_meta[BLOSC2_MAX_FILTERS - 1] = 0;  // 0 means typesize when using schunks
  blosc2_context *ctx = blosc2_create_cctx(cp);
  int rc = blosc2_compress_ctx(ctx, in, (int)inlen, out, (int)outsize);
  blosc2_free_ctx(ctx);
  return rc;
}

unsigned bloscdecomp(unsigned char *in, size_t inlen, unsigned char *out, unsigned outlen, unsigned esize, int threads) {
  blosc2_schunk schunk;
  schunk.typesize     = esize?esize:1;
  blosc2_dparams   dp          = BLOSC2_DPARAMS_DEFAULTS;
                   dp.schunk   = &schunk;
                   dp.nthreads = threads;
  blosc2_context *ctx = blosc2_create_dctx(dp);
  int rc = blosc2_decompress_ctx(ctx, in, inlen, out, outlen);
  blosc2_free_ctx(ctx);
  return rc;
}   
  #endif

  #if _CLICKHOUSE
#include "Clickhouse/src/Compression/LZ4_decompress_faster.h"  
  #endif

  #if _CRES
#include "Compression-Research/util/libbsc.h"
extern int lzp_cpu_bsc(const unsigned char * input, const unsigned char * inputEnd, unsigned char * output, unsigned char * outputEnd, int hashSize, int minLen);
extern int lzp_cpu_bsc_mod (const unsigned char * input, const unsigned char * inputEnd, unsigned char * output, unsigned char * outputEnd, int hashSize, int minLen);
extern int lzp_cpu_rollhash (const unsigned char * input, const unsigned char * inputEnd, unsigned char * output, unsigned char * outputEnd, int hashSize, int minLen);
  #endif

  #if _CSC
#define __7Z_TYPES_H  
#include "CSC/src/libcsc/csc_enc.h"
#include "CSC/src/libcsc/csc_dec.h"
struct MemISeqInStream {
  ISeqInStream   s;
  unsigned char *in;
  size_t         inlen;
};

struct MemISeqOutStream {
  ISeqOutStream  s;
  unsigned char *out;
  size_t         outlen;
};

static int cscread(MemISeqInStream *si, void *in, size_t *inlen) {
  if(*inlen > si->inlen) *inlen = si->inlen;
  memcpy(in, si->in, *inlen);
  si->in    += *inlen;
  si->inlen -= *inlen;
  return 0;
}

static size_t cscwrite(MemISeqOutStream *so, const void *out, size_t outlen) {
  memcpy(so->out, out, outlen);
  so->out    += outlen;
  so->outlen += outlen;
  return outlen;
}
  #endif

//--- D -----------------------------------------------------------
  #if _DAALA
#include "EC/daala_/daala.h"
  #endif

  #if _DENSITY
EXTERN_C_BEGIN
uintptr_t chameleon_encode(const uint8_t *in, uintptr_t inlen, uint8_t *out, uintptr_t outsize);
uintptr_t chameleon_decode(const uint8_t *in, uintptr_t inlen, uint8_t *out, uintptr_t outsize);
uintptr_t chameleon_safe_encode_buffer_size(uintptr_t size);

uintptr_t cheetah_encode(  const uint8_t *in, uintptr_t inlen, uint8_t *out, uintptr_t outsize);
uintptr_t cheetah_decode(  const uint8_t *in, uintptr_t inlen, uint8_t *out, uintptr_t outsize);
uintptr_t cheetah_safe_encode_buffer_size(uintptr_t size);

uintptr_t lion_encode(     const uint8_t *in, uintptr_t inlen, uint8_t *out, uintptr_t outsize);
uintptr_t lion_decode(     const uint8_t *in, uintptr_t inlen, uint8_t *out, uintptr_t outsize);
uintptr_t lion_safe_encode_buffer_size(uintptr_t size);
EXTERN_C_END
  #endif

  #if _DOBOZ
#include "doboz/Source/Doboz/Compressor.h"
#include "doboz/Source/Doboz/Decompressor.h"
  #endif

//--- F -----------------------------------------------------------
  #if _FASTLZ
#include "FastLZ/fastlz.h"
  #endif

  #if _FLZMA2
#define __LZMA_ENC_H  
#define __LZMA_DEC_H  
#include "fast-lzma2/lzma2_enc.h"
#include "fast-lzma2/lzma2_dec.h"
  #endif

//--- G -----------------------------------------------------------
  #if _GIPFELI
#include "gipfeli/gipfeli.h"
  #endif

  #if _GLZA
#include "GLZA/GLZAcomp.h"
#include "GLZA/GLZAdecode.h"
  #endif

  #if _GLYD
#include "Glyd/include/glyd.h"
  #endif

//--- H -----------------------------------------------------------
  #if _HEATSHRINK
#include "heatshrink/heatshrink_encoder.h"
#include "heatshrink/heatshrink_decoder.h"
#include "turbobench_/heatshrink/heatshrink.h"
  #endif

//--- I -----------------------------------------------------------
  #if _TURBOPFOR
//#include "../ic/include/ic.h"
#include "../ic/lib/include_/vp4.h"
  #endif

  #if _IGUANA
#include "iguana/iguana/encoder.h"
#include "iguana/iguana/decoder.h"
#include "iguana/iguana/output_stream.h"
#include "iguana/iguana/input_stream.h"
#include "iguana/iguana/entropy.h"
#include <stdexcept>
#include <format>   // C++20

#define ENCODER_OVERHEAD 1024
unsigned getMaxCompressedDataSize(unsigned uncompressed_size) { return uncompressed_size + ENCODER_OVERHEAD; }

unsigned IguanaComp(const unsigned char * source, unsigned source_size, unsigned char *dest) {
  iguana::output_stream out;
  out.reserve(source_size + ENCODER_OVERHEAD);

  const iguana::encoder::part part {
    .m_data = reinterpret_cast<const std::uint8_t *>(source),
    .m_size = source_size,       
    .m_entropy_mode = iguana::entropy_mode::ans32,                         // Per-substream entropy stage: 32-way interleaved 8-bit rANS (the reference default).
    .m_encoding = iguana::encoding::iguana,                                // Full Iguana pipeline: LZ structural compression followed by the entropy stage above.
    .m_rejection_threshold = iguana::encoder::default_rejection_threshold, // With a threshold of 1.0 the encoder stores a block (or substream) verbatim whenever compression would not make it smaller, so the output never grows beyond the input by more than the small control header.
  };
  try {
    iguana::encoder encoder;
    encoder.encode(out, part);
  }
  catch (const std::exception & e) {    
    throw std::runtime_error(std::format("Cannot compress with Iguana codec: {}", e.what()));
  }
  const std::size_t compressed_size = out.size();
/*    if (compressed_size > getMaxCompressedDataSize(source_size))
        throw std::runtime_error(std::format("Iguana codec produced {} bytes, which exceeds the reserved size {} for an input of {} bytes",
            compressed_size, getMaxCompressedDataSize(source_size), source_size);*/
  memcpy(dest, out.data(), out.size());
  return static_cast<unsigned>(out.size());
}

unsigned IguanaDecomp(const unsigned char *source, unsigned source_size, unsigned char *dest, unsigned uncompressed_size) {
  iguana::output_stream out;
  out.reserve(uncompressed_size);
  try {
    iguana::decoder decoder;
    iguana::input_stream in(reinterpret_cast<const std::uint8_t *>(source), source_size);
    decoder.decode(out, in);
  }
  catch (const std::exception & e) {
    throw std::runtime_error(std::format("Cannot decompress Iguana-encoded data: {}", e.what()));
  }
  //if (out.size() != uncompressed_size) throw std::runtime_error(std::format("Iguana codec decompressed {} bytes, but {} were expected", out.size(), uncompressed_size);
  memcpy(dest, out.data(), uncompressed_size /*out.size()*/);
  return source_size; //static_cast<unsigned>(out.size());
}
  #endif

  #if _ISA_L
    #ifdef HAVE_IGZIP
#include <isa-l.h>
    #else
#include "isa-l/include/isal_api.h"
#include "isa-l/include/igzip_lib.h"
    #endif
  #endif

//--- K --------------------------------------------------------------
  #if _KANZI
#include "kanzi-cpp/src/types.hpp"
#include "kanzi-cpp/src/InputStream.hpp"
#include "kanzi-cpp/src/OutputStream.hpp"
#include "kanzi-cpp/src/io/CompressedInputStream.hpp"
#include "kanzi-cpp/src/io/CompressedOutputStream.hpp"
#include "kanzi-cpp/src/util/fixedbuf.hpp"
#include "kanzi-cpp/src/api/Decompressor.hpp"

int64_t kanzi_compress(char *inbuf, size_t insize, char *outbuf, size_t outsize, int threads, int lev, size_t bsize) {
  std::string entropy;
  std::string transform;
  kanzi::uint szBlock;
  switch (lev) {
    case  0: transform = "NONE";                      entropy = "NONE";    szBlock = bsize?bsize: 4 * 1024 * 1024; break;
    case  1: transform = "LZX";                       entropy = "NONE";    szBlock = bsize?bsize: 4 * 1024 * 1024; break;
    case  2: transform = "DNA+LZ";                    entropy = "HUFFMAN"; szBlock = bsize?bsize: 4 * 1024 * 1024; break;
    case  3: transform = "TEXT+UTF+PACK+MM+LZX";      entropy = "HUFFMAN"; szBlock = bsize?bsize: 4 * 1024 * 1024; break;
    case  4: transform = "TEXT+UTF+EXE+PACK+MM+ROLZ"; entropy = "NONE";    szBlock = bsize?bsize: 4 * 1024 * 1024; break;
    case  5: transform = "TEXT+UTF+BWT+RANK+ZRLT";    entropy = "ANS0";    szBlock = bsize?bsize: 4 * 1024 * 1024; break;
    case  6: transform = "TEXT+UTF+BWT+SRT+ZRLT";     entropy = "FPAQ";    szBlock = bsize?bsize: 8 * 1024 * 1024; break;
    case  7: transform = "LZP+TEXT+UTF+BWT+LZP";      entropy = "CM";      szBlock = bsize?bsize:16 * 1024 * 1024; break;
    case  8: transform = "EXE+RLT+TEXT+UTF+DNA";      entropy = "TPAQ";    szBlock = bsize?bsize:16 * 1024 * 1024; break;
    case 10: transform = "LZPX+TEXT+UTF+BWT";          entropy = "CM";      szBlock = bsize?bsize:16 * 1024 * 1024; break;
    case  9: transform = "EXE+RLT+TEXT+UTF+DNA";      entropy = "TPAQX";   szBlock = bsize?bsize:32 * 1024 * 1024; break;
    default:  return -1;
  }
  ofixedbuf buf(outbuf, outsize);
  std::iostream os(&buf);                      
  kanzi::CompressedOutputStream cos(os, threads, entropy, transform, szBlock);
  const size_t max_io_size = size_t(1) << 30;
        size_t remaining = insize;
          char *next = inbuf;

  while (remaining > 0) {
    const size_t chunk = std::min(remaining, max_io_size);
     cos.write(next, static_cast<std::streamsize>(chunk));
     next += chunk;
     remaining -= chunk;
  }
  cos.close();
  return cos.getWritten();
}

int64_t kanzi_decompress(char *inbuf, size_t insize, char *outbuf, size_t outsize, int threads) {
  ifixedbuf buf(inbuf, insize);
  std::iostream is(&buf);
  kanzi::CompressedInputStream cis(is, threads);
  const size_t max_io_size = size_t(1) << 30;
        size_t total = 0;

  while (total < outsize) {
    const size_t chunk = std::min(outsize - total, max_io_size);
    cis.read(outbuf + total, static_cast<std::streamsize>(chunk));
    const size_t decoded = static_cast<size_t>(cis.gcount());
    total += decoded;
    if (decoded != chunk)
      break;
  }
  cis.close();
  return total;
}
  #endif

//--- L -------------------------------------------------------  
  #if _LIBBSC
#include "libbsc/libbsc/libbsc.h"
#include "libbsc/libbsc/st/st.h"
#include "libbsc/libbsc/lzp/lzp.h"
  #endif

  #if _LIB
#define SINFL_IMPLEMENTATION
#define SDEFL_IMPLEMENTATION
#include "lib/sdefl.h"
#include "lib/sinfl.h"
  #endif

  #if _LIBDEFLATE
#include "libdeflate/libdeflate.h"
  #endif

  #if _LIBLZG
#include "liblzg/src/include/lzg.h"
  #endif

  #if _LIZARD
#include "lizard/lib/lizard_compress.h"    //v2.0
#include "lizard/lib/lizard_decompress.h"
  #endif

  #if _LZLIB
#include "lzlib/lzlib.h"
#include "turbobench_/lzlib/bbexample.h"
  struct Lzma_options
    {
    int dictionary_size;        /* 4 KiB .. 512 MiB */
    int match_len_limit;        /* 5 .. 273 */
    };
  /* Mapping from gzip/bzip2 style 1..9 compression modes

     to the corresponding LZMA compression modes. */
  const struct Lzma_options option_mapping[] =
    {
    {   65535,  16 },       /* -0 (65535,16 chooses fast encoder) */
    { 1 << 20,   5 },       /* -1 */
    { 3 << 19,   6 },       /* -2 */
    { 1 << 21,   8 },       /* -3 */
    { 3 << 20,  12 },       /* -4 */
    { 1 << 22,  20 },       /* -5 */
    { 1 << 23,  36 },       /* -6 */
    { 1 << 24,  68 },       /* -7 */
    { 3 << 23, 132 },       /* -8 */
    { 1 << 25, 273 } };     /* -9 */
  struct Lzma_options encoder_options;
  #endif

  #if _LZRAVEN
#include "liblzraven/include/lzraven.h"
  #endif

  #if _LZMA
#include "lzma/C/Alloc.h"
#include "lzma/C/LzmaEnc.h"
#include "lzma/C/LzmaDec.h"
#include "lzma/C/7zVersion.h"
  #endif

  #if _ZPAQ
#include "zpaq/libzpaq.h"
void libzpaq::error(const char* msg) {
  fprintf(stderr, "zpaq error: %s\n", msg);
  exit(1);
}

static unsigned char *zin,*zin_,*zout;
#define _putc(_ch_, _out_) *_out_++ = (_ch_)
#define _getc(_in_, _ep_) (_in_<_ep_?*_in_++:-1)

class In: public libzpaq::Reader {
  public:
    int get() { return _getc(zin, zin_); }
} zmemin;

class Out: public libzpaq::Writer {
  public:
    void put(int c) { _putc(c, zout); }
} zmemout;
  #endif

  #if _LZ0
#include "lz0/lz0/lz0dec.h"
#include "lz0/lz0/lz0.h"  
#include "lz0/zx0_compressor/zx0_compress_wrapper.h"  
  #endif

  #if _ZX0
EXTERN_C_BEGIN
#include "lz0/zx0_decompressor/zx0_decompress.h"  
EXTERN_C_END  
  #endif

  #if _LZ4
#include "lz4/lib/lz4.h"
#include "lz4/lib/lz4hc.h"
#include "lz4/lib/lz4frame.h"
  #endif

  #if _LZAV
#include "lzav/lzav.h"  
  #endif

  #if _LZFSE
#include "lzfse/src/lzfse.h"
  #endif

  #if _LZFSEA
#include <compression.h>
  #endif

  #if _LZHAM
#include "lzham_codec_devel/include/lzham.h"
  #endif

  #if _LZMAT
#include "lzmat/lzmat.h"
  #endif

  #if _LZO
#include "lzo/include/lzo/lzo1b.h"
#include "lzo/include/lzo/lzo1c.h"
#include "lzo/include/lzo/lzo1f.h"
#include "lzo/include/lzo/lzo1x.h"
#include "lzo/include/lzo/lzo1y.h"
#include "lzo/include/lzo/lzo1z.h"
#include "lzo/include/lzo/lzo2a.h"
  #endif

  #if _LZOMA
#include "lzoma_/lzoma.h"
  #endif

  #if _LZSS
#include "lzss/lzss.h"
  #endif

  #if _LZSA
#include "lzsa/src/shrink_inmem.h"
#include "lzsa/src/expand_inmem.h"
#define LZSA_FLAG_FAVOR_RATIO    (1<<0)      /**< 1 to compress with the best ratio, 0 to trade some compression ratio for extra decompression speed */
#define LZSA_FLAG_RAW_BLOCK      (1<<1)      /**< 1 to emit raw block */
  #endif

  #if _LZSSE
#include "LZSSE/lzsse2/lzsse2.h"
#include "LZSSE/lzsse4/lzsse4.h"
#include "LZSSE/lzsse8/lzsse8.h"
  #endif

//------  M -------------------------------------
  #if _MBROTLI
#include "mbrotli/mbrotli-ffi/include/mbrotli.h"
  #endif

  #if _MEMLZ
#include "memlz/memlz.h"
  #endif

  #if _MINLZ
#include "turbobench_/minlz/mlz.h"
#define MINLZ_MAX_BLOCK_SIZE (8 << 20)

size_t _mlzcompresslevel(unsigned char *in, size_t inlen, unsigned char *out, size_t outsize, int lev) {
  unsigned char *ip = in, *in_ = in+inlen, *op = out, *out_ = out+inlen; 
  unsigned iplen;
  size_t osize = outsize;
  for(*op++ = 0; ip < in_; ip += iplen) {
    iplen = in_ - ip > MINLZ_MAX_BLOCK_SIZE? MINLZ_MAX_BLOCK_SIZE :  in_ - ip;
    int oplen = mlzcompresslevel(ip, iplen, op+4, osize, lev); 
    if(oplen <= 0 || oplen >= MINLZ_MAX_BLOCK_SIZE) { oplen = MINLZ_MAX_BLOCK_SIZE; memcpy(op+4, ip, MINLZ_MAX_BLOCK_SIZE); }; 
    ctou32(op) = oplen; op += 4 + oplen;   osize -=  4 + oplen;   if(op >= out_) goto e;
  }
  if(op >= out_) { e: *out = 0xff; memcpy(out+1,in,inlen); op = out_+1; }
  return op - out;
}

size_t _mlzdecompress(unsigned char *in, size_t inlen, unsigned char *out, size_t outlen) {
  unsigned char *op = out, *out_ = out+outlen, *ip = in;
  unsigned oplen;
  if(*ip++ == 0xff) { memcpy(out,ip,outlen); return inlen+1; }
  for(; op < out_; op += oplen) {
    oplen = out_ - op > MINLZ_MAX_BLOCK_SIZE? MINLZ_MAX_BLOCK_SIZE :  out_ - op;
    int iplen = ctou32(ip);
    if(iplen == MINLZ_MAX_BLOCK_SIZE) { memcpy(op, ip+4, MINLZ_MAX_BLOCK_SIZE); } 
    else { int rc = mlzdecompress(ip+4, iplen, op, oplen);
      if(rc < 0) { die("ERROR minlz_decode_block "); return 0; }
    } 
    ip += 4 + iplen;
  }
  return ip - in;
}
  #endif

  #if _MINLZRS
#include "turbobench_/minio-minlz/include/minlz.h"
#define MINLZ_MAX_BLOCK_SIZE (8 << 20)

size_t _mlzrscompress(unsigned char *in, size_t inlen, unsigned char *out, size_t outsize, int lev) {
  unsigned char *ip = in, *in_ = in+inlen, *op = out, *out_ = out+inlen; 
  unsigned iplen;
  size_t osize = outsize;
  for(*op++ = 0; ip < in_; ip += iplen) {
    iplen = in_ - ip > MINLZ_MAX_BLOCK_SIZE? MINLZ_MAX_BLOCK_SIZE :  in_ - ip;
    //uint64_t oplen; int32_t rc = minlz_compress(lev, ip, iplen, op+4, osize, &oplen);
    size_t  oplen; minlz_status rc = minlz_encode((uint8_t *)(op+4), osize, &oplen, (const uint8_t *)ip, iplen, (minlz_level)lev);
    if(rc || oplen >= MINLZ_MAX_BLOCK_SIZE) { oplen = MINLZ_MAX_BLOCK_SIZE; memcpy(op+4, ip, MINLZ_MAX_BLOCK_SIZE); }; 
    ctou32(op) = oplen; op += 4 + oplen;   osize -=  4 + oplen;   if(op >= out_) goto e;
  }
  if(op >= out_) { e: *out = 0xff; memcpy(out+1,in,inlen); op = out_+1; }
  return op - out;
}

size_t _mlzrsdecompress(unsigned char *in, size_t inlen, unsigned char *out, size_t outlen) {
  unsigned char *op = out, *out_ = out+outlen, *ip = in;
  unsigned oplen;
  if(*ip++ == 0xff) { memcpy(out,ip,outlen); return inlen+1; }
  for(; op < out_; op += oplen) {
    oplen = out_ - op > MINLZ_MAX_BLOCK_SIZE? MINLZ_MAX_BLOCK_SIZE :  out_ - op;
    int iplen = ctou32(ip);
    if(iplen == MINLZ_MAX_BLOCK_SIZE) { memcpy(op, ip+4, MINLZ_MAX_BLOCK_SIZE); } 
    else { size_t olen; minlz_status rc = minlz_decode((uint8_t *)op, oplen, &olen, (const uint8_t *)(ip+4), iplen);
      //int rc = minlz_decompress(ip+4, iplen, op, oplen);
      if(rc) { die("ERROR _mlzrsdecompress: minlz_decode_block "); return 0; }
    } 
    ip += 4 + iplen;
  }
  return ip - in;
}
  #endif

  #if _CH
//#include "ClickHouse/src/IO/LZMA/LZMA.h"
#include "ClickHouse/src/Compression/MinLZ.h"
#include "ClickHouse/src/Compression/LZ4_compress_faster.h"
#include "ClickHouse/src/Compression/LZ4_decompress_faster.h"

#define MINLZ_MAX_BLOCK_SIZE (8 << 20)
static DB::MinLZ::Scratch scratch;

size_t _mlzchcompress(unsigned char *in, size_t inlen, unsigned char *out, size_t outsize, int lev) {
  unsigned char *ip = in, *in_ = in+inlen, *op = out, *out_ = out+inlen; 
  unsigned iplen;
  size_t osize = outsize;
  for(*op++ = 0; ip < in_; ip += iplen) {
    iplen = in_ - ip > MINLZ_MAX_BLOCK_SIZE? MINLZ_MAX_BLOCK_SIZE :  in_ - ip;
    int oplen = DB::MinLZ::compress((const UInt8 *)ip, iplen, (UInt8 *)(op+4), lev, scratch); 
    if(oplen <= 0 || oplen >= MINLZ_MAX_BLOCK_SIZE) { oplen = MINLZ_MAX_BLOCK_SIZE; memcpy(op+4, ip, MINLZ_MAX_BLOCK_SIZE); }; 
    ctou32(op) = oplen; op += 4 + oplen;   osize -=  4 + oplen;   if(op >= out_) goto e;
  }
  if(op >= out_) { e: *out = 0xff; memcpy(out+1,in,inlen); op = out_+1; }
  return op - out;
}

size_t _mlzchdecompress(unsigned char *in, size_t inlen, unsigned char *out, size_t outlen) {
  unsigned char *op = out, *out_ = out+outlen, *ip = in;
  unsigned oplen;
  if(*ip++ == 0xff) { memcpy(out,ip,outlen); return inlen+1; }
  for(; op < out_; op += oplen) {
    oplen = out_ - op > MINLZ_MAX_BLOCK_SIZE? MINLZ_MAX_BLOCK_SIZE :  out_ - op;
    int iplen = ctou32(ip);
    if(iplen == MINLZ_MAX_BLOCK_SIZE) { memcpy(op, ip+4, MINLZ_MAX_BLOCK_SIZE); }
    else { int rc = DB::MinLZ::decompress((const UInt8 *)(ip+4), iplen, (UInt8 *)op, oplen, scratch);
      if(rc < 0) { die("ERROR minlz_decode_block "); return 0; }
    } 
    ip += 4 + iplen;
  }
  return ip - in;
}
  #endif

  #if _MINLZC
#include "turbobench_/minlz-c/minlz.h"
  #endif

  #if _MINIZ
typedef unsigned long mz_ulong;
extern "C" int mz_compress2(unsigned char *pDest, mz_ulong *pDest_len, const unsigned char *pSource, mz_ulong source_len, int level);
extern "C" int mz_uncompress(unsigned char *pDest, mz_ulong *pDest_len, const unsigned char *pSource, mz_ulong source_len);
  #endif

  #if _MISA77
#include "misa77/include/misa77/misa77.h"
  #endif

  #if _MSCOMPRESS
#include "ms-compress/include/mscomp.h"
  #endif

  #if _MWLZ
#include "mwlz_c/mwlz.h"
  #endif

  #if _MZIP
extern "C" size_t mzip_compress( char *in, size_t inlen, char *out, int lev);
extern "C" size_t mzip_decompress( char *in, size_t inlen, char *out);
  #endif

  #if _MZSTD
#include "mzstd/mzstd-ffi/include/mzstd.h"
  #endif

//------  O -------------------------------------
  #if _ORZ
#include "turbobench_/orz-ffi/include/orz.h"
  #endif

  #if _OPENZL  // Adapted from lzbench
#include "openzl/include/openzl/openzl.h"
#include "openzl/include/openzl/codecs/zl_segmenters.h"
#include "openzl/include/openzl/openzl.h"
#include "openzl/src/openzl/codecs/transpose/decode_transpose_kernel.h"
#include "openzl/src/openzl/codecs/transpose/encode_transpose_kernel.h"
#include "openzl/src/openzl/shared/portability.h"
#define OZL_FORMAT_VERSION    24
#define WINDOWLOG_OPENZL      27
typedef struct {
  ZL_Compressor* cgraph;
  ZL_CCtx *cctx;
  ZL_DCtx *dctx;
} openzl_params_s;

static openzl_params_s *ozl_init_base(size_t insize, size_t level, size_t windowLog) {
  openzl_params_s *params = (openzl_params_s*)malloc(sizeof(openzl_params_s));
  params->cgraph = ZL_Compressor_create();  assert(params->cgraph);
  params->cctx   = ZL_CCtx_create();        assert(params->cctx);
  params->dctx   = ZL_DCtx_create();        assert(params->dctx);
  ZL_Report report = ZL_Compressor_setParameter(params->cgraph, ZL_CParam_formatVersion, OZL_FORMAT_VERSION);
  if(ZL_isError(report)) die("OpenZL initialisation error: %s\n", ZL_Compressor_getErrorContextString(params->cgraph, report));
  return params;
}

static openzl_params_s *ozl_init_serial(size_t insize, size_t level, size_t windowLog) {
  openzl_params_s *params = ozl_init_base(insize, level, windowLog);  
  ZL_Report report = ZL_Compressor_selectStartingGraphID(params->cgraph, ZL_GRAPH_LZ);// ZL_GRAPH_LZ: standard graph for LZ compression, offer performance similar to Zstd. Used for serial data (aka raw bytes).
  if (ZL_isError(report)) printf("OpenZL initialisation error: %s\n", ZL_Compressor_getErrorContextString(params->cgraph, report));
  return params;
}

template <typename TInteger>
static openzl_params_s *ozl_init_integer_t(size_t insize, size_t level, size_t windowLog) {
  openzl_params_s *params = ozl_init_base(insize, level, windowLog);
  ZL_GraphID graph = ZL_GRAPH_FIELD_LZ; // Build a graph to compress signed or unsigned integers (Little Endian). Adapted from OpenZL buildIntProfile() source code in cli/utils/compress_profiles.cpp .
  if (std::is_signed<TInteger>::value) 
    graph = ZL_Compressor_registerStaticGraph_fromNode1o(params->cgraph, ZL_NODE_ZIGZAG, graph);
  
  graph = ZL_Compressor_registerStaticGraph_fromNode1o(params->cgraph, ZL_Node_interpretAsLE(8*sizeof(TInteger)), graph);
  graph = ZL_Compressor_buildNumFromSerialSegmenter(params->cgraph, sizeof(TInteger), 0, graph);

  ZL_Report report = ZL_Compressor_selectStartingGraphID(params->cgraph, graph);
  if (ZL_isError(report)) die("OpenZL initialisation error: %s\n", ZL_Compressor_getErrorContextString(params->cgraph, report));
  return params;
}

template openzl_params_s *ozl_init_integer_t<uint8_t >(size_t insize, size_t level, size_t windowLog);
template openzl_params_s *ozl_init_integer_t<int8_t  >(size_t insize, size_t level, size_t windowLog);
template openzl_params_s *ozl_init_integer_t<uint16_t>(size_t insize, size_t level, size_t windowLog);
template openzl_params_s *ozl_init_integer_t<int16_t >(size_t insize, size_t level, size_t windowLog);
template openzl_params_s *ozl_init_integer_t<uint32_t>(size_t insize, size_t level, size_t windowLog);
template openzl_params_s *ozl_init_integer_t<int32_t >(size_t insize, size_t level, size_t windowLog);
template openzl_params_s *ozl_init_integer_t<uint64_t>(size_t insize, size_t level, size_t windowLog);
template openzl_params_s *ozl_init_integer_t<int64_t >(size_t insize, size_t level, size_t windowLog);

static openzl_params_s *ozl_init_generic(size_t insize, size_t level, size_t windowLog) {
  openzl_params_s *params = ozl_init_base(insize, level, windowLog);
  // ZL_GRAPH_COMPRESS_GENERIC: "default" generic compression suitable for any stream type. Used as a fallback if a compressor does not match the characteristics of the data. Currently corresponds to Zstd level 6.
  ZL_Report report = ZL_Compressor_selectStartingGraphID(params->cgraph, ZL_GRAPH_COMPRESS_GENERIC);
  if (ZL_isError(report)) die("OpenZL initialisation error: %s\n", ZL_Compressor_getErrorContextString(params->cgraph, report));
  return params;
}

static openzl_params_s *ozl_init_zstd(size_t insize, size_t level, size_t windowLog) {
  openzl_params_s *params = ozl_init_base(insize, level, windowLog);  
  ZL_Report report = ZL_Compressor_selectStartingGraphID(params->cgraph, ZL_GRAPH_ZSTD); // ZL_GRAPH_ZSTD: Zstd compression.
  if (ZL_isError(report)) die("OpenZL initialisation error: %s\n", ZL_Compressor_getErrorContextString(params->cgraph, report));
   // Valid compression levels range from -99 (?) to -1 and from 1 to 22. Level 0 requests the default behaviour, which corresponds to level 6.
  report = ZL_Compressor_setParameter(params->cgraph, ZL_CParam_compressionLevel, level);
  if (ZL_isError(report)) {
    printf("OpenZL initialisation error: %s\n", ZL_Compressor_getErrorContextString(params->cgraph, report));
    abort();
  }
  return params;
}

static openzl_params_s *ozl_init_lz4(size_t insize, size_t level, size_t windowLog) {
  openzl_params_s *params = ozl_init_base(insize, level, windowLog);
  ZL_Report report = ZL_Compressor_selectStartingGraphID(params->cgraph, ZL_GRAPH_LZ4); // ZL_GRAPH_LZ4: LZ4 compression.
  if (ZL_isError(report)) die("OpenZL initialisation error: %s\n", ZL_Compressor_getErrorContextString(params->cgraph, report)); 
  report = ZL_Compressor_setParameter(params->cgraph, ZL_CParam_compressionLevel, level); // Valid compression levels range from -99 (?) to -1 and from 1 to 12. Level 0 requests the default behaviour, which corresponds to level 6.
  if (ZL_isError(report)) die("OpenZL initialisation error: %s\n", ZL_Compressor_getErrorContextString(params->cgraph, report));
  return params;
}

static void ozl_deinit(openzl_params_s *params) {
  if (!params) return;
  if (params->dctx) ZL_DCtx_free(params->dctx);
  if (params->cctx) ZL_CCtx_free(params->cctx);
  if (params->cgraph) ZL_Compressor_free(params->cgraph);
  free(params);
}

static int64_t ozl_compress(char *in, size_t insize, char *out, size_t outsize, openzl_params_s *params) {
  if(!params || !params->cctx || !params->cgraph) return 0;
  ZL_Report report = ZL_CCtx_refCompressor(params->cctx, params->cgraph);
  if (ZL_isError(report)) die("OpenZL compression error: %s\n", ZL_CCtx_getErrorContextString(params->cctx, report));
  report = ZL_CCtx_compress(params->cctx, out, outsize, in, insize);
  if(ZL_isError(report)) die("OpenZL compression error: %s\n", ZL_CCtx_getErrorContextString(params->cctx, report));
  return (int64_t) ZL_validResult(report);
}

static int64_t ozl_decompress(char *in, size_t insize, char *out, size_t outsize, openzl_params_s *params) {
  if(!params || !params->dctx) return 0;
  ZL_Report report = ZL_DCtx_decompress(params->dctx, out, outsize, in, insize);
  if (ZL_isError(report)) die("OpenZL decompression error: %s\n", ZL_DCtx_getErrorContextString(params->dctx, report));
  return (int64_t) ZL_validResult(report);
}

  #if _OZLCSV
#include "openzl/zl_compress.h"
#include "openzl/zl_compressor.h"
#include "openzl/zl_decompress.h"
#include "openzl/zl_errors.h"
#include "openzl/zl_version.h"
#include "openzl/custom_parsers/csv/csv_profile.h"   // CSV profile (from custom_parsers)

using openzl::custom_parsers::ZL_createGraph_genericCSVCompressor;
using openzl::custom_parsers::ZL_createGraph_genericCSVCompressorWithOptions;

size_t ozl_csvcomp(unsigned char *in, size_t inlen, unsigned char *out, size_t outsize, int lev, size_t blksize, int hasheader, int sep, int usenull) {
  //printf("lev=%d, b=%zu h=%d sep=%c N=%d\n", lev, blksize, hasheader, sep, usenull); fflush(stdout);
  ZL_Compressor *c = ZL_Compressor_create();                                                               if(!c) return 0; // /zli train --profile csv your_sample_csvs/ -o trained_csv.zli  and load the serialized .zli instead of calling ZL_createGraph_genericCSVCompressor every time  
  ZL_GraphID graph = ZL_createGraph_genericCSVCompressorWithOptions(c, 20000000, hasheader, sep, usenull);  if(!ZL_GraphID_isValid(graph)) { ZL_Compressor_free(c); return 0; }
                                                                                                           if(ZL_isError(ZL_Compressor_selectStartingGraphID(c, graph))) { ZL_Compressor_free(c); return 0; }
  ZL_Compressor_setParameter(c, ZL_CParam_formatVersion,  OZL_FORMAT_VERSION);
  ZL_Compressor_setParameter(c, ZL_CParam_compressionLevel, lev);
  ZL_CCtx *cctx = ZL_CCtx_create();                                                                        if(!cctx) { ZL_Compressor_free(c); return 0; }
                                                                                                           if (ZL_isError(ZL_CCtx_refCompressor(cctx, c))) { ZL_CCtx_free(cctx); ZL_Compressor_free(c);  return 0; }
  ZL_Report report = ZL_CCtx_compress(cctx, out, outsize, in, inlen);
  size_t rc = 0;
  if(!ZL_isError(report)) rc = ZL_validResult(report);    // printf("ZL_CCtx_compress %s\n", ZL_CCtx_getErrorContextString(cctx, report)); 
  ZL_CCtx_free(cctx);
  ZL_Compressor_free(c);
  return rc;
}

size_t ozl_csvdecomp(unsigned char *in, size_t inlen, unsigned char *out, size_t outlen) {
  ZL_Report report = ZL_decompress(out, outlen, in, inlen);                                if(ZL_isError(report)) return 0;
  size_t produced = ZL_validResult(report);
  return (produced == outlen) ? produced : 0;
}
    #endif
  #endif

//------  P -------------------------------------
  #if _PCODEC
#include "pcodec/pco_c/include/cpcodec.h"
#define pco_compress   pco_standalone_simple_compress_into
#define pco_decompress pco_standalone_simple_decompress_into
  #endif

  #if _PCODEC0 // dynamic lib
#include "pcodec_/cpcodec.h" // https://github.com/pcodec/pcodec --------------------------------------------
    #if defined(_WIN32)
#include <windows.h>
#define __off64_t   _off64_t
    #else
#include <dlfcn.h> // dlopen
    #endif
  
typedef enum PcoError(*fpco_compress  )(const void *nums,       size_t n,              unsigned char dtype, const struct PcoChunkConfig *config, void *dst, size_t dst_cap, size_t *n_written);
typedef enum PcoError(*fpco_decompress)(const void *compressed, size_t compressed_len, unsigned char dtype,                                      void *dst, size_t dst_cap, size_t *n_written);
static fpco_compress   pco_compress;
static fpco_decompress pco_decompress;
static int pco = 0;
void pco_ini() {
  if (pco)
    return;
  pco++;
    #if _WIN32
  HINSTANCE hdll;
  if(hdll = LoadLibrary("libcpcodec.dll")) {
    if(!(pco_compress   = (fpco_compress  )GetProcAddress(hdll, "pco_standalone_simple_compress_into")))   die("fpco_simpler_compress not found\n");
    if(!(pco_decompress = (fpco_decompress)GetProcAddress(hdll, "pco_standalone_simple_decompress_into"))) die("pco_simple_decompress not found\n");
  }
  else fprintf(stderr, "libcpcodec.dll not found\n");
    #elif !defined(_STATIC)
  void* hdll = dlopen("./libcpcodec.so", RTLD_LAZY);
  if (hdll) {
    if (!(pco_compress   = (fpco_compress  )dlsym(hdll, "pco_standalone_simple_compress_into"  ))) die("fpco_simpler_compress not found\n");
    if (!(pco_decompress = (fpco_decompress)dlsym(hdll, "pco_standalone_simple_decompress_into"))) die("pco_simple_decompress not found\n");
  }
  else fprintf(stderr, "libcpcodec.so shared library not found. '%s'\n", dlerror());
    #endif
}
  #endif

  #if _PITHY
#include "pithy/pithy.h"
  #endif

  #if _PULSAR
extern "C" int pulsar_encode_c(const unsigned char *input_ptr, size_t input_len, unsigned char **out_ptr, size_t *out_len);
extern "C" int pulsar_decode_c(const unsigned char *input_ptr, size_t input_len, unsigned char **out_ptr, size_t *out_len);
extern "C" char *pulsar_version(void);
  #endif

  #if _PYSAP
#include "pysap/pysapcompress/hpa101saptype.h"
#include "pysap/pysapcompress/hpa104CsObject.h"
#include "pysap/pysapcompress/hpa106cslzc.h"
#include "pysap/pysapcompress/hpa107cslzh.h"
#include "pysap/pysapcompress/hpa105CsObjInt.h"
#undef max
#undef min
  #endif

//------  Q -------------------------------------
  #if _QUICKLZ
#include "turbobench_/quicklz/quicklz-c.h"
  #endif

//------  S -------------------------------------
  #if _SHRINKER
#include "shrinker/Shrinker.h"
  #endif

  #if _SHOCO
#include "shoco/shoco.h"
  #endif

  #if _SNAPPY
#include "snappy/snappy.h"
  #endif

  #if _SNAPPY_C
EXTERN_C_BEGIN
#include "snappy-c/snappy.h"
EXTERN_C_END
struct snappy_env env;
  #endif

  #if _SZSTD
//#include "structured-zstd/c-api/include/structured_zstd.h"
EXTERN_C_BEGIN
size_t szstd_ZSTD_compress(  void *dst, size_t dstCapacity, const void *src, size_t srcSize, int level);
size_t szstd_ZSTD_decompress(void *dst, size_t dstCapacity, const void *src, size_t compressedSize);
EXTERN_C_END
  #endif

//------  T -------------------------------------
  #if _TAMP
#include "tamp/tamp/_c_src/tamp/compressor.h"
#include "tamp/tamp/_c_src/tamp/decompressor.h"
  #endif

  #if _TINYUZ
#include "tinyuz/compress/tuz_enc.h"
#include "tinyuz/decompress/tuz_dec.h"

/*static const tuz_size_t tDictSizes[] = {255, 1<<10, 4<<10, 32<<10, 1<<20};
int _tuz_compress(const unsigned char *in, size_t inlen, unsigned char *out, size_t outsize, int lev, int threads) {
  hpatch_TStreamOutput out_stream;
  mem_as_hStreamOutput(&out_stream, out, out+outsize);
  hpatch_TStreamInput in_stream;
  mem_as_hStreamInput(&in_stream, in, in+inlen);
  tuz_TCompressProps props = tuz_kDefaultCompressProps;
  props.dictSize           = tDictSizes[lev];
  props.threadNum          = threads;                   // props.maxSaveLength=255;
  hpatch_StreamPos_t codeSize = tuz_compress(&out_stream, &in_stream, &props);
  return (int)codeSize;
}*/
  #endif

  #if _TCOBS
#include "tcobs/v2/tcobs.h"
  #endif

  #if _TORNADO
#include "tornado_/tormem.h"
  #endif

  #if _TOVYCT
#include "tovyCT/include/tvct.h"
  #endif

  #if _TSQ
#include "turbosqueeze/turbosqueeze.h"
  #endif

  #if _TURBORC
#include "Turbo-Range-Coder/include/turborc.h"
#include "Turbo-Range-Coder/include/anscdf.h"
#include "Turbo-Range-Coder/include_/tp.h"
//#include "Turbo-Range-Coder/include_/rcutil.h"
#define LZP_ESC 0xff
extern "C" size_t lzpenc(unsigned char *__restrict in, size_t inlen, unsigned char *__restrict out, unsigned lenmin, unsigned h_bits, unsigned lzpesc);
extern "C" size_t lzpdec(unsigned char *__restrict in, size_t inlen, unsigned char *__restrict out, size_t outlen);
#define BWT_OPTIONS(usize) (bwt_flag(usize==2, verbose) | bwt_lzp(lzp_force, lzp_nrev, lzp_lenmin) | bwt_utf8(utf8_o8, utf8_no, utf8_sort, utf8_itmax, bwt_nratio)) 
  #endif

//------  W -------------------------------------
  #if _VELO
#include "velo/velo/libvelo.h"
  #endif

//------  W -------------------------------------
  #if _WFLZ
#include "wflz/wfLZ.h"
  #endif

  #if _WZIP
#include "wzip/src/WLZ4.h"
#include "wzip/src/WZIP.h"
static WLZ_State_Str *wlz4st;
static WLZhc_State_Str *wlz4hcst;
  #endif

  #if _WIMLIB
#include "../wimlib/include/wimlib.h"
  #endif

//------  X -------------------------------------
  #if _XPACK
#include "xpack/libxpack.h"
  #endif

  #if _XZ
#include "xz/src/liblzma/api/lzma.h" //derived from lzbench
int64_t _xz_compress(char *in, size_t insize, char *out, size_t outsize, int lev, int threads) {
  lzma_stream strm = LZMA_STREAM_INIT;
  lzma_ret ret;
  lzma_mt mt_options    = {0};
  mt_options.preset     = (lev >= 0 && lev <= 9)  ? (uint32_t)lev  : LZMA_PRESET_DEFAULT;
  mt_options.check      = LZMA_CHECK_NONE; // Check type (CRC64 is default and common)  //mt_options.check = LZMA_CHECK_CRC32;
  mt_options.threads    = threads;
  mt_options.block_size = 0;
  ret = lzma_stream_encoder_mt(&strm, &mt_options);
  if (ret != LZMA_OK) return -1;
  strm.next_in = (const uint8_t *)in;
  strm.avail_in = insize;
  strm.next_out = (uint8_t *)out;
  strm.avail_out = outsize;
  ret = lzma_code(&strm, LZMA_FINISH);
  if (ret != LZMA_STREAM_END) { lzma_end(&strm);  return -2;  }
  size_t compressed_size = strm.total_out;
  lzma_end(&strm);
  return (int64_t)compressed_size;
}

int64_t _xz_decompress(char *in, size_t insize, char *out, size_t outsize, int threads) {
  lzma_stream strm = LZMA_STREAM_INIT;
  lzma_ret ret;
  lzma_mt mt_options = {0};
  mt_options.threads = threads;
  mt_options.memlimit_stop = UINT64_MAX;
  mt_options.flags = LZMA_CONCATENATED | LZMA_IGNORE_CHECK;

  ret = lzma_stream_decoder_mt(&strm, &mt_options);
  if (ret != LZMA_OK) { lzma_end(&strm); return -1; }
  strm.next_in = (const uint8_t *)in;
  strm.avail_in = insize;
  strm.next_out = (uint8_t *)out;
  strm.avail_out = outsize;
  ret = lzma_code(&strm, LZMA_FINISH);  if (ret != LZMA_STREAM_END) { lzma_end(&strm); return -2;  }
  size_t decompressed_size = strm.total_out;
  lzma_end(&strm);
  return (int64_t)decompressed_size;
}
  #endif

//------  Y -------------------------------------
  #if _YALZ77
#include "yalz77/lz77.h"
  #endif

  #if _YAPPY
#include "yappy/yappy.hpp"
  #endif

//------  Z -------------------------------------
  #if _ZSTD
#define ZSTD_STATIC_LINKING_ONLY
#include "zstd/lib/zstd.h"
#include "zstd/lib/common/fse.h"
#include "zstd/lib/common/huf.h"

static ZSTD_CDict* createCDict_orDie(const char *dictFileName, int cLevel) {
  size_t dictSize;
  void* const dictBuffer = malloc(dictSize); if(!dictBuffer) die("malloc error: size=%zu\n", dictSize); //mallocAndLoadFile_orDie(dictFileName, &dictSize);
  ZSTD_CDict *const cdict = ZSTD_createCDict(dictBuffer, dictSize, cLevel);
  free(dictBuffer);
  return cdict;
}

static ZSTD_DDict* createDDict_orDie(const char *dictFileName) {
  size_t dictSize;
  void* const dictBuffer = malloc(dictSize); if(!dictBuffer) die("malloc error: size=%zu\n", dictSize); //mallocAndLoadFile_orDie(dictFileName, &dictSize);
  ZSTD_DDict* const ddict = ZSTD_createDDict(dictBuffer, dictSize);
  free(dictBuffer);
  return ddict;
}
  #endif

  #if _ZXC
#define ZXC_STATIC_DEFINE
#include "zxc/include/zxc.h"
  #endif

  #if _ZLIBLIB
#include <zlib.h>
  #elif defined(ZLIB_INTEL)
#include "zlib_intel/zlib.h"
  #else
#include "zlib/zlib.h"
  #endif

EXTERN_C_BEGIN
  #if _ZLIB_NG
//#include "turbobench_/zconf-ng.h"
#define Z_EXTERN
#define Z_EXPORT   
Z_EXTERN Z_EXPORT const char *zlibng_version(void);
Z_EXTERN Z_EXPORT int32_t zng_compress2(uint8_t *dest, size_t *destLen, const uint8_t *source, size_t sourceLen, int32_t level);
Z_EXTERN Z_EXPORT int32_t zng_uncompress(uint8_t *dest, size_t *destLen, const uint8_t *source, size_t sourceLen);
  #endif

  #if _ZLIB_RS
// zlib-rs with prefix zz_
Z_EXTERN int Z_EXPORT zz_compress2(unsigned char *dest, unsigned long *destLen, const unsigned char *source, unsigned long sourceLen, int level);
Z_EXTERN int Z_EXPORT zz_uncompress(unsigned char *dest, unsigned long *destLen, const unsigned char *source, unsigned long sourceLen);
  #endif

  #if _ZLIB_TURBO
// zlib-turbo for TurboBench: in a file of its own, as zlib-turbo is built with Z_PREFIX to link beside zlib, and its zlib.h cannot be included with zlib's in plugin.cc 
unsigned zlib_turbo_compress(const unsigned char *in, unsigned inlen, unsigned char *out, unsigned outsize, int lev, int threads);
unsigned zlib_turbo_decompress(const unsigned char *in, unsigned inlen, unsigned char *out, unsigned outlen);
const char *zlib_turbo_version(void);
  #endif

  #if _ZOPFLI
#include "zopfli/src/zopfli/zopfli.h"
  #endif
EXTERN_C_END

  #if _ZLING
#include "libzling/src/libzling.h"
#include "libzling_/libzling_utils_mem.h"
  #endif

  #ifdef _LZ
#include "../lz/x/beplugi.h"
  #endif

//=============================================================================================================================
EXTERN_C_BEGIN

  #if _FIRETRAIL
#include "firetrail/include/firetrail.h"
static firetrail_encoder *firetrail_enc;
static firetrail_decoder *firetrail_dec;
static int firetrail_white_ready;
#endif 

  #if _CHAMELEON
#include "chameleon/Chameleon2.h"
  #endif

  #if _LIBLZF
#include "liblzf/lzf.h"
  #endif

  #if _LIBSLZ
#include "libslz/src/slz.h"
  #endif

  #if _LZJODY
#include "lzjody/lzjody.h"
  #endif

  #if _NZ1
size_t nanozip_compress(  const uint8_t *input, size_t in_size, uint8_t *output, size_t out_size, int window_size);
size_t nanozip_decompress(const uint8_t *input, size_t in_size, uint8_t *output, size_t out_size);
  #endif

  #if _OODLE
#ifndef _WIN32
#include <dlfcn.h>  
#endif
typedef struct OodleLZ_CompressOptions {
  char dummy[255];
};
#define __cdecl
typedef long long (__cdecl *fOodleLZ_Compress)(int codec, void *in, long long inlen, void *out, int lev, void *options, void *dict, void *p6, void *tmp, long long tmplen);
typedef long long (__cdecl *fOodleLZ_Decompress)(void *in, long long inlen, void *out, long long outlen, int crc, int p5, long long verb, void *dic, long long diclen, void *p9, long long p10, void *p11, long long p12, int p13);
typedef struct OodleLZ_CompressOptions *(__cdecl *fOodleLZ_CompressOptions_GetDefault)(int compid, int level);
static fOodleLZ_Compress                   OodleLZ_Compress_;
static fOodleLZ_Decompress                 OodleLZ_Decompress_;
static fOodleLZ_CompressOptions_GetDefault OodleLZ_CompressOptions_GetDefault_;
  #endif  

  #if _OODLE_EC
#include "pivco-huffman/extras/bench/bench_oodle_wrapper.h"  
  #endif
  #if _SMALLZ4
#include "smallz4/smallz4.h"
#include "smallz4/smallz4cat.c"
  #endif

  #if _SMAZ
#include "smaz/smaz.h"
  #endif

  #if _UNISHOX2
int unishox2_compressx(  const char *in, int inlen, char *out, int lev);
int unishox2_decompressx(const char *in, int inlen, char *out, int lev);
  #endif

  #if _UNISHOX3
#include "unishox2/Unishox3_Alpha/unishox3.h"
  #endif
EXTERN_C_END

//*** Encoding ***********************************************************************************************************************************
  #if _GANS
#include "EC/rans.h"
  #endif

  #if _SSERC
#include "EC/sserangecoding/sserangecoder.h"
#define SSE_BITS 12
static int ssercini;
unsigned ssercenc(unsigned char *_in, unsigned inlen, unsigned char *_out) {
  sserangecoder::uint8_vec  in(inlen), out;
  sserangecoder::uint32_vec sym_freq(256);
  memcpy(&in[0], _in, inlen);                 
  if(!ssercini) sserangecoder::vrange_init(), ssercini++;
  
  for(uint32_t i = 0; i < inlen; i++) sym_freq[_in[i]]++;
  unsigned a = 256; while(a > 1 && !sym_freq[a-1]) a--;  
  sserangecoder::uint32_vec scaled_cum_prob(a+1);
  if(!sserangecoder::vrange_create_cum_probs(scaled_cum_prob, sym_freq)) return -1; 

  unsigned char *op = _out; 
  *op++ = a - 1; 
  for(int i = 0; i < a; i++) ctou16(op) = scaled_cum_prob[i], op +=2;  
  sserangecoder::vrange_encode(in, out, scaled_cum_prob); 
  memcpy(op, &out[0], out.size()); 
  op += out.size();
  return op - _out;
}

unsigned ssercdec(unsigned char *in, unsigned inlen, unsigned char *out, unsigned outlen) { 
  unsigned char *ip = in;
  unsigned      a = 1 + (*ip++);                                                
  if(!ssercini) sserangecoder::vrange_init(),ssercini++;

  sserangecoder::uint32_vec scaled_cum_prob(a+1);
  
  unsigned cum = 0,i;
  for(i = 0; i < a; i++) scaled_cum_prob[i] = ctou16(ip), ip+=2;    
  scaled_cum_prob[a] = (1<<SSE_BITS);   
  sserangecoder::uint32_vec dec_table(a);
  sserangecoder::vrange_init_table(a, scaled_cum_prob, dec_table);
  if(!sserangecoder::vrange_decode(ip, (in+inlen) - ip, out, outlen, &dec_table[0])) return -1;  //for(int i=0; i < 100; i++)  printf("%c", out[i]);
  return outlen;
}
  #endif
  
  #if _TURBORLE
#include "Turbo-Run-Length-Encoding/include/trle.h"
  #endif

  #if _MRLE
#include "Turbo-Run-Length-Encoding/ext/mrle.h"
  #endif
  
  #if _TB64
#include "TurboBase64/turbob64.h"
  #endif

  #if _SB64
//#include "base64simd/encode/lookup.sse.cpp"
//#include "base64simd/decode/decode.sse.cpp"
  #endif

  #if _B64
#include "base64/include/libbase64.h"
  #endif

  #if _FB64
#include "fastbase64/include/chromiumbase64.h"
#include "fastbase64/include/scalarbase64.h"
#include "fastbase64/include/linuxbase64.h"
   #ifdef AVX2_ON
#include "fastbase64/include/fastavxbase64.h"
#include "fastbase64/include/klompavxbase64.h"
   #endif
#ifdef HAVE_AVX512BW
#include "fastbase64/include/fastavxbase64.h"
#endif // HAVE_AVX512BW
  #endif
  #if __ARM_NEON
int neon_base64_decode(char *out, const char *src, size_t srclen);
  #endif
  
  #if _HRLE
#include "hypersonic-rle-kit/src/rle.h"
  #endif
  
EXTERN_C_BEGIN
  #if _LZ4ULTRA
#define LZ4ULTRA_FLAG_FAVOR_RATIO    (1<<0)           /**< 1 to compress with the best ratio, 0 to trade some compression ratio for extra decompression speed */
#define LZ4ULTRA_FLAG_RAW_BLOCK      (1<<1)           /**< 1 to emit raw block */
#define LZ4ULTRA_FLAG_INDEP_BLOCKS   (1<<2)           /**< 1 if blocks are independent, 0 if using inter-block back references */
#define LZ4ULTRA_FLAG_LEGACY_FRAMES  (1<<3)           /**< 1 if using the legacy frames format, 0 if using the modern lz4 frame format */
//#include "lz4ultra/src/lib.h"
//#include "lz4ultra/src/shrink_inmem.h"
//#include "lz4ultra/src/expand_inmem.h"

size_t lz4ultra_compress_inmem(const unsigned char *pInputData, unsigned char *pOutBuffer, size_t nInputSize, size_t nMaxOutBufferSize, unsigned int nFlags,  int nBlockMaxCode);
size_t lz4ultra_decompress_inmem(const unsigned char *pFileData, unsigned char *pOutBuffer, size_t nFileSize, size_t nMaxOutBufferSize, unsigned int nFlags);
  #endif
EXTERN_C_END

//*** Transform *********************************************************************************************************************
  #if _LIBBSC
#include "libbsc/libbsc/bwt/bwt.h"
#include "libbsc/libbsc/coder/coder.h"
#include "libbsc/libbsc/lzp/lzp.h"
  #ifdef _OPENMP
     #define LIBSAIS_OPENMP
  #endif
#include "libbsc/libbsc/bwt/libsais/libsais.h"
static inline unsigned calcmod(size_t n) { int m = n / 8; return m?(1 << __bsr32(m)):0; }
  #endif
  
  #if _DIVBWT
#include "Turbo-Range-Coder/libdivsufsort/include/divsufsort.h"
 #endif
  
//*** Entropy Coder *********************************************************************************************************************
  #if _FASTAC
#include "EC/fastac/arithmetic_codec.h"
  #endif

  #if _FASTHF
#include "EC/fasthf/binary_codec.h"
  #endif

  #if _FPC
#include "EC/FPC/fpc.h"
  #endif

  #if _FQZ
#include "EC/fqz0/f_o0.h"
  #endif

/*  #if _JAC
#include "EC/rans_static_/arith_static.h"
  #endif*/
  #if _FPAQC
#include "EC/fpaqc/fpaqc.h"
  #endif

  #if _FREQTAB
#include "EC/freqtab/freqtab.h"
  #endif

  #if _MMRC
#include "EC/fpaq0f2/fpaq0f2.h"
#include "EC/fpaq0p/fpaq0p_mm.h"
#include "EC/o0zp/o0zp.h"
  #endif

  #if _NANS
#include "EC/ans_nania/narans.h"
  #endif

  #if _MARLIN
#include "marlin/inc/marlin.h"
/*struct MarlinDictionary;
//#include "marlin/inc/marlin.h"
ssize_t Marlin_compress(const MarlinDictionary *dict, uint8_t* dst, size_t dstCapacity, const uint8_t* src, size_t srcSize);
ssize_t Marlin_decompress(const MarlinDictionary *dict, uint8_t* dst, size_t dstSize, const uint8_t* src, size_t srcSize);
MarlinDictionary *Marlin_build_dictionary(const char *name, const double hist[256]);
void Marlin_free_dictionary(MarlinDictionary *dict);
const MarlinDictionary **Marlin_get_prebuilt_dictionaries();
const MarlinDictionary * Marlin_estimate_best_dictionary(const MarlinDictionary **dict, const uint8_t* src, size_t srcSize);*/
  #endif

  #if _POLHF
#include "EC/polar/polar.h"
  #endif

  #if _PPMDEC
#include "EC/ppmdec/ppmdec.h"
  #endif

  #if _RECIPARITH
#include "EC/recip_arith_/reciparith.h"
  #endif

  #if _RGC
#include "EC/rgc/src/rgc/rgc.h"
  #endif

  #if _SUBOTIN
#include "EC/subotin_/subotin.h"
  #endif

  #if _SHRC
#include "EC/fpaq0p/fpaq0p_sh.h"
#include "EC/vecrc/vector_rc.h"
  #endif

  #if _MYCODEC
//#include "my_header.h"
  #endif

  #if _PIVCOHUF
#include "pivcohuf_file.h"
/*static size_t pivcoenc(char *in, size_t n, char *out, int csize, int lev) {
  char *ip = in, *op = out, *in_ = in+n, *out_ = out+n;
  size_t olen, ilen;
  for(; ip < in_; ip += ilen, op += olen) {
    ilen  = (in_ - ip); ilen = ilen > csize ? csize : ilen;    olen = ilen;  
    if(pivcohuf_compress_ex(ip, ilen, op, &olen, lev) != PIVCOHUF_OK) { op = out_; break; }  //{ op[-1] = 0xff; memcpy(op, ip, ilen); olen = ilen; }
    if(op+olen >= out_) { op = out_; break; }
  }
  return op - out;
}

static size_t pivcodec(char *in, size_t n, char *out, int csize) {
  char *ip = in, *op = out, *out_ = out+n;
  size_t olen, ilen; 
  for(; op < out_; ip += ilen, op += olen) {                                                 
    olen = (out_ - op); olen = olen > csize ? csize: olen;
    ilen = olen; 
    if(pivcohuf_decompress(ip, olen, op, &ilen) != PIVCOHUF_OK) return 0; 
  }
  return ip - in;
}*/
  #endif

  #if _PHAZ
// phaz_local.o exports only these (zstd + pivco localized inside the blob).
// Last arg is a phaz_stats* (passed 0 here); declared void* to avoid the header.
extern "C" size_t phaz_compress(const void *src, size_t n, void *dst, size_t cap, int level, void *st);
extern "C" size_t phaz_decompress(const void *src, size_t n, void *dst, size_t cap, void *st);
  #endif

  #if __cplusplus
extern "C" {
  #endif

  #if _FASTARI
#include "EC/FastARI/FastAri.h"
  #endif

  #if _FSC
#include "EC/fsc/fsc.h"
  #endif

  #if _NIBRANS
#define NIBRANS_STATIC
#include "EC/nibrans/nibrans.h"
  #endif

/*  #if _RANS_S
#include "EC/rans_static/rANS_static.h"
unsigned char *rans_compress_to_32x16(unsigned char *in,  unsigned int in_size,
                     unsigned char *out, unsigned int *out_size,
                     int order);
unsigned char *rans_uncompress_to_32x16(unsigned char *in,  unsigned int in_size,
                       unsigned char *out, unsigned int *out_size,
                       int order);
#define X_PACK 0x80
#define X_RLE  0x40
  #endif*/

  #if __cplusplus
}
  #endif

  #if __cplusplus
extern "C" {
  #endif
  #if _FSE
#include "EC/fse/fse.h"  
  #endif
  #if _FSEHUF
//#include "fse/huf.h"  
#define HUF_PUBLIC_API 
HUF_PUBLIC_API size_t HUF_compress(void* dst, size_t dstCapacity, const void* src, size_t srcSize);
HUF_PUBLIC_API size_t HUF_decompress(void* dst,  size_t originalSize, const void* cSrc, size_t cSrcSize);
  #endif
  #if __cplusplus
}
  #endif
  
//------------------------------------------------- registry -------------------------------------------------------------------------------------------------
repo_t repos[] = {
  { _ACEAPEX,    "aceapex",                     "https://github.com/yasha1971-coder/aceapex",    "aceapex"},
  { _AOCL,       "AMD aocl-compression lz4",    "https://github.com/amd/aocl-compression",       "aocl-compression" },
  { _AXZ,        "axz",                         "https://github.com/JoseIgnacioAragon/axz",      "axz" },
  { _BCM,        "bcm / bwt",                   "https://github.com/FS-make-simple/bcm",         "bcm" },
  { _BLARIS,     "blaris",                      "https://github.com/lis05/blaris",               "blaris" },
  { _BLAZE,      "blaze",                       "https://github.com/BenGrenier8/Blaze",          "Blaze" },
  { _BPC,        "bit plane compression",       "",  "" },
  { _BRIEFLZ,    "BriefLz",                     "https://github.com/jibsen/brieflz",             "brieflz" },
  { _BROTLI,     "Brotli",                      "https://github.com/google/brotli",              "brotli" },
  { _BWTSATAN,   "BwtSatan",                    "https://github.com/powturbo/Turbo-Range-Coder", "Turbo-Range-Coder" },
  { _BZ2_NG,     "Bz2-ng",                      "https://github.com/tfenne/bz2-ng",              "bz2-ng" },
  { _BZIP2,      "Bzip2",                       "http://www.bzip.org/downloads.html",            "downloads.html" },
  { _BZIP3,      "Bzip3",                       "https://github.com/iczelia/bzip3",              "bzip3" },
  { _BLOSC,      "c-blosc2 lz",                 "https://github.com/Blosc/c-blosc2",             "c-blosc2" },
  { _CHAMELEON,  "Chameleon",                   "http://cbloomrants.blogspot.de/2015/03/03-25-15-my-chameleon.html",  "turbobench/chameleon" },
  { _CRES,       "CR lzp",                      "",  "" },
  { _CSC,        "CSC",                         "https://github.com/fusiyuan2010/CSC",           "CSC" },
  { _CLICKHOUSE, "lz4 Clickhouse",              "",  "" },
  { _DENSITY,    "Density",                     "https://github.com/g1mv/density",               "density" },
  { _DOBOZ,      "Doboz",                       "https://bitbucket.org/attila_afra",             "attila_afra" },
  { _FASTLZ,     "FastLz",                      "http://fastlz.org",                             "FastLz" },
  { _FLZMA2,     "Fast-lzma2",                  "https://github.com/conor42/fast-lzma2",         "fast-lzma2" },
  { _GIPFELI,    "Gipfeli",                     "",  "" },
  { _GLZA,       "glza",                        "https://github.com/kidq330/GLZA",               "GLZA" },
  { _GLYD,       "glyd",                        "https://github.com/surya-koritala/Glyd",        "Glyd" },
  { _HEATSHRINK, "heatshrink",                  "https://github.com/atomicobject/heatshrink",    "heatshrink" },
  { _TURBOPFOR,  "TurboPFor",                   "",  "" },
  { _IGUANA,     "iguana",                      "https://github.com/ClickHouse/iguana",          "iguana" },
  { _ISA_L,      "igzip",                       "https://github.com/01org/isa-l",                "isa-l" },
  { _KANZI,      "kanzi",                       "https://github.com/flanglet/kanzi-cpp",         "kanzi-cpp" },
  { _LIB,        "lib:sdefl/sinfl",             "https://github.com/vurtun/lib",                 "lib" },
  { _LIBBSC,     "libbsc/bsc",                  "https://github.com/IlyaGrebnov/libbsc",         "libbsc" },
  { _LIBDEFLATE, "libdeflate",                  "https://github.com/ebiggers/libdeflate",        "libdeflate" },
  { _LIBLZF,     "LibLZF",                      "http://oldhome.schmorp.de/marc/liblzf.html",    "liblzf" },
  { _LIBLZG,     "LibLzg",                      "https://github.com/mbitsnbites/liblzg",         "liblzg" },
  { _LZRAVEN,    "lzraven",                     "https://github.com/anat0m1a/liblzraven",        "liblzraven" },
  { _LIZARD,     "Lizard",                      "https://github.com/inikep/lz5",                 "lz5" },
  { _LZ0,        "lz0",                         "https://github.com/seb3773/lz0",                "lz0" },
  { _ZX0,        "zx0",                         "",  "" },
  { _LZ4,        "Lz4",                         "https://github.com/Cyan4973/lz4",               "lz4" },
  { _CH,         "lz4 ClickHouse",              "",  "" },
  { _LZ4ULTRA,   "Lz4ultra",                    "https://github.com/emmanuel-marty/lz4ultra",    "lz4ultra" },
  { _LZAV,       "lzav",                        "",  "" },
  { _LZFSE,      "lzfse",                       "https://github.com/lzfse/lzfse",                "lzfse" },
  { _LZFSEA,     "lzfsea",                      "",  "" },
  { _LZJODY,     "lzjody",                      "https://github.com/deep-soft/lzjody",           "lzjody" },
  { _LZHAM,      "Lzham",                       "https://github.com/richgel999/lzham_codec_devel","lzham_codec_devel" },
  { _LZLIB,      "Lzlib",                       "https://github.com/aonez/lzlib",                "lzlib" },
  { _LZMAT,      "Lzmat",                       "https://github.com/nemequ/lzmat",               "lzmat" },
  { _LZMA,       "Lzma",                        "http://7-zip.org",                              "lzma" },
  { _LZO,        "Lzo",                         "http://www.oberhumer.com/opensource/lzo",       "lzo" },
  { _LZOMA,      "lzoma",                       "https://github.com/alef78/lzoma",               "lzoma" },
  { _LZSA,       "lzsa",                        "https://github.com/emmanuel-marty/lzsa",        "lzsa" },
  { _LZSSE,      "lzsse",                       "https://github.com/ConorStokes/LZSSE",          "LZSSE" },
  { _MBROTLI,    "mbrotli",                     "https://github.com/Mnwa/mbrotli",               "mbrotli" },
  { _MEMLZ,      "memlz",                       "https://github.com/rrrlasse/memlz",             "memlz" },
  { _MINIZ,      "miniz",                       "https://github.com/richgel999/miniz",           "miniz" },
  { _MINLZ,      "minlz",                       "https://github.com/minio/minlz",                "minlz" },
  { _MINLZRS,    "minlzrs",                     "https://github.com/minio/minlz-rs",                   "minlz-rs" },
  { _MISA77,     "misa77",                      "https://github.com/welcome-to-the-sunny-side/misa77", "misa77" },
  { _MSCOMPRESS, "ms-compress",                 "https://github.com/coderforlife/ms-compress",         "ms-compress" },
  { _MWLZ,       "mwlz",                        "",  "" },
  { _MZIP,       "mzip",                        "https://github.com/Cranot/mzip",                      "mzip" },
  { _MZSTD,      "mzstd",                       "https://github.com/M-Compressors/mzstd",              "mzstd" },
  { _NZ1,        "nz1 nanozip 1",               "",  "" },
  { _ORZ,        "orz",                         "https://github.com/richox/orz",                       "orz" },
  { _OPENZL,     "openzl u8",                   "https://github.com/facebook/openzl",                  "openzl" },
  { _OZLCSV,     "openzl csv",                  "https://github.com/facebook/openzl",                  "openzl" },
  { _PCODEC,     "pcodec_i8",                   "https://github.com/pcodec/pcodec",                    "pcodec" },
  { _PHAZ,       "PivCo-Huffman/zstd",          "https://github.com/MarcinZukowski/pivco-huffman",     "pivco-huffman" },
  { _PITHY,      "Pithy",                       "https://github.com/johnezang/pithy",                  "pithy" },
  { _PULSAR,     "pulsar",                      "https://github.com/ceedot-rock/pulsar-best",          "pulsar-best" },
  { _PYSAP,      "sap",                         "https://github.com/CoreSecurity/pysap",               "pysap" },
  { _QUICKLZ,    "Quicklz",                     "https://github.com/robottwo/quicklz",                 "quicklz" },
  { _FIRETRAIL,  "firetrail",                   "https://github.com/VantorreWannes/firetrail",         "firetrail" },
  { _SHRINKER,   "Shrinker",                    "https://code.google.com/p/data-shrinker",             "data-shrinker" },
  { _SHOCO,      "Shoco",                       "https://github.com/Ed-von-Schleck/shoco",             "shoco" },
  { _LIBSLZ,     "libslz",                      "https://github.com/wtarreau/libslz",                  "libslz" },
  { _SMAZ,       "smaz",                        "https://github.com/antirez/smaz",                     "smaz" },
  { _SNAPPY,     "Snappy",                      "https://github.com/google/snappy",                    "snappy" },
  { _SNAPPY_C,   "Snappy-c",                    "https://github.com/andikleen/snappy-c",               "snappy-c" },
  { _SMALLZ4,    "SmalLz4",                     "https://github.com/stbrumme/smallz4",                 "smallz4" },
  { _SZSTD,      "szstd",                       "https://github.com/structured-world/structured-zstd", "structured-zstd" },
  { _TAMP,       "tamp",                        "https://github.com/BrianPugh/tamp",                   "tamp" },
  { _TCOBS,      "tcobs",                       "https://github.com/rokath/tcobs",                     "tcobs" },
  { _TINYUZ,     "tinyuz",                      "https://github.com/sisong/tinyuz",                    "tinyuz" },
  { _TORNADO,    "Tornado",                     "http://freearc.org",                                  "Tornado" },
  { _TOVYCT,     "tovyCT",                      "",  "" },
  { _TSQ,        "turbosqueeze",                "",  "" },
  { _UNISHOX2,   "unishox2",                    "https://github.com/siara-cc/Unishox",                 "Unishox" },
  { _UNISHOX3,   "unishox3",                    "https://github.com/siara-cc/Unishox",                 "Unishox" },
  { _VELO,       "velo",                        "https://github.com/davedx/velo",                      "velo" },
  { _WFLZ,       "wfLZ",                        "https://github.com/ShaneWF/wflz",                     "wflz" },
  { _WZIP,       "wlz4",                        "https://github.com/icodywu/WZIP",                     "WZIP" },
  { _XPACK,      "xpack",                       "https://github.com/ebiggers/xpack",                   "xpack" },
  { _XZ,         "xz",                          "https://github.com/tukaani-project/xz",               "xz" },
  { _YALZ77,     "Yalz77",                      "https://github.com/ivan-tkatchev/yalz77",             "yalz77" },
  { _YAPPY,      "Yappy",                       "",  "" },
  { _ZLIB,       "zlib",                        "http://zlib.net",                                     "zlib" },
  { _ZLIB_NG,    "zlib-ng",                     "https://github.com/Dead2/zlib-ng",                    "zlib-ng" },
  { _ZLIB_RS,    "zlib-rs",                     "https://github.com/trifectatechfoundation/zlib-rs",   "zlib-rs" },
  { _ZLIB_TURBO, "zlib-turbo",                  "https://github.com/icodywu/zlib-turbo",               "zlib-turbo" },
  { _ZLING,      "Libzling",                    "",  "" },
  { _ZOPFLI,     "zopfli",                      "https://code.google.com/p/zopfli",                    "zopfli" },
  { _ZSTD,       "zstd",                        "https://github.com/facebook/zstd",                    "zstd" },
  { _ZXC,        "zxc",                         "https://github.com/hellobertrand/zxc",                "zxc" },
  { _ZPAQ,       "libzpaq",                     "https://github.com/zpaq/zpaq",                        "zpaq" },
  { _MEMCPY,     "inline memcpy",               "https://github.com/powturbo/TurboBench",              "." },
  { _AOM,        "AV1 Entropy coder",           "https://aomedia.googlesource.com/aom/+/master/aom_dsp/","aom_dsp" },
  { _DAALA,      "DAALA Entropy Coder",         "https://github.com/xiph/daala",                       "daala" },
  { _FPC,        "Fast Prefix Coder",           "https://github.com/algorithm314/FPC",                 "EC/FPC" },
  { _FREQTAB,    "FreqTable v2.E. shelwien",    "",  "" },
  { _FSC,        "Finite State Coder",          "https://github.com/skal65535/fsc",                    "fsc" },
  { _FSE,        "Finite State Entropy",        "https://github.com/Cyan4973/FiniteStateEntropy",      "FiniteStateEntropy" },
  { _FSEHUF,     "Zstd Huffman Coding",         "https://github.com/Cyan4973/FiniteStateEntropy",      "FiniteStateEntropy" },
  { _FPAQC,      "Asymmetric Binary Coder",     "http://www.mattmahoney.net/dc/",                      "dc" },
  { _SHRC,       "Bitwise RC",                  "http://encode.su/threads/1153-Simple-binary-rangecoder-demo", "EC/shrc" },
  { _VECRC,      "Bitwise vector RC",           "http://encode.su/threads/1200-Vectorized-rangecoder", "EC/vecrc" },
  { _FASTHF,     "Fast HF",                     "http://www.cipr.rpi.edu/research/SPIHT/",             "SPIHT" },
  { _FASTARI,    "FastAri",                     "https://github.com/davidcatt/FastARI",                "FastARI" },
  { _FASTAC,     "Fast AC",                     "http://www.cipr.rpi.edu/research/SPIHT/",             "SPIHT" },
  { _GANS,       "Ryg rANS",                    "",  "" },
  { _JAC,        "Range Coder/J.Bonfield",      "",  "" },
  { _FQZ0,       "FQZ/PPMD Range Coder",        "http://encode.su/threads/2149-ao0ec-Bytewise-adaptive-order-0-entropy-coder",  "EC/ppmec" },
  { _MARLIN,     "Marlin Entropy coder",        "",  "" },
  { _NIBRANS,    "nibrans",                     "",  "" },
  { _OODLE,      "Oodle 8:Kraken 9:Mermaid 11:Selkie 12:Hydra 13:Leviathan", "http://www.radgametools.com/oodle.htm",  "OodleUE" },
  { _OODLE_EC,   "Oodle Huffman/tans",          "http://www.radgametools.com/oodle.htm",  "OodleUE" },
  { _PIVCOHUF,   "PivCo-Huffman",               "https://github.com/MarcinZukowski/pivco-huffman",  "pivco-huffman" },
  { _POLHF,      "Polar Codes",                 "http://www.ezcodesample.com/prefixer/prefixer_article.html",  "prefixer_article.html" },
  { _PPMDEC,     "PPMD Range Coder",            "http://encode.su/threads/2149-ao0ec-Bytewise-adaptive-order-0-entropy-coder",  "2149-ao0ec-Bytewise-adaptive-order-0-entropy-coder" },
  { _RECIPARITH, "recip arith",                 "",  "" },
  { _RGC,        "rgc entropy coder",           "https://github.com/mykola-ponomarenko-ua/rgc",  "EC/rgc" },
  { _SSERC,      "sserangecoder",               "https://github.com/richgel999/sserangecoding",  "EC/sserangecoding" },
  { _SUBOTIN,    "subotin RC",                  "http://ezcodesample.com/ralpha/Subbotin.txt",   "EC/Subbotin.txt" },
  { _TURBORC,    "Turbo Range Coder",           "https://github.com/powturbo/Turbo-Range-Coder",  "Turbo-Range-Coder" },
  { _TURBORLE,   "TurboRLE ESC",                "https://github.com/powturbo/TurboRLE",           "TurboRLE" },
  { _MRLE,       "Mespostine RLE",              "",  "" },
  { _HRLE,       "Hypersonic-RLE rle8_low_entropy", "",  "" },
  { _DIVBWT,     "bwt libdivsufsort",           "https://github.com/y-256/libdivsufsort",  "libdivsufsort" },
  { _BRC,        "Behemoth-Rank-Coding",        "",  "" },
  { -1 }
};
plugs_t plugs[] = {
  { P_ACE,           "aceapex",       _ACEAPEX,    "aceapex",                     "1,2,3,4,11,12,13,14,15,16,17,18,21/t#" }, //{ P_ACECUDA,       "aceapex_cuda",  _ACEAPEX,    "aceapex cuda",                "1,2" },
  { P_AOCL_LZ4,      "aocl-lz4",      _AOCL,       "AMD aocl-compression lz4",    "0,1,2,3,4,5,6,7,8,9,10,11,12" },
  { P_AOCL_LZMA,     "aocl-lzma",     _AOCL,       "AMD aocl-compression lzma",   "1,2,3,4,5,6,7,8,9" },
  { P_AOCL_BZIP2,    "aocl-bzip2",    _AOCL,       "AMD aocl-compression bzip2",  "" },
  { P_AOCL_SNAPPY,   "aocl-snappy",   _AOCL,       "AMD aocl-compression snappy", "" },
  { P_AOCL_ZLIB,     "aocl-zlib",     _AOCL,       "AMD aocl-compression zlib",   "1,2,3,4,5,6,7,8,9" },
  { P_AOCL_ZSTD,     "aocl-zstd",     _AOCL,       "AMD aocl-compression zstd",   "1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,-1,-2,-3,-4,-5,-6,-7,-8,-9,-10,-20,-30,-40,-50.-60,-70,-80,-90,-99/d#" },
  { P_AXZ,           "axz",           _AXZ,        "axz",                         "1,2,3,4,5/t#" },
  { P_BCM,           "bcm",           _BCM,        "bcm / bwt",                   "" },
  { P_BLARIS,        "blaris",        _BLARIS,     "blaris",                      "1,2,3,4,5,6,7,8,9" },
  { P_BLAZE,         "blaze",         _BLAZE,      "blaze",                       "" },
  { P_BPC,           "bpc",           _BPC,        "bit plane compression",       "" },
  { P_BRIEFLZ,       "brieflz",       _BRIEFLZ,    "BriefLz",                     "1,3,6,9" },
  { P_BROTLI,        "brotli",        _BROTLI,     "Brotli",                      "0,1,2,3,4,5,6,7,8,9,10,11/d#:V"},
  { P_BWTSATAN,      "bwtsatan",      _BWTSATAN,   "BwtSatan",                    "0,3,4,5,6,7,8,9/m#:lzp length,P:utf8, V:verbose, Z:force lzp, s:bwt16" }, 
  { P_BZ2_NG,        "bz2-ng",        _BZ2_NG,     "Bz2-ng",                      "" },
  { P_BZIP2,         "bzip2",         _BZIP2,      "Bzip2",                       "" },
  { P_BZIP3,         "bzip3",         _BZIP3,      "Bzip3",                       "0,16,32,64,128,256,512/b#:level 0 blocksize in Mib{16}" },

  { P_BLOSC_LZ,      "blosc2-lz",     _BLOSC,      "c-blosc2 lz",                 "0/bu#SBDdbst#" }, // b:blocksize size:u1,u2,u4,u8 / Filter1 = S:shuffle B:bitshuffle D:byte delta / filter2 = d:delta b:byte delta s:shuffle  
  { P_BLOSC_LZ4,     "blosc2-lz4",    _BLOSC,      "c-blosc2 lz4",                "0,1,2,3,4,5,6,7,8,9,10,11,12,-1,-2,-3,-4,-5,-6,-7,-8,-10,-20,-30,-40,-50.-60,-70,-80,-90,-99/bu#SBDdbst#" },
  { P_BLOSC_LZ4HC,   "blosc2-lz4hc",  _BLOSC,      "c-blosc2 lz4hc",              "1,2,3,4,5,6,7,8,9,10,11,12/bu#SBDdbst#" },
  { P_BLOSC_ZLIB,    "blosc2-zlib",   _BLOSC,      "c-blosc2 zlib-ng",            "1,2,3,4,5,6,7,8,9/bu#SBDdbst#" },
  { P_BLOSC_ZSTD,    "blosc2-zstd",   _BLOSC,      "c-blosc2 zstd",               "1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,-1,-2,-3,-4,-5,-6,-7,-8,-9,-10,-20,-30,-40,-50.-60,-70,-80,-90,-99/bu#SBDdbst#" },
  
  { P_CHAMELEON,     "chameleon",     _CHAMELEON,  "Chameleon",                   "1,2" },
  { P_CRLZP,         "crlzp",         _CRES,       "CR lzp",                      "0,1,2" },

  { P_CSC,           "csc",           _CSC,        "CSC",                         "1,2,3,4,5" },
  { P_CLICKHOUSE,    "lz4_ch",        _CLICKHOUSE, "lz4 Clickhouse",              "1,2,3,4,5,6,7,8,9,10,11,12,-1,-2,-3,-4,-5,-6,-7,-8,-10,-20,-30,-40,-50.-60,-70,-80,-90,-99/MfsB#" },
  
  { P_DENSITY,       "density",       _DENSITY,    "Density",                     "1,2,3" },
  { P_DOBOZ,         "doboz",         _DOBOZ,      "Doboz",                       "" },  //crash on windows
  
  { P_FASTLZ,        "fastlz",        _FASTLZ,     "FastLz",                      "1,2" },
  { P_FLZMA2,        "flzma2",        _FLZMA2,     "Fast-lzma2",                  "0,1,2,3,4,5,6,7,8,9,10,11/mt#" },
  
  { P_GIPFELI,       "gipfeli",       _GIPFELI,    "Gipfeli",                     "" },
  { P_GLZA,          "glza",          _GLZA,       "glza",                        "" },
  { P_GLYD,          "glyd",          _GLYD,       "glyd",                        "0,1,2" },
  { P_GLYDP,         "glyd_par",      _GLYD,       "glyd parallel",               "0,1,2" },

  { P_HEATSHRINK,    "heatshrink",    _HEATSHRINK, "heatshrink",                  "0,1,2,3,4" },
  
  { P_IC,            "ic",            _TURBOPFOR,  "TurboPFor",                   "3,4,5,6,7,8,9,10,11" },
  { P_IGUANA,        "iguana",        _IGUANA,     "iguana",                      "" },
  { P_ISA_L,         "igzip",         _ISA_L,      "igzip",                       "0,1,2,3" },
  
  { P_KANZI,         "kanzi",         _KANZI,      "kanzi",                       "0,1,2,3,4,5,6,7,8,9,10/t#" }, //0:none|none 1:lzx|none 2:dna+lz|huffman 3: 4:text+utf+exe+pack+mm+rolz|none 5:text+utf+bwt+rank+zrlt|ans0 6:text+utf+bwt+srt+zrlt|fpaq 7:lzp+text+utf+bwt+lzp|cm 8:exe+rlt+text+utf+dna|tpaq 9:exe+rlt+text+utf+dna|tpaqx",
  
  { P_LIB,           "sdefl",         _LIB,        "lib:sdefl/sinfl",             "0,1,2,3,4,6,7,8"},
  { P_LIBBSC,        "bsc",           _LIBBSC,     "libbsc/bsc",                  "0,3,4,5,6,7,8/H:Hashsize M:Minlen P:Disable preprocessing t:Multithreading e# encoder (e0,e1,e2)"}, // Multithreading w. parameter t
  { P_LIBBSCC,       "bscqlfc",       _LIBBSC,     "libbsc/bsc",                  "1,2"},
  { P_LIBDEFLATE,    "libdeflate",    _LIBDEFLATE, "libdeflate",                  "1,2,3,4,5,6,7,8,9,12/dg"},
  { P_LIBLZF,        "lzf",           _LIBLZF,     "LibLZF",                      "" },
  { P_LIBLZG,        "lzg",           _LIBLZG,     "LibLzg",                      "1,2,3,4,5,6,7,8,9" }, //"https://gitorious.org/liblzg" BLOCKSIZE must be < 64MB
  { P_LZRAVEN,       "lzraven",       _LZRAVEN,    "lzraven",                     "" },
  { P_LIZARD,        "lizard",        _LIZARD,     "Lizard",                      "10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49" },
  { P_LZ0,           "lz0",           _LZ0,        "lz0",                         "1,2,3,4,5,6,7,8,9" },
  { P_ZX0,           "zx0",           _ZX0,        "zx0",                         "" },
  { P_LZ4,           "lz4",           _LZ4,        "Lz4",                         "0,1,2,3,4,5,6,7,8,9,10,11,12,-1,-2,-3,-4,-5,-6,-7,-8,-10,-20,-30,-40,-50.-60,-70,-80,-90,-99/t#MfsB#" },
  { P_LZ4CH,         "lz4_ch",        _CH,         "lz4 ClickHouse",              "1" },
  { P_LZ4ULTRA,      "lz4ultra",      _LZ4ULTRA,   "Lz4ultra",                    "9,10,11,12/z" },
  { P_LZAV,          "lzav",          _LZAV,       "lzav",                        "1,2" },
  { P_LZFSE,         "lzfse",         _LZFSE,      "lzfse",                       "" },  
  { P_LZFSEA,        "lzfsea",        _LZFSEA,     "lzfsea",                      "" },
  { P_LZJODY,        "lzjody",        _LZJODY,     "lzjody",                      "" },
  { P_LZHAM,         "lzham",         _LZHAM,      "Lzham",                       "1,2,3,4/t#:fb#:x#" },
  { P_LZLIB,         "lzlib",         _LZLIB,      "Lzlib",                       "1,2,3,4,5,6,7,8,9/d#:fb#" },
  { P_LZMAT,         "lzmat",         _LZMAT,      "Lzmat",                       "" },
  { P_LZMA,          "lzma",          _LZMA,       "Lzma",                        "0,1,2,3,4,5,6,7,8,9/d#:fb#:lp#:lc#:pb#:a#:mt#" },
//{ P_LZMACH,        "lzma_ch",       _LZMACH,     "Lzma clickhouse",             "0,1,2,3,4,5,6,7,8,9/d#:fb#:lp#:lc#:pb#:a#:mt#" },
  { P_LZO1b,         "lzo1b",         _LZO,        "Lzo",                         "1,9,99,999" },
  { P_LZO1c,         "lzo1c",         _LZO,        "Lzo",                         "1,9,99,999" },
  { P_LZO1f,         "lzo1f",         _LZO,        "Lzo",                         "1,999" },
  { P_LZO1x,         "lzo1x",         _LZO,        "Lzo",                         "1,11,12,15,999" },
  { P_LZO1y,         "lzo1y",         _LZO,        "Lzo",                         "1,999" },
  { P_LZO1z,         "lzo1z",         _LZO,        "Lzo",                         "999" },
  { P_LZO2a,         "lzo2a",         _LZO,        "Lzo",                         "999" },
  { P_LZOMA,         "lzoma",         _LZOMA,      "lzoma",                       "1,2,3,4,5,6,7,8,9" },
  { P_LZSA,          "lzsa",          _LZSA,       "lzsa",                        "9/f#cr" },
  { P_LZSSE2,        "lzsse2",        _LZSSE,      "lzsse",                       "1,2,3,4,5,6,7,8,9,12,16,17"},
  { P_LZSSE4,        "lzsse4",        _LZSSE,      "lzsse",                       "0,1,2,3,4,5,6,7,8,9,12,16,17"},
  { P_LZSSE8,        "lzsse8",        _LZSSE,      "lzsse",                       "0,1,2,3,4,5,6,7,8,9,12,16,17"},

  { P_MBROTLI,       "mbrotli",       _MBROTLI,    "mbrotli",                     "0,1,2,3,4,5,6,7,8,9,10,11/d#:V"},
  { P_MEMLZ,         "memlz",         _MEMLZ,      "memlz",                       "" },
  { P_MINIZ,         "miniz",         _MINIZ,      "miniz",                       "1,2,3,4,5,6,7,8,9" },
  { P_MINLZ,         "minlz",         _MINLZ,      "minlz",                       "0,1,2,3,4,5,6,7,8,9" },
  { P_MINLZCH,       "minlz_ch",      _CH,         "minlz-CH",                    "1,2,4,5,6,7,-1" },
  { P_MINLZRS,       "minlzrs",       _MINLZRS,    "minlzrs",                     "0,1,2,3,4,5,6,7,8,9" },
  { P_MINLZC,        "minlzc",        _MINLZ,      "minlz-c",                     "0,1,2,3,4,5,6,7,8,9" },
  { P_MISA77,        "misa77",        _MISA77,     "misa77",                      "1,2,3,4,5,6,11,12,13" },
  { P_MSCOMPRESS,    "mscompress",    _MSCOMPRESS, "ms-compress",                 "2,3,4" },
  { P_MWLZ,          "mwlz",          _MWLZ,       "mwlz",                        "" },
  { P_MZIP,          "mzip",          _MZIP,       "mzip",                        "1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22" },
  { P_MZSTD,         "mzstd",         _MZSTD,      "mzstd",                       "1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,-1,-2,-3,-4,-5,-6,-7,-8,-9,-10,-20,-30,-40,-50.-60,-70,-80,-90,-99/d#" },

  { P_NZ1,           "nz1",           _NZ1,        "nz1 nanozip 1",               "" },
 
  { P_ORZ,           "orz",           _ORZ,        "orz",                         "0,1,2" },
  { P_OPENZL_U8,     "openzl_u8",     _OPENZL,     "openzl u8",                   "" },
  { P_OPENZL_I8,     "openzl_i8",     _OPENZL,     "openzl i8",                   "" },
  { P_OPENZL_U16,    "openzl_le_u16", _OPENZL,     "openzl u16",                  "" },
  { P_OPENZL_I16,    "openzl_le_i16", _OPENZL,     "openzl i16",                  "" },
  { P_OPENZL_U32,    "openzl_le_u32", _OPENZL,     "openzl u32",                  "" },
  { P_OPENZL_I32,    "openzl_le_i32", _OPENZL,     "openzl i32",                  "" },
  { P_OPENZL_U64,    "openzl_le_u64", _OPENZL,     "openzl u64",                  "" },
  { P_OPENZL_I64,    "openzl_le_i64", _OPENZL,     "openzl i64",                  "" },
  { P_OPENZL_SERIAL, "openzl_serial", _OPENZL,     "openzl serial",               "" },
  { P_OPENZL_GENERIC,"openzl_generic",_OPENZL,     "openzl generic",              "" },
  { P_OPENZL_ZSTD,   "openzl_zstd",   _OPENZL,     "openzl zstd",                 "1,2,3,4,5,6,8,10,12,14,16,18,20,22,-1,-2,-3,-4,-5,-6,-7,-8,-10,-20,-30,-40,-50.-60,-70,-80,-90,-99" },
  { P_OPENZL_LZ4,    "openzl_lz4",    _OPENZL,     "openzl lz4",                  "1,2,3,4,5,6,7,8,9,10,11,12,-1,-2,-3,-4,-5,-6,-7,-8,-10,-20,-30,-40,-50.-60,-70,-80,-90,-99" }, 
  { P_OPENZL_TP,     "openzl_tp",     _OPENZL,     "openzl transpose",            "2,4,8" },
  { P_OPENZL_CSV,    "openzl_csv",    _OZLCSV,     "openzl csv",                  "1,2,3,4,5,6,7,8,9 / b#:blocksize in MiB W:Without header s#:separator N:Null aware" },
  { P_PCODECI8,      "pcodec_i8",     _PCODEC,     "pcodec_i8",                   "0,1,2,3,4,5,6,7,8,9,10,11,12" },
  { P_PCODECU8,      "pcodec_u8",     _PCODEC,     "pcodec_u8",                   "0,1,2,3,4,5,6,7,8,9,10,11,12" },
  { P_PCODECI16,     "pcodec_i16",    _PCODEC,     "pcodec_i16",                  "0,1,2,3,4,5,6,7,8,9,10,11,12" },
  { P_PCODECU16,     "pcodec_u16",    _PCODEC,     "pcodec_u16",                  "0,1,2,3,4,5,6,7,8,9,10,11,12" },
  { P_PCODECF16,     "pcodec_f16",    _PCODEC,     "pcodec_f16",                  "0,1,2,3,4,5,6,7,8,9,10,11,12" },
  { P_PCODECI32,     "pcodec_i32",    _PCODEC,     "pcodec_i32",                  "0,1,2,3,4,5,6,7,8,9,10,11,12" },
  { P_PCODECU32,     "pcodec_u32",    _PCODEC,     "pcodec_u32",                  "0,1,2,3,4,5,6,7,8,9,10,11,12" },
  { P_PCODECF32,     "pcodec_f32",    _PCODEC,     "pcodec_f32",                  "0,1,2,3,4,5,6,7,8,9,10,11,12" },
  { P_PCODECI64,     "pcodec_i64",    _PCODEC,     "pcodec_i64",                  "0,1,2,3,4,5,6,7,8,9,10,11,12" },
  { P_PCODECU64,     "pcodec_u64",    _PCODEC,     "pcodec_u64",                  "0,1,2,3,4,5,6,7,8,9,10,11,12" },
  { P_PCODECF64,     "pcodec_f64",    _PCODEC,     "pcodec_f64",                  "0,1,2,3,4,5,6,7,8,9,10,11,12" },
  { P_PHAZ,          "phaz",          _PHAZ,       "PivCo-Huffman/zstd",          "1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22" },  // level = zstd level
  { P_PITHY,         "pithy",         _PITHY,      "Pithy",                       "0,1,2,3,4,5,6,7,8,9" }, 
  { P_PULSAR,        "pulsar",        _PULSAR,     "pulsar",                      "" },
  { P_PYSAP,         "sap",           _PYSAP,      "sap",                         "0,1,2" },
  
  { P_QUICKLZ,       "quicklz",       _QUICKLZ,    "Quicklz",                     "1,2,3" },
  
  { P_FIRETRAIL,     "firetrail",     _FIRETRAIL,  "firetrail",                   "0,1,-1"},
  { P_SHRINKER,      "shrinker",      _SHRINKER,   "Shrinker",                    "", 0, (1<<26) },
  { P_SHOCO,         "shoco",         _SHOCO,      "Shoco",                       "" },
  { P_LIBSLZ,        "slz",           _LIBSLZ,     "libslz",                      "1,2,3,4" },
  { P_SMAZ,          "smaz",          _SMAZ,       "smaz",                        "" },
  { P_SNAPPY,        "snappy",        _SNAPPY,     "Snappy",                      "" },
  { P_SNAPPY_C,      "snappy_c",      _SNAPPY_C,   "Snappy-c",                    "" },
  { P_SMALLZ4,       "smallz4",       _SMALLZ4,    "SmalLz4",                     "6,7,8,9,10,11,12/z" },
  { P_SZSTD,         "szstd",         _SZSTD,      "szstd",                       "1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,-1,-2,-3,-4,-5,-6,-7,-8,-9,-10,-20,-30,-40,-50.-60,-70,-80,-90,-99/d#" },
  
  { P_TAMP,          "tamp",          _TAMP,       "tamp",                        "8,9,10,11,12,13,14,15" },
  { P_TCOBS,         "tcobs",         _TCOBS,      "tcobs",                       "" },
  { P_TINYUZ,        "tinyuz",        _TINYUZ,     "tinyuz",                      "0,1,2,3,4" },
  { P_TORNADO,       "tornado",       _TORNADO,    "Tornado",                     "1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16" },
  { P_TOVYCT,        "tvct",          _TOVYCT,     "tovyCT",                      "" },
  { P_TSQ,           "tsq",           _TSQ,        "turbosqueeze",                "0,1,2,3,4,5,6,7" },
  
  { P_UNISHOX2,      "unishox2",      _UNISHOX2,   "unishox2",                    "0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16" },
  { P_UNISHOX3,      "unishox3",      _UNISHOX3,   "unishox3",                    "" },

  { P_VELO,          "velo",          _VELO,       "velo",                        "1,2,3,4,5,6,7,8,9,-1" },
  
  { P_WFLZ,          "wflz",          _WFLZ,       "wfLZ",                        "1,2" },
  { P_WLZ4,          "wlz4",          _WZIP,       "wlz4",                        "" },
  { P_WLZ4FAST,      "wlz4fast",      _WZIP,       "wlz4",                        "1,2,3,4,5,6,7,8,9,10,12,16,20,24,32,48,64,99" },
  { P_WLZ4HC,        "wlz4hc",        _WZIP,       "wlz4",                        "0,1,2,3,4,5,6,7,8,9,10,11,12" },
  { P_WZIP,          "wzip",          _WZIP,       "wzip",                        "0,1,2,3,4,5,6,7,8,9,10,11,12,13/t#" },
  
  { P_XPACK,         "xpack",         _XPACK,      "xpack",                       "1,2,3,4,5,6,7,8,9" },
  { P_XZ,            "xz",            _XZ,         "xz",                          "0,1,2,3,4,5,6,7,8,9/d#:fb#:lp#:lc#:pb#:a#:mt#" },
  
  { P_YALZ77,        "yalz77",        _YALZ77,     "Yalz77",                      "1,6,12" },
  { P_YAPPY,         "yappy",         _YAPPY,      "Yappy",                       "" },//crash windows

  
  { P_ZLIB,          "zlib",          _ZLIB,       "zlib",                        "1,2,3,4,5,6,7,8,9" },
  { P_ZLIB_NG,       "zlib-ng",       _ZLIB_NG,    "zlib-ng",                     "1,2,3,4,5,6,7,8,9" },
  { P_ZLIB_RS,       "zlib-rs",       _ZLIB_RS,    "zlib-rs",                     "1,2,3,4,5,6,7,8,9" },
  { P_ZLIB_TURBO,    "zlib-turbo",    _ZLIB_TURBO, "zlib-turbo",                  "1,2,3,4,5,6,7,8,9,10,11,12/t#" },
  { P_ZLING,         "zling",         _ZLING,      "Libzling",                    "0,1,2,3,4" },
  { P_ZOPFLI,        "zopfli",        _ZOPFLI,     "zopfli",                      ""},
  { P_ZSTD,          "zstd",          _ZSTD,       "zstd",                        "1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,-1,-2,-3,-4,-5,-6,-7,-8,-9,-10,-20,-30,-40,-50.-60,-70,-80,-90,-99/d#" },
  { P_ZXC,           "zxc",           _ZXC,        "zxc",                         "1,2,3,4,5,6,7" },
  { P_ZPAQ,          "zpaq",          _ZPAQ,       "libzpaq",                     "0,1,2,3,4,5" }, // multithreading with lev 2 or 3

//------------------------------------------------------------------
  { P_MCPY,          "imemcpy",       _MEMCPY,     "inline memcpy",               "" },
  { P_LMCPY,         "memcpy",        _MEMCPY,     "library memcpy",              "" },
  { P_AOM,           "AOM",           _AOM,        "AV1 Entropy coder",           ""},
  { P_DAALA,         "Daala",         _DAALA,      "DAALA Entropy Coder",         ""},
  { P_BCMEC,         "bcmec",         _BCM,        "bcm Entropy Coder",           "" },
  { P_FPC,           "fpc",           _FPC,        "Fast Prefix Coder",           "0,8,9,10,11,12,16,32,48,63" },
  { P_FREQTAB,       "freqtab",       _FREQTAB,    "FreqTable v2.E. shelwien",    "" },
  { P_FSC,           "fsc",           _FSC,        "Finite State Coder",          "", E_ANS },
  { P_FSE,           "fse",           _FSE,        "Finite State Entropy",        "", E_ANS },
  { P_FSEH,          "fsehuf",        _FSEHUF,     "Zstd Huffman Coding",         "", E_HUF },
  { P_FPAQC,         "fpaqc",         _FPAQC,      "Asymmetric Binary Coder",     "" },
  { P_SHRC,          "fpaq0p_sh",     _SHRC,       "Bitwise RC",                  "" },
  { P_SHRCV,         "vecrc_sh",      _VECRC,      "Bitwise vector RC",           "" },
  { P_FASTHF,        "FastHF",        _FASTHF,     "Fast HF",                     "" },
  { P_FASTARI,       "FastAri",       _FASTARI,    "FastAri",                     "" },
  { P_FASTAC,        "FastAC",        _FASTAC,     "Fast AC",                     "" },
  { P_GANSR,         "rygrans",       _GANS,       "Ryg rANS",                    "", E_ANS },
  { P_GANSW,         "rygranssse",    _GANS,       "Ryg rANS",                    "", E_ANS },
  { P_JAC,           "arith_static",  _JAC,        "Range Coder/J.Bonfield",      "", E_ANS},
  { P_FQZ0,          "fqz0",          _FQZ0,       "FQZ/PPMD Range Coder",        ""},
  { P_MARLIN,        "Marlin",        _MARLIN,     "Marlin Entropy coder",        ""},
  { P_NIBRANS,       "nibrans",       _NIBRANS,    "nibrans",                     ""},
  { P_OODLE,         "oodle",         _OODLE,      "Oodle 8:Kraken 9:Mermaid 11:Selkie 12:Hydra 13:Leviathan", "01,02,03,04,05,06,07,08,09,11,12,13,14,15,16,17,18,19,21,22,23,24,25,26,27,28,29,41,42,43,44,45,46,47,48,49,51,52,53,54,55,56,57,58,59,61,62,63,64,65,66,67,68,69,71,72,73,74,75,76,77,78,79,81,82,83,84,85,86,87,88,89,-81,-82,-83,91,92,93,94,95,96,97,98,99,-91,-92,-93,101,102,103,104,105,106,107,108,109,111,112,113,114,115,116,117,118,119,-111,-112,-113,121,122,123,124,125,126,127,128,129,131,132,133,134,135,136,137,138,139" },
  { P_OODLE_HUF,     "oodle_huf",     _OODLE_EC,   "Oodle Huffman/tans",          "", E_HUF },
  { P_OODLE_ANS,     "oodle_tans",    _OODLE_EC,   "Oodle tans",                  "", E_ANS },
  { P_PIVCOHUF,      "pivco",         _PIVCOHUF,   "PivCo-Huffman",               "0,1", E_HUF },  // 0=PH, 1=PHA (ANS-gated bitmaps)
  { P_POLHF,         "polar",         _POLHF,      "Polar Codes",                 "" },
  { P_PPMDEC,        "ppmdec",        _PPMDEC,     "PPMD Range Coder",            ""},
  { P_RECIPARITH,    "recip_arith",   _RECIPARITH, "recip arith",                 "" },
  { P_RGC,           "rgc",           _RGC,        "rgc entropy coder",           "" },
  { P_SSERC,        "sserc",          _SSERC,      "sserangecoder",               "", E_ANS },
  { P_SUBOTIN,      "subotin",        _SUBOTIN,    "subotin RC",                  "" },
  { P_TORNADOHF,    "tornado_huff",   _TORNADO,    "Tornado Huf",                 "" },
  { P_TURBORC,      "TurboRC",        _TURBORC,    "Turbo Range Coder",           "1,2,3,4,5,6,7,8,9,10,11,12,13,14,17,18,19,20,56,90,100,101/e#s" }, 
  { P_ZLIBH,        "zlibh",          _ZLIB,       "zlib Huffmann",               "8,9,10,11,12,13,14,15,16,32" },
  { P_ZRLE,         "zlibrle",        _ZLIB,       "zlib rle",                    "" },

  //---- Encoding ------
  { P_RLES,         "srle",           _TURBORLE,   "TurboRLE ESC",                "0,8,16,32,64" },
  { P_RLET,         "trle",           _TURBORLE,   "TurboRLE",                    "" },
  { P_RLEM,         "mrle",           _MRLE,       "Mespostine RLE",              "" },

  { P_HRLELE,       "hrlele",         _HRLE,       "Hypersonic-RLE rle8_low_entropy","8" },
  { P_HRLEM,        "hrlem",          _HRLE,       "Hypersonic-RLE rle8m",        "8/S#:subsection" },
  { P_HRLE,         "hrle",           _HRLE,       "Hypersonic-RLE rle8s/rle8m",  "8,16,24,32,48,64/s:single" },
  { P_HRLESH,       "hrlesh",         _HRLE,       "Hypersonic-RLE rle8_sh",      "8" },
  { P_HRLEMMTF,     "hrlemmtf",       _HRLE,       "Hypersonic-RLE rle8_mmtf128", "128" },
  /*{ P_HRLEXMMTF,    "hrlexmmtf",   _HRLE,        "8 bit RLE",               "128,256" },
  { P_HRLEU,        "hrleu",       _HRLE,          "8 bit RLE",               "8/s:single)" },*/

  //----- Transform -----
  { P_DIVBWT,       "divbwt",         _DIVBWT,     "bwt libdivsufsort",           "" },
  { P_LIBBSCBWT,    "bscbwt",         _LIBBSC,     "bwt libbsc",                  "0,1,2,3" },
  { P_LIBBSCLZP,    "bsclzp",         _LIBBSC,     "lzp libbsc",                  "0" },
  { P_ST,           "st",             _LIBBSC,     "st  libbsc",                  "3,4,5,6,7,8" },
  { P_BRC,          "brc",            _BRC,        "Behemoth-Rank-Coding",        "0,1" },
//{ P_MYCODEC,   "mycodec",     _MYCODEC,  "0",        "My codec",             "           ",      "",        "" },   // Example for your codec
    #ifdef _LZ
  #include "../lz/x/beplugr.h"
    #endif
  { -1 }
};
#undef DF
//---------------------------------------------- plugins --------------------------------------------------------
  #ifndef max
#define max(x,y) (((x)>(y)) ? (x) : (y))
#define min(x,y) (((x)<(y)) ? (x) : (y))
  #endif

#define Kb (1u<<10)
#define Mb (1u<<20)
#define Gb (1u<<30)
#define KB 1000
#define MB 1000000
#define GB 1000000000

static unsigned argtoi(char *s, unsigned def) {
  char *p;
  unsigned n = strtol(s, &p, 10),f = 1;          
  switch(*p) {
    case 'K': f = KB; break;
    case 'M': f = MB; break;
    case 'G': f = GB; break;
    case 'k': f = Kb; break;
    case 'm': f = Mb; break;
    case 'g': f = Gb; break;
    case 'B': return n; break;
    case 'b': def = 0;
    default: if(!def) return n>=32?0xffffffffu:(1u << n); f = def;
  }
  return n*f;
}

NOINLINE void libmemcpy(unsigned char *dst, unsigned char *src, size_t len) {
  void *(*memcpy_ptr)(void *, const void *, size_t) = memcpy;
  if (time(NULL) == 1)
    memcpy_ptr = NULL;
  memcpy_ptr(dst, src, len);
}

static size_t dicsize;
int coddicsize(int _dicsize) { dicsize = _dicsize; }

  #if _LZ4
//static LZ4F_cctx *lz4_cctx;
//static LZ4F_dctx *lz4_dctx;
  #endif

  #if _ZSTD
static ZSTD_CCtx  *zstd_cctx;
static ZSTD_DCtx  *zstd_dctx;
static ZSTD_CDict *zstd_cdict;
static ZSTD_DDict *zstd_ddict;
  #endif

  #ifdef _ZXC
zxc_cctx *_zxc_cctx;
zxc_dctx *_zxc_dctx;
  #endif

static char _workmem[1<<16],*workmem=_workmem;
static int state_size,dstate_size, isa;
static size_t workmemsize;

int codini(size_t insize, int codec, int lev, char *prm) {
  char *q;
  int threads = (q = strchr(prm,'t'))?atoi(q+(q[1]=='='?2:1)):1;
  isa = cpuisa();
  workmemsize = 0;

  switch(codec) {
      #if _AOCL
    case P_AOCL_LZ4: case P_AOCL_LZ4HC: case P_AOCL_LZMA: case P_AOCL_BZIP2: case P_AOCL_SNAPPY: case P_AOCL_ZLIB: case P_AOCL_ZSTD: 
      { char *q;  memset(&aocl, 0, sizeof(aocl));  aocl.inSize = insize; aocl.level = lev; aocl.numThreads = (q = strchr(prm,'t'))?atoi(q+(q[2]=='='?3:2)):1;  
        if(aocl_llc_setup(&aocl, AOCL_CODEC(codec,lev) )) die("aocl_llc_setup failed\n");
      } break;
      #endif

      #if _BRIEFLZ
    case P_BRIEFLZ: workmemsize = blz_workmem_size_level(insize, lev); break;
      #endif

      #if _CHAMELEON
    case P_CHAMELEON: workmemsize = sizeof(struct Chameleon); break;
      #endif

      #if _DENSITY
    case P_DENSITY:
      switch (lev) {
        case 1: workmemsize = chameleon_safe_encode_buffer_size(insize); break;
        case 2: workmemsize = cheetah_safe_encode_buffer_size(  insize); break;
        case 3: workmemsize = lion_safe_encode_buffer_size(     insize); break;
      }
      #endif

      #if _FASTARI
    case P_FASTARI: workmemsize = FA_WORKMEM; break;
      #endif

      #if _LIBBSC
    #define BSC_MODE LIBBSC_FEATURE_FASTMODE | (strchr(prm,'P')?LIBBSC_FEATURE_LARGEPAGES:0) | (strchr(prm,'t')?LIBBSC_FEATURE_MULTITHREADING:0)     
    case P_LIBBSC: case P_LIBBSCC: bsc_init(BSC_MODE); bsc_st_init(BSC_MODE); break;
      #endif

      #if _LIBSLZ
    case P_LIBSLZ: slz_make_crc_table(); slz_prepare_dist_table(); break;
      #endif

      #if _LZ4
    //case P_LZ4F: LZ4F_createCompressionContext(&lz4_cctx, LZ4F_VERSION); LZ4F_createDecompressionContext(&lz4_dctx, LZ4F_VERSION); break; 
      #endif

      #if _LZFSE
    case P_LZFSE:
      { size_t lzfse_size = lzfse_encode_scratch_size();
        workmemsize = max(lzfse_size, workmemsize);
        lzfse_size = lzfse_decode_scratch_size();
        workmemsize = max(lzfse_size, workmemsize);
      }
      break;
      #endif

      #if _LZFSEA
    case P_LZFSEA:
      { size_t lzfsea_size = compression_encode_scratch_buffer_size(COMPRESSION_LZFSE);
        workmemsize = max(lzfsea_size, workmemsize);
        lzfsea_size = compression_decode_scratch_buffer_size(COMPRESSION_LZFSE);
        workmemsize = max(lzfsea_size, workmemsize);
      }
      break;
      #endif

      #if _LZO
    case P_LZO1b: lzo_init(); workmemsize = LZO1B_999_MEM_COMPRESS; break;
    case P_LZO1c: P_LZO1f: P_LZO1x: P_LZO1y: P_LZO1z: P_LZO2a: lzo_init(); workmemsize = LZO1X_MEM_COMPRESS; break;
      #endif

      #if _LZRAVEN
    case P_LZRAVEN: workmemsize = lzraven_encode_scratch_size(); break;
      #endif

      #if _OODLE
    case P_OODLE: 
      char oodle[65];
      if(!OodleLZ_Compress_) 
        #if _WIN32
      { HINSTANCE hdll; int i;  
    for(i = 9; i >= 4; i--) {
      sprintf(oodle, "oo2core_%d_win64.dll", i);
      if(hdll = LoadLibrary(oodle)) break;
        }
    if(hdll) {
      if(!(OodleLZ_Compress_   = (fOodleLZ_Compress  )GetProcAddress(hdll, "OodleLZ_Compress"  ))) { printf("OodleLZ_Compress not found\n");   exit(-1); }
      if(!(OodleLZ_Decompress_ = (fOodleLZ_Decompress)GetProcAddress(hdll, "OodleLZ_Decompress"))) { printf("OodleLZ_Decompress not found\n"); exit(-1); }
      if(!(OodleLZ_CompressOptions_GetDefault_ = (fOodleLZ_CompressOptions_GetDefault)GetProcAddress(hdll, "OodleLZ_CompressOptions_GetDefault"))) { printf("OodleLZ_CompressOptions_GetDefault not found\n"); exit(-1); }
        } else fprintf(stderr,"oo2core_9_win64.dll not found\n");
      } 
        #else
      {
          #ifdef __aarch64__
            #ifdef __APPLE__
        strcpy(oodle, "./liboo2coremac64.2.9.16.dylib");
            #else
        strcpy(oodle, "./liboo2corelinuxarm64.so.9");
            #endif
          #else
        strcpy(oodle, "./liboo2corelinux64.so.9");
          #endif
        void *hdll = dlopen(oodle, RTLD_LAZY);
        if(hdll) { 
          if(!(OodleLZ_Compress_   = (fOodleLZ_Compress  )dlsym(hdll, "OodleLZ_Compress"  ))) 
            die("OodleLZ_Compress not found\n");
      if(!(OodleLZ_Decompress_ = (fOodleLZ_Decompress)dlsym(hdll, "OodleLZ_Decompress"))) 
        die("OodleLZ_Decompress not found\n");
      if(!(OodleLZ_CompressOptions_GetDefault_ = (fOodleLZ_CompressOptions_GetDefault)dlsym(hdll, "OodleLZ_CompressOptions_GetDefault")))  
        die("OodleLZ_CompressOptions_GetDefault not found\n");
        } else fprintf(stderr,"oodle shared library '%s' not found.'%s'\n", oodle, dlerror());   
      }
      #endif 
      break;
      #endif

      #if _QUICKLZ
    case P_QUICKLZ:
      state_size  = max(qlz_get_setting1(1), max(qlz_get_setting2(1), qlz_get_setting3(1))); workmemsize = max(state_size, workmemsize);
      dstate_size = max(qlz_get_setting1(2), max(qlz_get_setting2(2), qlz_get_setting3(2))); workmemsize = max(dstate_size, workmemsize);
      break;
      #endif

      #if _FIRETRAIL
    case P_FIRETRAIL:
      if(firetrail_enc) firetrail_encoder_destroy(firetrail_enc);
      if(firetrail_dec) firetrail_decoder_destroy(firetrail_dec);
      firetrail_enc = firetrail_encoder_create((firetrail_algorithm)lev);
      firetrail_dec = firetrail_decoder_create((firetrail_algorithm)lev);
      firetrail_white_ready = 0;
      break;
      #endif

      #if _SNAPPY_C
    case P_SNAPPY_C: snappy_init_env(&env); break;
      #endif

      #if _SSERC
    case P_SSERC: if(!ssercini) sserangecoder::vrange_init(),ssercini++; break;
      #endif
      
      #if _TAMP
    case P_TAMP: workmemsize = 1 << lev; break;
      #endif

      #if _WFLZ
    case P_WFLZ: workmemsize = wfLZ_GetWorkMemSize(); break;
      #endif

      #if _YAPPY
    case P_YAPPY: YappyFillTables(); break;
      #endif
 
      #if _ZSTD
    case P_ZSTD: zstd_cctx = ZSTD_createCCtx(); zstd_dctx = ZSTD_createDCtx(); break;
      #endif

      #if _ZXC
    case P_ZXC: _zxc_cctx = zxc_create_cctx(); _zxc_dctx = zxc_create_dctx();
      #endif

      #ifdef _LZ
    #include "../lz/x/beplug0.h"
      #endif
       #if _FSEHUF
//    case P_FSEH: workmemsize = max(4096*sizeof(unsigned), workmemsize); break;
      #endif
 }
  if(!workmemsize) return 0;
  if(workmemsize > sizeof(_workmem) && !(workmem = (char *)calloc(1,workmemsize)) ) {
    fprintf(stderr, "Codini: malloc error. workmemsize=%d\n", workmemsize);
    exit(0);
  }
  return 0;
}

int codstart(size_t insize, int codec, int lev, char *prm, int mode) {
  switch(codec) {
      #if _ZSTD
    case P_ZSTD:
      if(strchr(prm, 'D')) {
        if(!mode) { if(!zstd_ddict) { char *q; if(q = strchr(prm,'D')) { q=q+(q[1]=='='?2:1);  if(!(zstd_ddict = createDDict_orDie(q     ))) die("zstd:createDDict '%s' failed\n", q); } } }
        else      { if(!zstd_cdict) { char *q; if(q = strchr(prm,'D')) { q=q+(q[1]=='='?2:1);  if(!(zstd_cdict = createCDict_orDie(q, lev))) die("zstd:createCDict '%s' failed\n", q); } } }
      }
      break;
      #endif+
    default:;
  }
  return 0;
}

int codend(size_t insize, int codec, int lev, char *prm, int mode) {
  switch(codec) {
      #if _ZSTD
    case P_ZSTD:
      if(zstd_cdict) ZSTD_freeCDict(zstd_cdict); if(zstd_ddict) ZSTD_freeDDict(zstd_ddict); zstd_cdict = (ZSTD_CDict *)NULL; zstd_ddict = (ZSTD_DDict *)NULL; break;
      #endif
  }
  return 0;
}

void codexit(int codec, int lev) {
  if(workmem != _workmem) {
      #if _MARLIN
    if(codec == P_MARLIN) Marlin_free_dictionary((Marlin *)workmem);
    else
      #endif
    free(workmem/*, workmemsize*/);
    workmem = _workmem;
    return;
  } 
  switch(codec) {
      #if _AOCL
    case P_AOCL_LZ4: case P_AOCL_LZ4HC: case P_AOCL_LZMA: case P_AOCL_BZIP2: case P_AOCL_SNAPPY: case P_AOCL_ZLIB: case P_AOCL_ZSTD: aocl_llc_destroy(&aocl, AOCL_CODEC(codec,lev) ); break;
      #endif
  
     #if _LZ4
    //case P_LZ4F: LZ4F_freeCompressionContext(&lz4_cctx, LZ4F_VERSION); LZ4F_freeDecompressionContext(&lz4_dctx, LZ4F_VERSION); 
      #endif

      #if _WZIP
    case P_WLZ4: case P_WLZ4FAST: if(wlz4st) WLZ_Free_State(wlz4st); wlz4st = NULL; break;
    case P_WLZ4HC:   if(wlz4hcst) WLZhc_Free_State(wlz4hcst); wlz4hcst = NULL; break;
      #endif
      #if _SNAPPY_C
    case P_SNAPPY_C: snappy_free_env(&env);
      #endif
      #if _FIRETRAIL
    case P_FIRETRAIL:
      if(firetrail_enc) firetrail_encoder_destroy(firetrail_enc); firetrail_enc = NULL;
      if(firetrail_dec) firetrail_decoder_destroy(firetrail_dec); firetrail_dec = NULL;
      break;
      #endif    
      #if _ZSTD
    case P_ZSTD: if(zstd_cctx) ZSTD_freeCCtx(zstd_cctx); if(zstd_dctx) ZSTD_freeDCtx(zstd_dctx); zstd_cctx = (ZSTD_CCtx *)NULL; zstd_dctx = (ZSTD_DCtx *)NULL; break;
      #endif

      #if _ZXC
    case P_ZXC: zxc_free_cctx(_zxc_cctx); zxc_free_dctx(_zxc_dctx); _zxc_cctx = (zxc_cctx *)NULL; _zxc_dctx = (zxc_dctx *)NULL; break;
      #endif
  }
}

int brotlidic,brotlictx,brotlirep;
#define powof2(n) !((n)&((n)-1))
static ALWAYS_INLINE unsigned pow2next(unsigned x) { return x<2?1:(1ull << (__bsr32((x)-1)+1)); }

  #if _SMALLZ4
static unsigned char *gop,*gip,*giend;

static size_t getbytes(void *data, size_t n) { n = min(giend-gip,n); memcpy(data, gip, n); gip+=n; return n; }
static void sendbytes(const void *data, size_t n) { memcpy(gop, data, n); gop += n; }

static unsigned char getbyte() { return *gip++; }
  #endif

NOINLINE int nop(void) { return 0; }

unsigned codcomp(unsigned char *in, unsigned inlen, unsigned char *out, unsigned outsize, int codec, int lev, char *prm) { unsigned outlen; unsigned char *oend=out+outsize; //printf("#(%d), inlen=%d,outsize=%d\n", codec, inlen, outsize);fflush(stdout);
  char     *q      = strchr(prm,'d');
  unsigned dsize   = q?argtoi(q+(q[1]=='='?2:1),0):dicsize; 
  int      threads = 0; if(q = strchr(prm,'t')) threads = atoi(q+(q[1]=='='?2:1));
  
  switch(codec) {
    case P_NOP: return nop();
//=== A =============================================================================================================================
      #if _ACEAPEX
    case P_ACE:     { int64_t r = aceapex_compress(in, inlen, out, outsize, lev, threads>1?threads:1); return r > 0 ? (unsigned)r : 0; }
      #endif

      #if _AOCL
    case P_AOCL_LZ4: case P_AOCL_LZ4HC: case P_AOCL_LZMA: case P_AOCL_BZIP2: case P_AOCL_SNAPPY: case P_AOCL_ZLIB: case P_AOCL_ZSTD: {
      aocl.inBuf = (char *)in; aocl.inSize = inlen; aocl.outBuf = (char *)out; aocl.outSize = inlen; aocl.level = lev; return aocl_llc_compress(&aocl, AOCL_CODEC(codec,lev));  
    }
      #endif

      #if _AXZ
    case P_AXZ: { size_t outlen; axz_options_t opts = axz_options_default(); opts.level = lev; opts.threads = threads>1?threads:1;       
      axz_status_t s = axz_compress(in,inlen,out,outsize, &outlen, &opts); return s?0:outlen; 
    }
      #endif

//=== B =============================================================================================================================
      #if _BALZ
    case P_BALZ: return balzcompress(in, inlen, out,lev);
      #endif

      #if _BCM
    case P_BCM: return bcmcompress(in, inlen, out); break;
      #endif

      #if _BLARIS
    case P_BLARIS: return tb_blaris_compress(lev, in, inlen, out, outsize);
      #endif

      #if _BLAZE
    case P_BLAZE: return blaze_compress(in, inlen, out);
      #endif

      #if _BPC
    case P_BPC: {
      unsigned char *ip, *op=out;
      for(ip = in, in += inlen; ip < in; ) {
        unsigned iplen = in - ip; iplen = iplen>_MAX_BYTES_PER_LINE?_MAX_BYTES_PER_LINE:iplen;
        op += BPCompressor::compressLine((CACHELINE_DATA*)ip, 0);
        ip += iplen;
      }
      return op - out;
    }
      #endif
      
      #if _BRIEFLZ
    case P_BRIEFLZ: return blz_pack_level(in, out, inlen, workmem, lev);
      #endif

      #if _BROTLI
    case P_BROTLI: { 
      unsigned lgwin = BROTLI_DEFAULT_WINDOW, mode = BROTLI_DEFAULT_MODE; size_t esize = outsize;
      if(q = strchr(prm,'w'))              lgwin = atoi(q+(q[1]=='='?2:1));     // window specified by local parameter w
      else if(dsize)                       lgwin = bsr32(dsize)-powof2(dsize);  // window specified by global option -d
      else if(lev < 10 || strchr(prm,'W')) lgwin = BROTLI_DEFAULT_WINDOW;       // set default=24 for lev<10
      else                               { lgwin = bsr32(inlen)-powof2(inlen); lgwin = min(lgwin,BROTLI_LARGE_MAX_WINDOW_BITS); }// set large window brotli
      if(q = strchr(prm,'o')) mode = atoi(q+(q[1]=='='?2:1));         
                                                                            // Only for modified brotli by powturbo -------------------------------------
                                                                            brotlidic = brotlictx = brotlirep = 0;
                                                                            if(strchr(prm,'V'))      brotlidic = 1; // Disable builtin dictionary
                                                                            if(strchr(prm,'r'))      brotlirep = 1; // Disable extended reps -1,1,-2,2,-3,3
                                                                            else if(strchr(prm,'R')) brotlirep = 2; // disable all reps
                                                                            if(strchr(prm,'x'))      brotlictx = 1; // disable order-2 lit context
                                                                            if(strchr(prm,'X'))      brotlictx = 2; // disable all lit contexts
                                                                            //-----------------------------------------------------------------------
                                                                           //printf("BROTLI lev=%d lgwin=%d mode=%d l=%d,%d \n", lev, lgwin, mode, inlen, outsize);                                                                         
      int rc = BrotliEncoderCompress(lev, lgwin, (BrotliEncoderMode)mode, (size_t)inlen, (uint8_t*)in, &esize, (uint8_t*)out); // printf("rc=%d ", rc);
      return rc?esize:0;
    }
      #endif

      #if _BZ2_NG
    case P_BZ2_NG:   { unsigned outlen = outsize; return bz2_ng_BZ2_bzBuffToBuffCompress((char *)out, &outlen, (char *)in, inlen, 9, 0, 0)==BZ_OK?outlen:-1; }
      #endif
      #if _BZIP2
    case P_BZIP2:    { unsigned outlen = outsize; return BZ2_bzBuffToBuffCompress((char *)out, &outlen, (char *)in, inlen, 9, 0, 0)==BZ_OK?outlen:-1; }
      #endif

      #if _BZIP3
    case P_BZIP3: { char *q;
      size_t cs = outsize; uint32_t blocksize = lev?lev:16; blocksize = lev*1000000;     //1 << (19 + lev); blocksize = blocksize > (511 << 20) ? (511 << 20) : blocksize; // level 1 = 1 MB, level 3 = 4 MB, level 9 = 256 MB, level 10 = 511 MB
      if(!lev && (q = strchr(prm,'b'))) { blocksize = argtoi(q+(q[1]=='='?2:1), MB); }
      blocksize = CLAMP(blocksize, 65000, 511000000); 
      int rc = bz3_compress(blocksize, (uint8_t*)in, (uint8_t*)out, inlen, &cs);
      return rc == BZ3_OK?cs:0;
    }
      #endif

//=== C =============================================================================================================================
      #if _BLOSC
    case P_BLOSC_LZ:
    case P_BLOSC_LZ4:
    case P_BLOSC_LZ4HC:
    case P_BLOSC_ZLIB:
    case P_BLOSC_ZSTD: {
      char *q;
      int blocksize = (q=strchr(prm,'b'))?atoi(q+(q[1]=='='?2:1)):0;
      int filter0   = strchr(prm,'B')?BLOSC_BITSHUFFLE : strchr(prm,'S')?BLOSC_SHUFFLE : strchr(prm,'D')?BLOSC_FILTER_BYTEDELTA : 0;
      int filter1   = strchr(prm,'e')?BLOSC_DELTA : strchr(prm,'d')?BLOSC_FILTER_BYTEDELTA : strchr(prm,'s')?BLOSC_SHUFFLE:0;
      int typesize  = (q=strchr(prm,'u'))?atoi(q+(q[1]=='='?2:1)):1;
      if(lev == 100) return (filter0 & BLOSC_BITSHUFFLE) ? blosc2_bitshuffle(typesize, inlen, in, out) : blosc2_shuffle(typesize, inlen, in, out);
      return blosccomp(in, inlen, out, outsize, codec - P_BLOSC_LZ, lev, typesize, filter0, filter1, 0, threads, blocksize);
    }
      #endif

      #if _CHAMELEON
    case P_CHAMELEON:  { Chameleon_Reset((Chameleon *)workmem); return lev<2?Chameleon_Encode((Chameleon *)workmem,out,in, inlen):Chameleon2_Encode((Chameleon *)workmem,out,in, inlen); }
      #endif

      #if _CRES
    case P_CRLZP: {  int hashsize = (q = strchr(prm,'h'))?atoi(q+(q[2]=='='?2:1)):16, minlen = (q = strchr(prm,'l'))?atoi(q+(q[2]=='='?2:1)):32; 
      switch(lev) {
        case 0: //return lzp_cpu_bsc(in, in+inlen, out, out+outsize, hashsize, minlen);
        case 1: 
        case 2: return lzp_cpu_rollhash(in, in+inlen, out, out+outsize, hashsize, minlen);
        default: die("fatal lev %d not found for P_CRLZP", lev);
      }
    }
      #endif
  
      #if _CSC
    case P_CSC: {
        CSCProps prop; CSCEncProps_Init(&prop, dsize?bsr32(dsize)-powof2(dsize):(1<<29), lev); CSCEnc_WriteProperties(&prop, (uint8_t*)out, 0);
        MemISeqInStream  si; si.s.Read  = (int(*)(const ISeqInStream *, void *, size_t *))cscread;  si.in  = in;                  si.inlen  = inlen;
        MemISeqOutStream so; so.s.Write = (size_t(*)(const ISeqOutStream *, const void *, size_t  ))cscwrite; so.out = out + CSC_PROP_SIZE; so.outlen = CSC_PROP_SIZE;
        CSCEncHandle eh = CSCEnc_Create(&prop, (ISeqOutStream*)&so, NULL); CSCEnc_Encode(eh, (ISeqInStream*)&si, NULL); CSCEnc_Encode_Flush(eh); CSCEnc_Destroy(eh);
        return so.outlen;
      }
      #endif

      #if _CRUSH
    case P_CRUSH: return crush_compress(lev, in, inlen, out);
      #endif

//=== D =============================================================================================================================
      #if _DENSITY
    case P_DENSITY: 
      switch (lev) {
        case 1: return chameleon_encode((uint8_t *)in, inlen, (uint8_t *)out, outsize);
        case 2: return cheetah_encode(  (uint8_t *)in, inlen, (uint8_t *)out, outsize);
        case 3: return lion_encode(     (uint8_t *)in, inlen, (uint8_t *)out, outsize);
      }
      #endif       

      #if _DOBOZ
    case P_DOBOZ:   { doboz::Compressor c; size_t rc; return c.compress(in,inlen, out, c.getMaxCompressedSize(inlen), rc) == doboz::RESULT_OK ? rc : -1; }
      #endif

//=== F =============================================================================================================================
      #if _FASTLZ
    case P_FASTLZ:  return fastlz_compress_level(lev, in, inlen, out);
      #endif

      #if _FLZMA2
    case P_FLZMA2: return FL2_compressMt(out, outsize, in, inlen, lev, threads?threads:1);
      #endif

      #if _FIRETRAIL
    case P_FIRETRAIL: {
      if(lev == FIRETRAIL_ALGORITHM_WHITE) {
        if(!firetrail_white_ready) {
          size_t tsize = firetrail_table_size();
          uint8_t *tbl = (uint8_t *)malloc(tsize);
          if(tbl && firetrail_train_table((const uint8_t*)in, inlen, tbl, tsize) == tsize) {
            firetrail_encoder_import_table(firetrail_enc, tbl, tsize);
            firetrail_decoder_import_table(firetrail_dec, tbl, tsize);
            firetrail_white_ready = 1;
          }
          free(tbl);
        }
      } else {
        firetrail_encoder_reset(firetrail_enc);
      }
      size_t osize = firetrail_max_compressed_size(inlen); if(osize > outsize) osize = outsize;
      return firetrail_encoder_compress(firetrail_enc, (const uint8_t*)in, inlen, (uint8_t*)out, osize);
    }
      #endif

//=== G =============================================================================================================================
      #if _GIPFELI
    case P_GIPFELI: {
        util::compression::Compressor *c = util::compression::NewGipfeliCompressor();
        util::compression::UncheckedByteArraySink sink((char*) out);
        util::compression::ByteArraySource        src((const char*)in, inlen);
        outlen = c->CompressStream(&src, &sink); delete c; return outlen;
      }
      #endif

      #if _GLZA
    case P_GLZA:  { size_t outsize; return GLZAcomp(inlen, (uint8_t *)in, &outsize, (uint8_t *)out, (FILE *)0, 0)?outsize:0; }
      #endif

      #if _GLYD
    case P_GLYD:   
      switch(lev) {
        case 0: return glyd_compress(               (const uint8_t*)in, inlen, out, outsize);
        case 1: return glyd_compress_max(           (const uint8_t*)in, inlen, out, outsize);
        case 2: return glyd_compress_ultra(         (const uint8_t*)in, inlen, out, outsize);
      }
    case P_GLYDP:   
      switch(lev) {
        case 0: return glyd_compress_parallel(      (const uint8_t*)in, inlen, out, outsize);
        case 1: return glyd_compress_max_parallel(  (const uint8_t*)in, inlen, out, outsize);
        case 2: return glyd_compress_ultra_parallel((const uint8_t*)in, inlen, out, outsize);
      }
      #endif

//=== H =============================================================================================================================
      #if _HEATSHRINK
    case P_HEATSHRINK:   return hscompress(in, inlen, out, outsize, lev);
      #endif

//=== I =============================================================================================================================
      #if _TURBOPFOR
    case P_IC: { unsigned esize = (q=strchr(prm,'u'))?atoi(q+(q[1]=='='?2:1)):4, zzag = strchr(prm,'z')?1:0; inlen/=esize; 
      switch(esize) {
        case 1: return zzag?p4nzenc8(     (uint8_t  *)in, inlen, out):p4nenc8(     (uint8_t  *)in, inlen, out);
        case 2: return zzag?p4nzenc128v16((uint16_t *)in, inlen, out):p4nenc128v16((uint16_t *)in, inlen, out);
        case 4: return zzag?p4nzenc128v32((uint32_t *)in, inlen, out):p4nenc128v32((uint32_t *)in, inlen, out);
        case 8: return zzag?p4nzenc64((uint64_t *)in, inlen, out):p4nenc128v64((uint64_t *)in, inlen, out);
        default: die("size can be only 1,2,4 or 8 ");
      }
    } break;
      #endif

      #if _IGUANA
        #ifdef __x86_64__
    case P_IGUANA:  return (isa >= (IS_AVX512|AVX512VL) )?IguanaComp(in, inlen, out):0;
        #else
    case P_IGUANA:  return IguanaComp((const unsigned char *)in, inlen, (unsigned char *)out);
        #endif
      #endif

      #if _ISA_L
    case P_ISA_L: struct isal_zstream s;
      isal_deflate_stateless_init(&s);
      static unsigned bs_default[] = { ISAL_DEF_LVL0_DEFAULT,     ISAL_DEF_LVL1_DEFAULT,     ISAL_DEF_LVL2_DEFAULT,     ISAL_DEF_LVL3_DEFAULT };
      static unsigned bs_xlarge[]  = { ISAL_DEF_LVL0_EXTRA_LARGE, ISAL_DEF_LVL1_EXTRA_LARGE, ISAL_DEF_LVL2_EXTRA_LARGE, ISAL_DEF_LVL3_EXTRA_LARGE };
      s.level_buf_size = strchr(prm,'x')?bs_xlarge[lev]:bs_default[lev];
      if(lev && !(s.level_buf = (uint8_t *)malloc(s.level_buf_size))) die("igzip:malloc error\n");
      s.next_in       = in;  s.avail_in  = inlen;
      s.next_out      = out; s.avail_out = outsize;
      s.level         = lev;
      s.gzip_flag     = IGZIP_ZLIB_NO_HDR;  // Decompression error with gzip_flag=IGZIP_ZLIB or gzip_flag=IGZIP_GZIP
      if(strchr(prm,'d')) s.gzip_flag = IGZIP_DEFLATE;
      if(strchr(prm,'g')) s.gzip_flag = IGZIP_GZIP_NO_HDR;
      isal_deflate_stateless(&s);
      if(s.level_buf) free(s.level_buf);
      return s.total_out;
      #endif

//=== K =============================================================================================================================
      #if _KANZI
    case P_KANZI: { size_t bsize = (q = strchr(prm,'b'))?argtoi(q+(q[1]=='='?2:1), MB):0; bsize = CLAMP(bsize, 0, (1<<30)); return kanzi_compress((char *)in, inlen, (char *)out, outsize, threads?threads:1, lev, bsize); }
      #endif
      
//=== L =============================================================================================================================
      #if _LIB
    case P_LIB: { struct sdefl sdefl = {0}; return sdeflate(&sdefl, out, in, inlen, lev); }
      #endif

      #if _LIBBSC
    #define BSC_MODE LIBBSC_FEATURE_FASTMODE | (strchr(prm,'P')?LIBBSC_FEATURE_LARGEPAGES:0) | (strchr(prm,'t')?LIBBSC_FEATURE_MULTITHREADING:0)      
    case P_LIBBSC: {  if(inlen > 1024*1024*1024) die("bsc max. blocksize = 1024m\n"); 
      int ec = (q=strchr(prm,'e'))?atoi(q+(q[1]=='='?2:1)):1; ec = ec==0?3:(ec>3?3:ec);  
      return bsc_compress(in, out, inlen, strchr(prm,'H')?atoi(q+(q[1]=='='?2:1)):15, strchr(prm,'l')?atoi(q+(q[1]=='='?2:1)):72, lev<3?1:lev, ec, BSC_MODE);   //int bsc_compress_mt(const unsigned char * input, unsigned char * output, int n, int lzpHashSize, int lzpMinLen, int blockSorter, int coder, int features, int threads);
    }
    case P_LIBBSCC: return bsc_coder_compress(in, out, inlen, lev, BSC_MODE);
    case P_LIBBSCBWT: outlen = inlen+4;
      if(!lev) { memcpy(out+4, in, inlen); ctou32(out) = bsc_bwt_encode(out+4, inlen, 0, NULL, BSC_MODE); return inlen+4; }
      else { int32_t fs = 1<<20, *sa = (int32_t *)malloc(inlen*sizeof(sa[0])+fs); if(!sa) die("malloc error sais\n");
        if(lev == 3) {
          int m = calcmod(inlen), idxnum = (inlen-1)/m + 1;
            #ifdef LIBSAIS_OPENMP
          libsais_bwt_aux_omp(in, out+idxnum*4, sa, inlen, fs/4, NULL, m, (int32_t *)out, threads?threads:1);
            #else
          libsais_bwt_aux(in, out+idxnum*4, sa, inlen, fs/4, NULL, m, (int32_t *)out);
            #endif          
          outlen = inlen+idxnum*4; 
        }
        else { ctou32(out) = lev==1?libsais_bwt(in, out+4, sa, inlen, fs/4, NULL):libsais_bwt_cyclic(in, out+4, sa, inlen, fs/4, NULL); } 
        free(sa); return outlen; 
      }
    case P_LIBBSCLZP: { int hashsize = (q = strchr(prm,'h'))?atoi(q+(q[2]=='='?2:1)):16, minlen = (q = strchr(prm,'l'))?atoi(q+(q[2]=='='?2:1)):32; 
      return bsc_lzp_compress(in, out, inlen, hashsize, minlen, BSC_MODE); 
   }
    case P_ST: { memcpy(out+4,in, inlen); ctou32(out) = bsc_st_encode(out+4, inlen, lev, 0); return inlen+4; }
      #endif

      #if _LIBDEFLATE
    case P_LIBDEFLATE:  {
       struct libdeflate_compressor *dc = libdeflate_alloc_compressor(lev);
            if(strchr(prm,'d')) outlen = libdeflate_deflate_compress(dc,in, inlen,out, outsize);
       else if(strchr(prm,'g')) outlen = libdeflate_gzip_compress(   dc,in, inlen,out, outsize);
       else                     outlen = libdeflate_zlib_compress(  dc,in, inlen,out, outsize);
       libdeflate_free_compressor(dc); 
       return outlen;
      }
      #endif

      #if _LIBLZF
    case P_LIBLZF:    return lzf_compress(in, inlen, out, outsize);
      #endif

      #if _LIBSLZ
    case P_LIBSLZ: { if(lev > 4) lev = 4;
      unsigned blk = 16384 << lev;
      struct slz_stream strm;
            if(strchr(prm,'d')) slz_init(&strm, !!lev, SLZ_FMT_DEFLATE);
       else if(strchr(prm,'g')) slz_init(&strm, !!lev, SLZ_FMT_GZIP);
       else                     slz_init(&strm, !!lev, SLZ_FMT_ZLIB);
      unsigned char *ip, *op=out;
      for(ip = in, in += inlen; ip < in; ) {
        unsigned iplen = in - ip; iplen = iplen>blk?blk:iplen;
        op += slz_encode(&strm, op, ip, iplen, in-ip > blk);
        ip += iplen;
      }
      op += slz_finish(&strm, op);
      return op - out;
    }
      #endif

      #if _LIBLZG
    case P_LIBLZG: { lzg_encoder_config_t cfg; LZG_InitEncoderConfig(&cfg); cfg.fast = LZG_TRUE; cfg.level = lev; return LZG_Encode(in, inlen, out, outsize, &cfg); }
      #endif

      #if _LIZARD
    case P_LIZARD: return Lizard_compress((const char*)in, (char*)out, inlen, outsize, lev);
      #endif
      
      #if _LZ0
    case P_LZ0: { lz0_config cfg={0}; lz0_stats st={0}; unsigned char *raw = NULL; size_t rsz = 0; lz0_config_level(&cfg, lev); if(lz0_compress(in, inlen, &raw, &rsz, &cfg, &st)) return 0;
      memcpy(out, raw, rsz); free(raw); return rsz;
    } 
      #endif

      #if _ZX0
    case P_ZX0: { unsigned char *pout; size_t outlen; if(zx0_compress_c(in, inlen, &pout, &outlen)) return 0; memcpy(out, pout, outlen); free(pout); return outlen; }
      #endif

      #if _LZ4
    case P_LZ4:
      if(strchr(prm,'F')) { return !lev?LZ4_compress_fast((char *)in, (char *)out, inlen, outsize, 4):(lev<9?LZ4_compress_default((char *)in, (char *)out, inlen, outsize):LZ4_compress_HC((char *)in, (char *)out, inlen, outsize, lev)); }
      else { 
        LZ4F_cctx *cctx;             LZ4F_createCompressionContext(&cctx, LZ4F_VERSION);
        LZ4F_preferences_t    opts = LZ4F_INIT_PREFERENCES;
        opts.compressionLevel      = lev;
        opts.favorDecSpeed         = strchr(prm,'s')?1:0;
        opts.autoFlush             = strchr(prm,'f')?1:0;
        opts.frameInfo.blockMode   = LZ4F_blockIndependent;
        opts.frameInfo.contentSize = inlen;
        opts.frameInfo.blockSizeID = (q=strchr(prm,'B'))?(LZ4F_blockSizeID_t)atoi(q+(q[1]=='='?2:1)):LZ4F_max4MB;
        opts.frameInfo.blockSizeID = CLAMP(opts.frameInfo.blockSizeID, LZ4F_default, LZ4F_max4MB);
        opts.nbWorkers             = threads;  
        size_t rc = LZ4F_compressFrame_usingCDict(cctx, out, outsize, in, inlen, NULL, &opts); // : LZ4F_compressFrame(out, outsize, in, inlen, &opts);
        LZ4F_freeCompressionContext(cctx);
        return LZ4F_isError(rc)?0:rc;
      }
      #endif

      #if _CH
    case P_LZ4CH: return LZ4C::compress((const char *)in, inlen, (char *)out);
      #endif

      #if _LZ4ULTRA
    case P_LZ4ULTRA:
      if(!strchr(prm,'Z')) {
        unsigned nFlags = 0;
        if(strchr(prm,'c')) nFlags |= LZ4ULTRA_FLAG_FAVOR_RATIO;
        if(strchr(prm,'r')) nFlags |= LZ4ULTRA_FLAG_RAW_BLOCK;
        if(strchr(prm,'i')) nFlags |= LZ4ULTRA_FLAG_INDEP_BLOCKS;
        if(strchr(prm,'l')) nFlags |= LZ4ULTRA_FLAG_LEGACY_FRAMES;
        if(lev>9) lev = 9; lev -= 2; lev = max(lev,7); //lz4 levels 9..12 -> lzultra 4..7
        return lz4ultra_compress_inmem(in, out, inlen, outsize, nFlags, lev);
      } // else fall through to compression with lz4
      #endif

      #if _LZAV
    case P_LZAV: 
          return (lev == 1)?lzav_compress_default((char *)in, (char *)out, inlen, outsize):lzav_compress_hi((char *)in, (char *)out, inlen, outsize);
      #endif

      #if _LZFSE
    case P_LZFSE : return lzfse_encode_buffer(out, outsize, in, inlen, workmem);
      #endif

      #if _LZFSEA
    case P_LZFSEA : return compression_encode_buffer(out, outsize, in, inlen, workmem, COMPRESSION_LZFSE);
      #endif

      #if _LZHAM
    case P_LZHAM: { static int dicbits[] = { 24, 24, 24, 26, 29, 29 }; lzham_compress_params p; memset(&p, 0, sizeof(p)); p.m_struct_size = sizeof(p);
                               p.m_dict_size_log2                    = out[0] = dsize?(bsr32(dsize)-powof2(dsize)):dicbits[lev]; //printf("[%u,%u] ", dsize, p.m_dict_size_log2);
                               p.m_level                             = (lzham_compress_level)lev;
                               p.m_compress_flags                   |= LZHAM_COMP_FLAG_FORCE_SINGLE_THREADED_PARSING;
                               p.m_compress_flags                   |= strchr(prm,'x')?LZHAM_COMP_FLAG_EXTREME_PARSING:0;
                               p.m_max_helper_threads                = threads?threads:1; 
        if(q=strstr(prm,"fb")) p.m_fast_bytes                        = atoi(q+(q[2]=='='?3:2));
        if(q=strchr(prm,'x'))  { unsigned x = atoi(q+(q[1]=='='?2:1)); p.m_extreme_parsing_max_best_arrivals = x<4?4:x; }
                               p.m_table_update_rate                 = LZHAM_DEFAULT_TABLE_UPDATE_RATE;
        size_t outlen        = outsize;
        lzham_uint32 adler32 = 0;
        lzham_compress_status_t rc = lzham_compress_memory(&p, (lzham_uint8*)out+1, &outlen, (const lzham_uint8 *)in, inlen, &adler32);
        return rc == LZHAM_COMP_STATUS_SUCCESS?outlen:-rc;
    }
      #endif

      #if _LZJODY
    case P_LZJODY : return lzjody_compress(in, out, 0, inlen);
      #endif

      #if _LZLIB
    case P_LZLIB:  { long outlen=outsize; unsigned ds = dsize?dsize:option_mapping[lev].dictionary_size, mlen=option_mapping[lev].match_len_limit;
      if(q=strstr(prm,"fb")) mlen = atoi(q+(q[2]=='='?3:2)); if(ds > inlen) ds = inlen; //printf("(%u,%d,%u)", ds, mlen, inlen);
      bbcompress( (const uint8_t *)in, inlen, (uint8_t *)out, &outlen,  ds, mlen); return outlen;
    }
      #endif

      #if _LZMA
        #if __x86_64__
           #define DICSIZE (1<<30)
        #else
           #define DICSIZE (1<<27)
        #endif
    case P_LZMA: { CLzmaEncProps p; LzmaEncProps_Init(&p); p.level = lev; p.numThreads = 1; char *q;
      if(q=strstr(prm,"lc")) p.lc         = atoi(q+(q[2]=='='?3:2));
      if(q=strstr(prm,"lp")) p.lp         = atoi(q+(q[2]=='='?3:2));
      if(q=strstr(prm,"pb")) p.pb         = atoi(q+(q[2]=='='?3:2));
      if(q=strstr(prm,"fb")) p.fb         = atoi(q+(q[2]=='='?3:2));else if(q=strstr(prm,"nice=")) p.fb = atoi(q+5);
      if(q=strstr(prm,"mc")) p.mc         = atoi(q+(q[2]=='='?3:2));
      if(q=strstr(prm,"mt")) threads = atoi(q+(q[2]=='='?3:2));
                             p.numThreads = threads?threads:1;
      if(q=strchr(prm,'a'))  p.algo       = atoi(q+(q[1]=='='?2:1));
      if(q=strstr(prm,"mf=bt")) p.btMode  = 1, p.numHashBytes = atoi(q+5);
      if(q=strstr(prm,"mf=hc")) p.btMode  = 0, p.numHashBytes = atoi(q+5);
      if(dsize) p.dictSize = dsize; if(p.dictSize>inlen) p.dictSize=inlen; if(p.dictSize>DICSIZE) p.dictSize=DICSIZE; //printf("dsize=%u, %d,%d,%d:%d, %d,%d, %d,%d\n ", p.dictSize, p.lc,p.lp,p.pb,p.fb, p.mc,p.algo, p.btMode,p.numHashBytes);
      LzmaEncProps_Normalize(&p);
      SizeT psize = LZMA_PROPS_SIZE, outlen = outsize - LZMA_PROPS_SIZE;
      return LzmaEncode(out+LZMA_PROPS_SIZE, &outlen, in, inlen, &p, out, &psize, 0, NULL, &g_Alloc, &g_Alloc) == SZ_OK?outlen+LZMA_PROPS_SIZE:0;
    }
      #endif

      #if _LZMAT
    case P_LZMAT:   { MP_U32 outs=outsize; int rc = lzmat_encode(out, &outs, in, inlen); return rc == LZMAT_STATUS_OK ? outs : 0; }
      #endif

      #if _LZO
    case P_LZO1b:   { lzo_uint out_len;
         lev<  9?  lzo1b_1_compress(in, inlen, out, &out_len, workmem):
        (lev< 99?  lzo1b_9_compress(in, inlen, out, &out_len, workmem):
        (lev<999? lzo1b_99_compress(in, inlen, out, &out_len, workmem):
        (        lzo1b_999_compress(in, inlen, out, &out_len, workmem))));
        return out_len;
      }
    case P_LZO1c:   { lzo_uint out_len;
         lev<  9?  lzo1c_1_compress(in, inlen, out, &out_len, workmem):
        (lev< 99?  lzo1c_9_compress(in, inlen, out, &out_len, workmem):
        (lev<999? lzo1c_99_compress(in, inlen, out, &out_len, workmem):
        (        lzo1c_999_compress(in, inlen, out, &out_len, workmem))));
        return out_len;
      }
    case P_LZO1f:   { lzo_uint out_len; lev<999?  lzo1f_1_compress(in, inlen, out, &out_len, workmem):lzo1f_999_compress(in, inlen, out, &out_len, workmem); return out_len; }
    case P_LZO1x: { lzo_uint out_len;
         lev< 11?  lzo1x_1_compress(in, inlen, out, &out_len, workmem):
        (lev< 12? lzo1x_1_11_compress(in, inlen, out, &out_len, workmem):
        (lev< 15? lzo1x_1_12_compress(in, inlen, out, &out_len, workmem):
        (lev<999? lzo1x_1_15_compress(in, inlen, out, &out_len, workmem):
        (        lzo1x_999_compress(in, inlen, out, &out_len, workmem)))));
        return out_len;
      }
    case P_LZO1y:   { lzo_uint out_len; lev<999?  lzo1y_1_compress(in, inlen, out, &out_len, workmem):lzo1y_999_compress(in, inlen, out, &out_len, workmem); return out_len; }
    case P_LZO1z:   { lzo_uint out_len; lzo1z_999_compress(in, inlen, out, &out_len, workmem); return out_len; }
    case P_LZO2a:   { lzo_uint out_len; lzo2a_999_compress(in, inlen, out, &out_len, workmem); return out_len; }
      #endif

      #if _LZOMA
    case P_LZOMA:   return lzomapack(in, inlen, out, lev);
      #endif

      #if _LZRAVEN
    case P_LZRAVEN: { return lzraven_encode_buffer(out, outsize, in, inlen, workmem); }
      #endif

      #if _LZSA
    case P_LZSA:  {
      unsigned nFlags = 0, nMinMatchSize=4, nFormatVersion=1; char *q;
      if(strchr(prm,'c')) nFlags |= LZSA_FLAG_FAVOR_RATIO;
      if(strchr(prm,'r')) nFlags |= LZSA_FLAG_RAW_BLOCK;
      if(q=strchr(prm,'f')) nFormatVersion = atoi(q+(q[1]=='='?2:1)); if(nFormatVersion < 1) nFormatVersion=1; if(nFormatVersion > 2) nFormatVersion=2;
      if(q=strchr(prm,'l')) nMinMatchSize = atoi(q+(q[1]=='='?2:1));
      return lzsa_compress_inmem(in, out, inlen, outsize, nFlags, nMinMatchSize, nFormatVersion);
    }
     #endif

      #if _LZSS
    case P_LZSS1:   { return lzss_encode(in, inlen, out, 0); }
    case P_LZSS2:   { return lzss_encode(in, inlen, out, 1); }
      #endif

      #if _LZSSE
    case P_LZSSE2: {            LZSSE2_OptimalParseState *s = LZSSE2_MakeOptimalParseState(inlen); if(!s) return 0; outlen = LZSSE2_CompressOptimalParse( s, in, inlen, out, outsize, lev ); LZSSE2_FreeOptimalParseState(s); return outlen; }
    case P_LZSSE4: if(lev==0) { LZSSE4_FastParseState    *s = LZSSE4_MakeFastParseState();                          outlen = LZSSE4_CompressFast(         s, in, inlen, out, outsize      ); LZSSE4_FreeFastParseState(s);    return outlen; }
                   else {       LZSSE4_OptimalParseState *s = LZSSE4_MakeOptimalParseState(inlen); if(!s) return 0; outlen = LZSSE4_CompressOptimalParse( s, in, inlen, out, outsize, lev ); LZSSE4_FreeOptimalParseState(s); return outlen; }
    case P_LZSSE8: if(lev==0) { LZSSE8_FastParseState    *s = LZSSE8_MakeFastParseState();                          outlen = LZSSE8_CompressFast(         s, in, inlen, out, outsize      ); LZSSE8_FreeFastParseState(s);    return outlen; }
                   else {       LZSSE8_OptimalParseState *s = LZSSE8_MakeOptimalParseState(inlen); if(!s) return 0; outlen = LZSSE8_CompressOptimalParse( s, in, inlen, out, outsize, lev ); LZSSE8_FreeOptimalParseState(s); return outlen; }

      #endif

//=== M =============================================================================================================================
      #if _MBROTLI
    case P_MBROTLI: { 
      unsigned lgwin = BROTLI_DEFAULT_WINDOW, mode = BROTLI_DEFAULT_MODE; size_t esize = outsize;
      if(q = strchr(prm,'w'))              lgwin = atoi(q+(q[1]=='='?2:1));     // window specified by local parameter w
      else if(dsize)                       lgwin = bsr32(dsize)-powof2(dsize);  // window specified by global option -d
      else if(lev < 10 || strchr(prm,'W')) lgwin = BROTLI_DEFAULT_WINDOW;       // set default=24 for lev<10
      else                               { lgwin = bsr32(inlen)-powof2(inlen); lgwin = min(lgwin,BROTLI_LARGE_MAX_WINDOW_BITS); }// set large window brotli
      int rc = mbrotli_compress((const uint8_t*)in, inlen, (uint8_t*)out, &esize, lev, lgwin);
      return rc?0:esize;
    }
      #endif

      #if _MEMLZ
    case P_MEMLZ: return memlz_compress(out, in, inlen); // memlz_reset((memlz_state*)workmem); return memlz_stream_compress(out, in, inlen, (memlz_state*)workmem);
      #endif

      #if _MINLZ
    case P_MINLZ: { int64_t rc = _mlzcompresslevel(in, inlen, out, outsize, lev);  return rc; }
      #endif

      #if _CH
    case P_MINLZCH: { int64_t rc = _mlzchcompress(in, inlen, out, outsize, lev); return rc; }
      #endif

      #if _MINLZRS
    case P_MINLZRS: { int64_t rc = _mlzrscompress(in, inlen, out, outsize, lev); return rc; }
      #endif

      #if _MINLZC
    case P_MINLZC: return minlz_compress(in, inlen, out, outsize, lev); 
      #endif

      #if _MINIZ
    case P_MINIZ:   { uLongf outlen = outsize; int rc = mz_compress2(out, &outlen, in, inlen, lev); if (rc != Z_OK) printf("miniz compress2 rc=%d\n", rc); return outlen; }
      #endif

      #if _MISA77
    case P_MISA77: return misa77::compress(in, inlen, out, outsize, misa77::config(lev));
      #endif

      #if _MSCOMPRESS
    case P_MSCOMPRESS: { size_t outlen=outsize; return ms_compress((MSCompFormat)lev, in, inlen, out, &outlen)?0:outlen; }
      #endif

      #if _MWLZ
    case P_MWLZ: return mwlz_compress(in, inlen, out, outsize, MWLZ_DICT_FREEZE);
      #endif

      #if _MZIP
    case P_MZIP: return mzip_compress(in, inlen, out, lev);
      #endif

      #if _MZSTD
    case P_MZSTD: { size_t rc = outsize; return mzstd_compress((const uint8_t*)in, inlen, (uint8_t*)out, &rc, lev) == MZSTD_OK ? rc : 0; } break; 
      #endif

//=== N =============================================================================================================================
      #if _NZ1
    case P_NZ1: return nanozip_compress(in, inlen, out, outsize, ((1 << 16) - 1));
      #endif

//=== O =============================================================================================================================
      #if _ORZ
    case P_ORZ: { OrzBuffer cb = {0}; cb.capacity = outsize; int rc = orz_encode((const uint8_t *)in, inlen, lev, &cb); 
      if(rc != ORZ_OK) return 0; outlen = cb.len; memcpy(out, cb.data, cb.len); orz_buffer_free(&cb); return outlen;
    }
      #endif

      #if _OPENZL
    case P_OPENZL_U8:     { char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_integer_t<uint8_t >(inlen, lev, windowLog); int64_t rc = ozl_compress((char *)in, inlen, (char *)out, outsize, p); ozl_deinit(p); return rc;}
    case P_OPENZL_I8:     { char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_integer_t<uint8_t >(inlen, lev, windowLog); int64_t rc = ozl_compress((char *)in, inlen, (char *)out, outsize, p); ozl_deinit(p); return rc;}
    case P_OPENZL_U16:    { char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_integer_t<uint16_t>(inlen, lev, windowLog); int64_t rc = ozl_compress((char *)in, inlen, (char *)out, outsize, p); ozl_deinit(p); return rc;}
    case P_OPENZL_I16:    { char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_integer_t<uint16_t>(inlen, lev, windowLog); int64_t rc = ozl_compress((char *)in, inlen, (char *)out, outsize, p); ozl_deinit(p); return rc;}
    case P_OPENZL_U32:    { char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_integer_t<uint32_t>(inlen, lev, windowLog); int64_t rc = ozl_compress((char *)in, inlen, (char *)out, outsize, p); ozl_deinit(p); return rc;}
    case P_OPENZL_I32:    { char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_integer_t<uint32_t>(inlen, lev, windowLog); int64_t rc = ozl_compress((char *)in, inlen, (char *)out, outsize, p); ozl_deinit(p); return rc;}
    case P_OPENZL_U64:    { char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_integer_t<uint64_t>(inlen, lev, windowLog); int64_t rc = ozl_compress((char *)in, inlen, (char *)out, outsize, p); ozl_deinit(p); return rc;}
    case P_OPENZL_I64:    { char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_integer_t<uint64_t>(inlen, lev, windowLog); int64_t rc = ozl_compress((char *)in, inlen, (char *)out, outsize, p); ozl_deinit(p); return rc;}
    case P_OPENZL_SERIAL: { char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_serial(             inlen, lev, windowLog); int64_t rc = ozl_compress((char *)in, inlen, (char *)out, outsize, p); ozl_deinit(p); return rc;} break; 
    case P_OPENZL_GENERIC:{ char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_generic(            inlen, lev, windowLog); int64_t rc = ozl_compress((char *)in, inlen, (char *)out, outsize, p); ozl_deinit(p); return rc;} break;
    case P_OPENZL_ZSTD:   { char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_zstd(               inlen, lev, windowLog); int64_t rc = ozl_compress((char *)in, inlen, (char *)out, outsize, p); ozl_deinit(p); return rc;} break;
    case P_OPENZL_LZ4:    { char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_lz4(                inlen, lev, windowLog); int64_t rc = ozl_compress((char *)in, inlen, (char *)out, outsize, p); ozl_deinit(p); return rc;} break;
    case P_OPENZL_TP:     ZS_transposeEncode(out, in, inlen / lev, lev);  return inlen;
        #if _OZLCSV  
    case P_OPENZL_CSV:    { size_t blksize = (q = strchr(prm,'b'))?argtoi(q+(q[1]=='='?2:1), MB):20000000; int sep = (q=strchr(prm,'s'))?*(q+(q[1]=='='?2:1)):',';
      return ozl_csvcomp(in, inlen, out, outsize, lev, blksize, strchr(prm,'W')?0:1, sep, strchr(prm,'N')?1:0);
    }
        #endif
      #endif

      #if _OODLE
    case P_OODLE: {
      int nodll = strchr(prm,'c')?1:0, level = abs(lev), comp = level/10; level = (level>99?level-100:level)%10; if(lev<0) level = -level;    
      if(!nodll) {
    OodleLZ_CompressOptions copts = *OodleLZ_CompressOptions_GetDefault_(comp, level);
        return OodleLZ_Compress_?OodleLZ_Compress_(comp, in, inlen, out, level, &copts, 0, 0, 0, 0):0;
      } 
        #if _OODLESRC
      else {
     OodleLZ_CompressOptions copts = *OodleLZ_CompressOptions_GetDefault(comp, level);
        return OodleLZ_Compress(comp, in, inlen, out, level, &copts, 0, 0, 0, 0);
      }
    #endif
    }
      #endif

      #if _OODLE_EC
    case P_OODLE_HUF: {int  huff_type = 0;/*strchr(prm,'t')?3:6;*/ unsigned rc = oodle_huff_encode((const unsigned char *)in, inlen, out+1, outsize, &huff_type); out[0]=huff_type; return rc+1; } 
    case P_OODLE_ANS: return oodle_tans_encode((const unsigned char *)in, inlen, out, outsize);
      #endif     

//=== P =============================================================================================================================
      #if _PCODEC0
    case P_PCODECI8:
    case P_PCODECU8:
    case P_PCODECI16:
    case P_PCODECU16:
    case P_PCODECF16:
    case P_PCODECI32:
    case P_PCODECU32:
    case P_PCODECF32:
    case P_PCODECI64:
    case P_PCODECU64:
    case P_PCODECF64: pco_ini(); break;  
      #endif     

      #if _PCODEC
    case P_PCODECI8:  { size_t w=0; struct PcoChunkConfig config; memset(&config,0, sizeof(config)); config.compression_level = lev; pco_compress(in, inlen,   PCO_TYPE_I8,  &config, out, outsize, &w); return w; } break;
    case P_PCODECU8:  { size_t w=0; struct PcoChunkConfig config; memset(&config,0, sizeof(config)); config.compression_level = lev; pco_compress(in, inlen,   PCO_TYPE_U8,  &config, out, outsize, &w); return w; } break;
    
    case P_PCODECI16: { size_t w=0; struct PcoChunkConfig config; memset(&config,0, sizeof(config)); config.compression_level = lev; pco_compress(in, inlen/2, PCO_TYPE_I16, &config, out, outsize, &w); return w; } break;
    case P_PCODECU16: { size_t w=0; struct PcoChunkConfig config; memset(&config,0, sizeof(config)); config.compression_level = lev; pco_compress(in, inlen/2, PCO_TYPE_U16, &config, out, outsize, &w); return w; } break;
    case P_PCODECF16: { size_t w=0; struct PcoChunkConfig config; memset(&config,0, sizeof(config)); config.compression_level = lev; pco_compress(in, inlen/2, PCO_TYPE_F16, &config, out, outsize, &w); return w; } break;
    case P_PCODECI32: { size_t w=0; struct PcoChunkConfig config; memset(&config,0, sizeof(config)); config.compression_level = lev; pco_compress(in, inlen/4, PCO_TYPE_I32, &config, out, outsize, &w); return w; } break;
    case P_PCODECU32: { size_t w=0; struct PcoChunkConfig config; memset(&config,0, sizeof(config)); config.compression_level = lev; pco_compress(in, inlen/4, PCO_TYPE_U32, &config, out, outsize, &w); return w; } break;
    case P_PCODECF32: { size_t w=0; struct PcoChunkConfig config; memset(&config,0, sizeof(config)); config.compression_level = lev; pco_compress(in, inlen/4, PCO_TYPE_F32, &config, out, outsize, &w); return w; } break;
    case P_PCODECI64: { size_t w=0; struct PcoChunkConfig config; memset(&config,0, sizeof(config)); config.compression_level = lev; pco_compress(in, inlen/8, PCO_TYPE_I64, &config, out, outsize, &w); return w; } break;
    case P_PCODECU64: { size_t w=0; struct PcoChunkConfig config; memset(&config,0, sizeof(config)); config.compression_level = lev; pco_compress(in, inlen/8, PCO_TYPE_U64, &config, out, outsize, &w); return w; } break;
    case P_PCODECF64: { size_t w=0; struct PcoChunkConfig config; memset(&config,0, sizeof(config)); config.compression_level = lev; pco_compress(in, inlen/8, PCO_TYPE_F64, &config, out, outsize, &w); return w; } break;
      #endif
      #if _PCODEC0
    case P_PCODECI8:  if(pco_compress) { size_t w=0; struct PcoChunkConfig config; memset(&config,0, sizeof(config)); config.compression_level = lev; pco_compress(in, inlen,   PCO_TYPE_I8,  &config, out, outsize, &w); return w; } break;
    case P_PCODECU8:  if(pco_compress) { size_t w=0; struct PcoChunkConfig config; memset(&config,0, sizeof(config)); config.compression_level = lev; pco_compress(in, inlen,   PCO_TYPE_U8,  &config, out, outsize, &w); return w; } break;
    
    case P_PCODECI16: if(pco_compress) { size_t w=0; struct PcoChunkConfig config; memset(&config,0, sizeof(config)); config.compression_level = lev; pco_compress(in, inlen/2, PCO_TYPE_I16, &config, out, outsize, &w); return w; } break;
    case P_PCODECU16: if(pco_compress) { size_t w=0; struct PcoChunkConfig config; memset(&config,0, sizeof(config)); config.compression_level = lev; pco_compress(in, inlen/2, PCO_TYPE_U16, &config, out, outsize, &w); return w; } break;
    case P_PCODECF16: if(pco_compress) { size_t w=0; struct PcoChunkConfig config; memset(&config,0, sizeof(config)); config.compression_level = lev; pco_compress(in, inlen/2, PCO_TYPE_F16, &config, out, outsize, &w); return w; } break;
    case P_PCODECI32: if(pco_compress) { size_t w=0; struct PcoChunkConfig config; memset(&config,0, sizeof(config)); config.compression_level = lev; pco_compress(in, inlen/4, PCO_TYPE_I32, &config, out, outsize, &w); return w; } break;
    case P_PCODECU32: if(pco_compress) { size_t w=0; struct PcoChunkConfig config; memset(&config,0, sizeof(config)); config.compression_level = lev; pco_compress(in, inlen/4, PCO_TYPE_U32, &config, out, outsize, &w); return w; } break;
    case P_PCODECF32: if(pco_compress) { size_t w=0; struct PcoChunkConfig config; memset(&config,0, sizeof(config)); config.compression_level = lev; pco_compress(in, inlen/4, PCO_TYPE_F32, &config, out, outsize, &w); return w; } break;
    case P_PCODECI64: if(pco_compress) { size_t w=0; struct PcoChunkConfig config; memset(&config,0, sizeof(config)); config.compression_level = lev; pco_compress(in, inlen/8, PCO_TYPE_I64, &config, out, outsize, &w); return w; } break;
    case P_PCODECU64: if(pco_compress) { size_t w=0; struct PcoChunkConfig config; memset(&config,0, sizeof(config)); config.compression_level = lev; pco_compress(in, inlen/8, PCO_TYPE_U64, &config, out, outsize, &w); return w; } break;
    case P_PCODECF64: if(pco_compress) { size_t w=0; struct PcoChunkConfig config; memset(&config,0, sizeof(config)); config.compression_level = lev; pco_compress(in, inlen/8, PCO_TYPE_F64, &config, out, outsize, &w); return w; } break;
      #endif

      #if _PITHY
    case P_PITHY: return pithy_Compress((const char *)in, inlen, (char *)out, outsize, lev);
      #endif

      #if _PULSAR
    case P_PULSAR: { uint8_t *pout; size_t cs; int rc = pulsar_encode_c((const uint8_t *)in, inlen, &pout, &cs); if(cs > 0) memcpy(out, pout, cs); free(pout); return cs;}
      #endif

      #if _PYSAP
    case P_PYSAP: { CsObjectInt c; SAP_INT bytes_read, bytes_written; int rc = c.CsInitCompr((SAP_BYTE *)out, inlen, lev); out += CS_HEAD_SIZE; outsize -= CS_HEAD_SIZE;
        c.CsCompr(inlen, in, inlen, out, outsize, lev, &bytes_read, &bytes_written); return bytes_written+CS_HEAD_SIZE;
      }
      #endif

//=== Q =============================================================================================================================
      #if _QUICKLZ
    case P_QUICKLZ: { memset(workmem,0,workmemsize); return lev<=1?qlz_compress1((char *)in, (char *)out, inlen, workmem):(lev<=2?qlz_compress2((char *)in, (char *)out, inlen, workmem):qlz_compress3((char *)in, (char *)out, inlen, workmem)); }
      #endif
      
//=== S =============================================================================================================================
      #if _SHOCO
    case P_SHOCO:    return shoco_compress((const char *)in, inlen, (char *)out, outsize);
      #endif

      #if _SMAZ
    case P_SMAZ:     return smaz_compress((const char *)in, inlen, (char *)out, outsize);
      #endif

      #if _SHRINKER
    case P_SHRINKER: return shrinker_compress((char *)in, (char *)out, inlen);
      #endif

      #if _SMALLZ4
    case P_SMALLZ4:
      if(!strchr(prm,'Z')) { gip = in; giend = in+inlen; gop = out; if(lev>9) lev=9; if(lev<4) lev=4; smallz4::lz4(getbytes,sendbytes,((1<<(7+lev))-1),false); return gop-out; }
      #endif

      #if _SNAPPY
        #if __cplusplus
    case P_SNAPPY:    { size_t outlen=outsize; snappy::RawCompress((char *)in, inlen, (char*)out, &outlen); return outlen;}
        #else
    case P_SNAPPY:    { size_t outlen=outsize; int rc = snappy_compress(in, inlen, out, &outlen); return outlen;}
        #endif
      #endif

      #if _SNAPPY_C
    case P_SNAPPY_C:   { size_t outlen=outsize; int rc = snappy_compress(&env, (const char *)in, inlen, (char *)out, &outlen); return outlen;}
      #endif

      #if _SZSTD
    case P_SZSTD: return szstd_ZSTD_compress((void *)out, outsize, (const void*)in, inlen, lev);
      #endif

//=== T =============================================================================================================================
      #if _TAMP
    case P_TAMP: { int64_t rc = 0;
      TampConf conf = {
        .window                = (uint16_t)lev, // describes the size of the decompression buffer in bits. A 10-bit window represents a 1024-byte buffer. Must be in range [8, 15], representing [256, 32678] byte windows.
        .literal               = 8,
        .use_custom_dictionary = false
      };
      TampCompressor compressor;
      tamp_compressor_init(&compressor, &conf, (unsigned char *)workmem);
      tamp_compressor_compress_and_flush(&compressor, (unsigned char*)out, outsize, (size_t *)&rc, (unsigned char *)in, inlen, NULL, false);
      return rc;
    } break;
      #endif

      #if _TCOBS
    case P_TCOBS:     return TCOBSEncode( out, in, inlen);
      #endif

      #if _TINYUZ
    case P_TINYUZ: { static const tuz_size_t tDictSizes[] = {255, 1<<10, 4<<10, 32<<10, 1<<20};
      hpatch_TStreamOutput out_stream;
      mem_as_hStreamOutput(&out_stream, out, out+outsize);
      hpatch_TStreamInput in_stream;
      mem_as_hStreamInput(&in_stream, in, in+inlen);
      tuz_TCompressProps props = tuz_kDefaultCompressProps;
      props.dictSize           = tDictSizes[lev];
      props.threadNum          = threads;                   // props.maxSaveLength=255;
      hpatch_StreamPos_t codeSize = tuz_compress(&out_stream, &in_stream, &props);
      return (int)codeSize;
   }
      #endif

      #if _TORNADO
    case P_TORNADO:   return torcompress(lev, in, out, inlen);
      #endif

      #if _TOVYCT
    case P_TOVYCT: { int64_t rc = tvct_compress3(in, (size_t)inlen, out, outsize, threads, 0, 1, 0, 1, 0, 4); return (rc <= 0 || (size_t)rc > outsize)?0:rc; }
      #endif

      #if _TSQ
    case P_TSQ: { TSQCompressionContext_MT *cctx = tsqAllocateContextCompression_MT(threads?threads:1, false); if(!cctx) return 0; 
      uint8_t *compressed = nullptr; size_t cs = 0;
      tsqCompress_MT(cctx, (uint8_t*)in, inlen, false, &compressed, &cs, false, 2, lev);      memcpy(out, compressed, cs); 
      tsqDeallocateContextCompression_MT(cctx); free(compressed);
      return cs; 
    }
      #endif

//=== U =============================================================================================================================
      #if _UNISHOX2
    case P_UNISHOX2:  return unishox2_compressx(in, inlen, out, lev);
      #endif
      #if _UNISHOX3
    case P_UNISHOX3:  { unishox3 usx3; return usx3.compress(in, inlen, USX3_API_OUT_AND_LEN(out,outsize) ); }
      #endif

//=== V =============================================================================================================================
      #if _VELO
    case P_VELO: { velo_compress_options_t opts; velo_default_options(&opts);
      opts.level              = lev;  // 1..9 = HUFF8+LZ (~16.8%), VELO_LEVEL_TURBO_FAST (-1) / VELO_LEVEL_TURBO_MAX (-2) = >5 GiB/s Turbo
      opts.independent_chunks = 1;    // Optional: enables multi-threaded decompression
      return velo_compress(in, inlen, out, outsize, &opts);
    }
      #endif
//=== W =============================================================================================================================
      #if _WFLZ
    case P_WFLZ:    return lev<=1?wfLZ_CompressFast( (const uint8_t* WF_RESTRICT const)in, inlen, (uint8_t* WF_RESTRICT const)out, (const uint8_t* WF_RESTRICT)workmem, 0 ):
                                      wfLZ_Compress( (const uint8_t* WF_RESTRICT const)in, inlen, (uint8_t* WF_RESTRICT const)out, (const uint8_t* WF_RESTRICT)workmem, 0 );
      #endif

      #if _WZIP
    case P_WLZ4:     if(!wlz4st && !(wlz4st = WLZ_New_State())) return 0;
                     return WLZ_Compress(wlz4st, (const char *)in, (char *)out, inlen, outsize);
    case P_WLZ4FAST: if(!wlz4st && !(wlz4st = WLZ_New_State())) return 0;
                     return WLZ_Compress_Fast(wlz4st, (const char *)in, (char *)out, inlen, outsize, lev);
    case P_WLZ4HC:   if(!wlz4hcst && !(wlz4hcst = WLZhc_New_State())) return 0;
                     return WLZhc_Compress(wlz4hcst, (const char *)in, (char *)out, inlen, outsize, lev);
    case P_WZIP:     { int cap = outsize > 0x7fffffffu ? 0x7fffffff : (int)outsize;
                       int rc = wzip_compress_mt(in, (int)inlen, out, &cap, lev, threads?threads:1); return rc > 0 ? rc : 0; }
      #endif

      #if _WIMLIB
    case P_WIMLIB: { struct wimlib_compressor *compressor; if(wimlib_create_compressor(lev, 32*1024/*inlen*/, 0, &compressor)) return 0;
        outlen = wimlib_compress(in, inlen, out, outsize /*inlen- 1*/, compressor);  wimlib_free_compressor(compressor); return outlen;
      }
      #endif

      #if _WKDM
    case P_WKDM:    return WKdm_compress ((WK_word*)in, (WK_word*)out, inlen);
      #endif

//=== X =============================================================================================================================
      #if _XPACK
    case P_XPACK:  { struct xpack_compressor *dc = xpack_alloc_compressor(inlen,lev);
       outlen = xpack_compress(dc,in, inlen,out, outsize);
       xpack_free_compressor(dc); return outlen;
      }
      #endif

      #if _XZ
        #if __x86_64__
           #define DICSIZE (1<<30)
        #else
           #define DICSIZE (1<<27)
        #endif
    case P_XZ: if(q=strstr(prm,"mt")) threads = atoi(q+(q[2]=='='?3:2)); return _xz_compress((char *)in, inlen, (char *)out, outsize, lev, threads?threads:1);
      #endif

//=== Y =============================================================================================================================
      #if _YALZ77
    case P_YALZ77: { lz77::compress_t c(lev, lz77::DEFAULT_BLOCKSIZE); std::string os = c.feed(in,in+inlen); memcpy(out, os.c_str(), os.size()); return os.size(); }
      #endif

      #if _YAPPY
    case P_YAPPY:    return YappyCompress(in, out, inlen, 10)-out;
      #endif

//=== Z =============================================================================================================================
      #if _ZLIB
    case P_ZLIB:      { uLongf outlen = outsize; int rc = compress2(out, &outlen, in, inlen, lev); if(rc != Z_OK) printf("zlib compress2 rc=%d\n", rc);  return outlen; }
      #endif

      #if _ZLIB_NG
    case P_ZLIB_NG:   { size_t outlen = outsize; int rc = zng_compress2(out, &outlen, in, inlen, lev); if(rc) printf("zlib-ng compress2 rc=%d\n", rc);  return outlen; }
      #endif

      #if _ZLIB_RS
    case P_ZLIB_RS:   { unsigned long outlen = outsize; int rc = zz_compress2(out, &outlen, in, inlen, lev); if(rc) printf("zlib-rs compress2 rc=%d\n", rc);  return outlen; }
      #endif

      #if _ZLIB_TURBO  
    case P_ZLIB_TURBO: return zlib_turbo_compress(in, inlen, out, outsize, lev, threads?threads:1);
    /*case P_ZLIB_TURBO: { z_stream strm; unsigned outlen; int rc;
      memset(&strm, 0, sizeof(strm));
      if(deflateInit(&strm, lev) != Z_OK) return 0;
      if(threads?threads:1 > 1) deflateSetThreads(&strm, threads?threads:1);   // without threads in the build, the stream stays on one
      strm.next_in  = (Bytef *)in;  strm.avail_in  = inlen;
      strm.next_out = out;          strm.avail_out = outsize;
      rc = deflate(&strm, Z_FINISH);
      outlen = (unsigned)strm.total_out;
      deflateEnd(&strm);
      return rc == Z_STREAM_END ? outlen : 0;
    }*/
      #endif

      #if _ZLING
    case P_ZLING:    return zling_compress(lev, in, inlen, out, outsize);
      #endif

      #if _ZOPFLI
    case P_ZOPFLI:  {
        ZopfliOptions opts; ZopfliInitOptions(&opts); size_t outlen = 0; unsigned char *pout = out;
        ZopfliCompress(&opts, ZOPFLI_FORMAT_ZLIB, in, inlen, &pout, &outlen);
        if(pout != out)
          memcpy(out, pout, outlen);
        return outlen;
     }
      #endif

      #if _ZPAQ
    case P_ZPAQ: { zin = in; zin_ = in+inlen; zout = out; char s[3]; s[0]=lev+'0'; s[1]=0; libzpaq::compress(&zmemin, &zmemout, s); return zout - out; }
      #endif

      #if _ZSTD
    case P_ZSTD: {
        #if 0
      #define CHECK(a) a 
      ZSTD_CCtx *z = ZSTD_createCCtx(); if (!z) return -1;
      if (dsize) { unsigned windowLog = bsr32(dsize) - powof2(dsize);
        CHECK(ZSTD_CCtx_setParameter(z, ZSTD_c_enableLongDistanceMatching, 1));
        CHECK(ZSTD_CCtx_setParameter(z, ZSTD_c_windowLog, windowLog));
      }
      CHECK(ZSTD_CCtx_setParameter(z, ZSTD_c_compressionLevel, lev));
      size_t const r = ZSTD_CCtx_setParameter(z, ZSTD_c_nbWorkers, threads ? threads : 1);
      if(ZSTD_isError(r)) {
        fprintf(stderr, "nbWorkers not supported: %s\n", ZSTD_getErrorName(r));
        ZSTD_CCtx_setParameter(z, ZSTD_c_nbWorkers, 0);
      }
      ZSTD_inBuffer  ip = { in,  (size_t)inlen,   0 };
      ZSTD_outBuffer op = { out, (size_t)outsize, 0 };
      while (ip.pos < ip.size) {
        size_t ret = ZSTD_compressStream2(z, &op, &ip, ZSTD_e_continue);
        if (ZSTD_isError(ret)) { ZSTD_freeCCtx(z); return -1; }
      }
      size_t remaining;
      do {
        remaining = ZSTD_compressStream2(z, &op, &ip, ZSTD_e_end);
        if (ZSTD_isError(remaining)) { ZSTD_freeCCtx(z); return -1; }  
      } while (remaining != 0);
      ZSTD_freeCCtx(z); 
      return (int)op.pos;
        #else            
      ZSTD_CCtx_setParameter(zstd_cctx, ZSTD_c_compressionLevel, lev);
      if(threads > 1) ZSTD_CCtx_setParameter(zstd_cctx, ZSTD_c_nbWorkers, threads);
      if(dsize) {
        unsigned windowLog = bsr32(dsize) - powof2(dsize); 
        ZSTD_CCtx_setParameter(zstd_cctx, ZSTD_c_enableLongDistanceMatching, 1); 
        ZSTD_CCtx_setParameter(zstd_cctx, ZSTD_c_windowLog, windowLog);
      }
      size_t rc = zstd_cdict?ZSTD_compress_usingCDict(zstd_cctx, out, outsize, in, inlen, zstd_cdict): ZSTD_compress2(zstd_cctx, out, outsize, in, inlen);
      return ZSTD_isError(rc)?0:rc;
        #endif
    }
      #endif

      #if _ZXC
    /* ZXC block_size must be a power of 2 in [4KB, 2MB].
     * Valid values:  4096  (4KB)    1 << 12
     *                8192  (8KB)    1 << 13
     *               16384  (16KB)   1 << 14
     *               32768  (32KB)   1 << 15
     *               65536  (64KB)   1 << 16
     *              131072  (128KB)  1 << 17
     *              262144  (256KB)  1 << 18
     *              524288  (512KB)  1 << 19  (default)
     *             1048576  (1MB)    1 << 20
     *             2097152  (2MB)    1 << 21
     * Set to 0 to use the default (512KB). */
    case P_ZXC: { //zxc_compress_opts_t opts = {0}; opts.level = lev; opts.n_threads = threads?threads:1; if(q = strchr(prm,'B')) opts.block_size = 1 << atoi(q+(q[1] == '='?2:1)); 
      zxc_cctx_set_param(_zxc_cctx, ZXC_C_LEVEL, lev);
      if(threads > 1) zxc_cctx_set_param(_zxc_cctx, ZXC_C_THREADS, threads); 
      if(q = strchr(prm,'B')) zxc_cctx_set_param(_zxc_cctx, ZXC_C_BLOCK_SIZE, 1 << atoi(q+(q[1] == '='?2:1))); 
      int64_t rc = zxc_compress_cctx(_zxc_cctx, in, inlen, out, outsize);
      return rc > 0?rc:0;
    }
      #endif

//*** Encoding **********************************************************************************************************************************************************
     #if _TURBORLE
          #define _ESC8  0x5 //0xda
          #define _ESC16 0xdad5
          #define _ESC32 0xdad5abad
          #define _ESC64 0xdad5abada9d6d3aeull
    case P_RLES:
      switch(lev) {
        case  0: return srlec(  in, inlen, out);
        case  8: return srlec8( (uint8_t  *)in, inlen, out, _ESC8);
        case 16: return srlec16((uint8_t *)in, inlen, out, _ESC16);
        case 32: return srlec32((uint8_t *)in, inlen, out, _ESC32);
        case 64: return srlec64((uint8_t *)in, inlen, out, _ESC64);
      } break;
    case P_RLET:  return trlec(in, inlen, out);
      #endif
      #if _MRLE
    case P_RLEM:  return mrlec(in, inlen, out);
      #endif

      #if _HRLE
    case P_HRLELE : return rle8_low_entropy_compress(in, inlen, out, outsize);
    case P_HRLEM: { char *q; int subSections = 0; if(q = strchr(prm,'S')) subSections = atoi(q+(q[1] == '='?2:1)); return rle8m_compress(subSections, in, inlen, out, outsize); }
      
    case P_HRLE:
      switch(lev) {
        case  8 : return strchr(prm,'s')?rle8_single_compress(in, inlen, out, outlen):rle8_multi_compress( in, inlen, out, outsize);
        case 16 : return rle16_sym_compress(in, inlen, out, outsize);
        case 24 : return rle24_sym_compress(in, inlen, out, outsize);
        case 32 : return rle32_sym_compress(in, inlen, out, outsize);
        case 48 : return rle48_sym_compress(in, inlen, out, outsize);
        case 64 : return rle64_sym_compress(in, inlen, out, outsize);
      }
      break;
      
    case P_HRLESH: return rle8_sh_compress(in, inlen, out, outsize);
    case P_HRLEMMTF:
      switch(lev) {
        case 128: return rle8_mmtf128_compress(in, inlen, out, outsize);
        //case 256: return rle8_mmtf256_compress(in, inlen, out, outsize);
      }
      break;
    /*case P_HRLEXMMTF:
      switch(lev) {
        case 128: return rle8_extreme_mmtf128_compress(in, inlen, out, outsize);
        case 256: return rle8_extreme_mmtf128_compress(in, inlen, out, outsize); // no avx2
      }
      break;
    case P_HRLEU: return strchr(prm,'s')?rle8_low_entropy_compress_only_max_frequency(in, inlen, out, outsize):rle8_ultra_compress(in, inlen, out, outsize);*/
      #endif

      #if _B64
    case P_B64_PLAIN:  { size_t outlen=0; base64_encode(in, inlen, out, &outlen, BASE64_FORCE_PLAIN); return outlen; }
    case P_B64_SSSE3:  { size_t outlen=0; base64_encode(in, inlen, out, &outlen, BASE64_FORCE_SSSE3); return outlen; }
    case P_B64_SSE41:  { size_t outlen=0; base64_encode(in, inlen, out, &outlen, BASE64_FORCE_SSE41); return outlen; }
    case P_B64_AVX:    { size_t outlen=0; base64_encode(in, inlen, out, &outlen, BASE64_FORCE_AVX); return outlen; }
    case P_B64_AVX2:   { size_t outlen=0; base64_encode(in, inlen, out, &outlen, BASE64_FORCE_AVX2);  return outlen; }
        #if __ARM_NEON
    case P_B64_NEON64: { size_t outlen=0; base64_encode(in, inlen, out, &outlen, BASE64_FORCE_NEON64);      return outlen; }
        #endif
      #endif

      #if _FB64
        #ifdef AVX2_ON
    case P_FB64AVX2:     return fast_avx2_base64_encode(  out,   in,inlen);
    case P_FB64KLOMP:    { size_t outlen = outsize; klomp_avx2_base64_encode((const char*)in, inlen, out, &outlen); return outlen; }
        #endif
        #if __ARM_NEON
    case P_FB64NEON:
        #endif
    case P_FB64CHROM:  return chromium_base64_encode( (char*)out, (const char*)in, inlen);
    case P_FB64LINUX:     return linux_base64_encode(    (char*)out, (const char*)in, (const char*)(in+inlen));
    case P_FB64PLAIN:   { size_t outlen = outsize; scalar_base64_encode(   (const char*)in,inlen,(char*)out,&outlen);return outlen; }
      #endif

      #if _SB64
    case P_SB64SSE:  base64::sse::encode(base64::sse::lookup_naive, in, inlen, out); return ((inlen+2)/3)*4;
      #endif

      #if _TB64
    case P_TB64:    { int u; if(q=strchr(prm,'q')) cpuini(u=atoi(q+(q[1]=='='?2:1))); return tb64enc(in, inlen, out); }
    case P_TB64S:   return tb64senc(  in, inlen, out);
    case P_TB64X:   return tb64xenc(  in, inlen, out);
        #if __ARM_NEON
    case P_TB64NEON:
        #else
    case P_TB64AVX: return tb64avxenc(in, inlen, out);
          #ifdef AVX2_ON
    case P_TB64AVX2: return tb64avx2enc(in, inlen, out);
          #endif
        #endif
    case P_TB64SSE: return tb64sseenc(in, inlen, out);
     #endif

//*** Transform *************************************************************************************************************************************************************
      #if _DIVBWT
    case P_DIVBWT: { int *sa = (int *)malloc((inlen + 1) * sizeof(int)); if(!sa) return -1;
      unsigned bwtidx = divbwt(in, out+sizeof(bwtidx), sa, inlen, NULL, NULL, 0); free(sa); *(unsigned *)out = bwtidx; return inlen+4; }
      #endif
      #if _BRC
    case P_BRC:
      if(lev) { struct brc_cxt_s brc_cxt; brc_init_cxt(&brc_cxt, inlen); int rc = brc_encode(&brc_cxt, in, inlen); memcpy(out, brc_cxt.block, brc_cxt.size); outlen = brc_cxt.size; brc_free_cxt(&brc_cxt); return rc?0:outlen; }
      else return vsrc_forwards(in, out, inlen);
      #endif
    //------------------------- Entropy Coders -------------------------
      #if _MEMCPY
    case P_MCPY:  memcpy(out, in, inlen); return inlen;
    case P_LMCPY: libmemcpy(out, in, inlen); return inlen;
      #endif

      #if _AOM
    case P_AOM:     return aomenc(in, inlen, out, outsize);
      #endif

      #if _DAALA
    case P_DAALA:   return daalaenc(in, inlen, out, outsize);
      #endif

      #if _BCMEC
    case P_BCMEC:  return bcmenc(in, inlen, out);
      #endif

    #define SYMNUM 0x100
      #if _FASTAC
    case P_FASTAC: {
        Adaptive_Data_Model adaptive_model(SYMNUM);
        adaptive_model.set_alphabet(SYMNUM);
        adaptive_model.reset();
        Arithmetic_Codec encoder(outsize, out);
        encoder.start_encoder();
        for(int i = 0; i < inlen; i++)
          encoder.encode(unsigned(in[i]), adaptive_model);
        return encoder.stop_encoder();
      }
      #endif

      #if _FASTARI
    case P_FASTARI:  { size_t outlen = outsize; return fa_compress((const unsigned char *)in, out, inlen, &outlen, workmem)?0:outlen; }
      #endif

      #if _FASTHF
    case P_FASTHF: {
        Adaptive_Huffman_Code adaptive_model(SYMNUM);
        adaptive_model.set_alphabet(SYMNUM);
        adaptive_model.reset();
        Binary_Codec encoder(outsize, out);
        encoder.start_encoder();
        for(int i = 0; i < inlen; i++)
          encoder.encode(unsigned(in[i]), adaptive_model);
        return encoder.stop_encoder();
      }
      #endif

      #if _FPAQC
    case P_FPAQC:   return absc(in, inlen, out, outsize);
      #endif

      #if _FPC
    case P_FPC:  return FPC_compress(out,in,inlen,lev*1024);
      #endif

      #if _FQZ
    case P_FQZ0:  { unsigned outlen; compress_block(in, inlen, out, &outlen); return outlen; }
      #endif

      #if _FREQTAB
    case P_FREQTAB: return freqtabenc(in, inlen, out, outsize);
      #endif

      #if _FSC
    case P_FSC:     { size_t outlen = 0; uint8_t *op = NULL; int ok = FSCEncode(in, inlen, &op, &outlen, 12, CODING_METHOD_DEFAULT); if(ok) { memcpy(out, op, outlen); free(op); } return outlen; }
      #endif

      #if _FSE
    case P_FSE:     { size_t o = FSE_compress(out, outsize, in, inlen); if(o == 1) { out[0] = in[0]; return 1; } if(!o || o >= inlen) { memcpy(out, in, inlen); o = inlen; } return o; }
      #endif
      
      #if _FSEHUF
    case P_FSEH:    { size_t o = HUF_compress(out, outsize, in, inlen); if(o == 1) { out[0] = in[0]; return 1; } if(!o || o >= inlen) { memcpy(out, in, inlen); o = inlen; } return o;    }
      #endif

      #if _GANS
        #ifdef __x86_64__
    case P_GANSR:   return ransrcompress(in, inlen, out);
    case P_GANSW:   return ranswcompress(in, inlen, out);
        #endif
      #endif
      #if _MARLIN
    case P_MARLIN:  {
      double hist[256]={}; Marlin *dict;
      if(!workmem == _workmem) {
        unsigned char *p; for(p=in; p != in+inlen; p++) hist[*p]++;
        dict = Marlin_build_dictionary("marlin", hist);
        workmem = (char *)dict;
      }
      dict = (Marlin *)workmem;
      return Marlin_compress(dict, (uint8_t*)out, outsize, (const uint8_t*)in, inlen);
    }
      #endif

      #if _NANS
    case P_NANS:   return nansenc(in, inlen, out, oend);
      #endif

      #if _NIBRANS
    case P_NIBRANS:  { struct nibrans nbra; nibransInit(&nbra); return nibransEncode(&nbra, out, outsize, in, inlen); }
      #endif

      #if _JAC
    case P_JAC:  { unsigned outlen; arith_compress_O0(in, inlen, &outlen, out); return outlen; }
      #endif
      
      #if _PPMDEC
    case P_PPMDEC:  return ppmdenc(in, inlen, out);
      #endif

      #if _POLHF
    case P_POLHF:   return polarenc(in, inlen, out);
      #endif

      #if _RECIPARITH
    case P_RECIPARITH:     return raenc(in, inlen, out, outsize);
      #endif

      #if _RGC
    case P_RGC: { int32_t outlen; uint8_t *pout=NULL; rgc_encode((const uint8_t*)in, inlen, &pout, &outlen); memcpy(out,pout,outlen); rgc_free(pout); return outlen; } 
      #endif

      #if _SHRC
    case P_SHRC:    return rcshc(in, inlen, out);
    case P_SHRCV:   return vecrcenc(in, inlen, out);
      #endif

      #if _SSERC
    case P_SSERC: return ssercenc(in, inlen, out);
      #endif

      #if _SUBOTIN
    case P_SUBOTIN:     return subenc(in, inlen, out, inlen, SYMNUM);
      #endif

      #if _TORNADOHF
    case P_TORNADOHF:     return torhenc(in, inlen, out, outsize);
      #endif

      #if _BWTSATAN
    case P_BWTSATAN: { 
      unsigned verbose = 0,  lzp_force = 0, lzp_nrev = 0, lzp_lenmin = 1,  utf8_o8=0, utf8_no = 0, utf8_sort = 0, usize=0, bwt_nratio=0, utf8_itmax=0;  
      if(strchr(prm,'V')) verbose   = 1;
      if(strchr(prm,'N')) utf8_no   = 1;
      if(strchr(prm,'X')) utf8_sort = 1;
      if(strchr(prm,'Z')) lzp_force = 1;
      if(strchr(prm,'R')) lzp_nrev  = 1;
      if(strchr(prm,'S')) usize = 2; else if(q = strchr(prm,'U')) usize = 4;
      if(q = strchr(prm,'l')) lzp_lenmin = atoi(q+(q[1]=='='?2:1)); //bwt options  
      return rcbwtenc(in, inlen, out, lev, threads, BWT_OPTIONS(usize)); 
    }
      #endif

      #if _TURBORC
    case P_TURBORC: { //int ec = 0; 
      unsigned bwtlev = 9;
      if(q = strchr(prm,'e')) bwtlev    = atoi(q+(q[1]=='='?2:1)); 

      unsigned verbose = 0,  lzp_force = 0, lzp_nrev = 0, lzp_lenmin = 1,  utf8_o8=0, utf8_no = 0, utf8_sort = 0, usize=0, bwt_nratio=0, utf8_itmax=0;  
      if(strchr(prm,'V')) verbose   = 1;
      if(strchr(prm,'N')) utf8_no   = 1;
      if(strchr(prm,'X')) utf8_sort = 1;
      if(strchr(prm,'Z')) lzp_force = 1;
      if(strchr(prm,'R')) lzp_nrev  = 1;
      if(strchr(prm,'S')) usize = 2; else if(q = strchr(prm,'U')) usize = 4;
      if(q = strchr(prm,'l')) lzp_lenmin = atoi(q+(q[1]=='='?2:1)); //bwt options  
      switch(lev) {
        case  1: return rcsenc(    in, inlen, out);
        case  2: return rccsenc(   in, inlen, out); 
        case  3: return rcc2senc(  in, inlen, out);
        case  4: return rcxsenc(   in, inlen, out);
        case  5: return rcx2senc(   in, inlen, out);
        case  6: return usize==2?rcsenc16(in,inlen,out)  :rcsenc32(in,inlen,out);
        case  7: return usize==2?rccsenc16(in,inlen,out) :rccsenc32(in,inlen,out);
        case  8: rcc2senc32(in,inlen,out);
        case  9: return rcmsenc(    in, inlen, out);
        case 10: return rcm2senc(   in, inlen, out);
        case 11: return rcmrsenc(   in, inlen, out);
        case 12: return rcmrrsenc(  in, inlen, out);
        case 13: return usize==2?rcrlesenc16( in, inlen, out):rcrlesenc(in,inlen,out);
        case 14: return usize==2?rcrle1senc16(in, inlen, out):rcrle1senc(in,inlen,out);
        case 17: return rcu3senc(   in, inlen, out);
        case 18: return rcqlfc0senc( in, inlen, out);
        case 19: return rcqlfc0ssenc(in, inlen, out, 4, 7);
        case 20: return rcbwtenc( in, inlen, out, bwtlev, threads, BWT_OPTIONS(usize));  
        case 56: return anscdfenc(    in, inlen, out);
        //case 100: { unsigned esize = (q=strchr(prm,'u'))?atoi(q+1):4; tpenc( in, inlen, out, esize?esize:4); return inlen; }  
        //case 101: { unsigned esize = (q=strchr(prm,'u'))?atoi(q+1):4; tp4enc(in, inlen, out, esize?esize:4); return inlen; }       
    //case 21: return utf8enc( in, inlen, out, bwtflag(1)|BWT_COPY|BWT_RATIO);
        case 90: { int hashsize = (q = strchr(prm,'h'))?atoi(q+(q[2]=='='?2:1)):16, lenmin = (q = strchr(prm,'l'))?atoi(q+(q[2]=='='?2:1)):32; return lzpenc(in, inlen, out, lenmin, hashsize, LZP_ESC); }
        default: return 0;
      }
    }
      #endif

      #if _ZLIB
    case P_ZLIBH: { z_stream z; unsigned char *in_ = in+inlen, *ip, *op = out; unsigned iplen; //return ZLIBH_compress((char* )out, (const char*)in, inlen);
      for(ip = in; ip != in_; ip += iplen) { iplen = min(in_-ip, lev*1024);
        memset(&z, 0, sizeof(z));
        if(deflateInit2(&z, Z_DEFAULT_COMPRESSION, Z_DEFLATED, -15, 8, Z_HUFFMAN_ONLY) == Z_OK) {
          z.next_in   = ip;
          z.avail_in  = iplen;
          z.next_out  = op+2;
          z.avail_out = outsize;
          if(deflate(&z, Z_FINISH) != Z_STREAM_END) break;
          unsigned oplen = outsize - z.avail_out; ctou16(op) = oplen; op += 2+oplen;
          deflateEnd(&z);
        }
      } return op-out;
    }
      #endif

      #if _ZLIB
    case P_ZRLE: { z_stream z; memset(&z, 0, sizeof(z));
      if(deflateInit2(&z, Z_DEFAULT_COMPRESSION, Z_DEFLATED, -15, 8, Z_RLE) == Z_OK) {
        z.next_in   = in;
        z.avail_in  = inlen;
        z.next_out  = out;
        z.avail_out = outsize;
        if(deflate(&z, Z_FINISH) != Z_STREAM_END) break;
        deflateEnd(&z);
      }
      return outsize - z.avail_out;
    }
      #endif

      #ifdef _LZ
    #include "../lz/x/beplugc.c"
      #endif

      #if _PIVCOHUF
    case P_PIVCOHUF: { size_t olen = outsize; if(pivcohuf_compress_ex(in, inlen, out, &olen, lev) != PIVCOHUF_OK) return 0; return (unsigned)olen; }
      #endif
      
      #if _PHAZ
    case P_PHAZ: return (unsigned)phaz_compress(in, inlen, out, outsize, lev, 0);  /* lev = zstd level */
      #endif
      #if _MYCODEC
//    case P_MYCODEC:   return mycomp(in, inlen, out, outsize);
      #endif

    defaulf: fprintf(stderr, "library '%d' not included\n", codec);
  }
  return 0;
} 

unsigned coddecomp(unsigned char *in, unsigned inlen, unsigned char *out, unsigned outlen, int codec, int lev, char *prm) {
  char *q;
  int  threads = 0; if(q = strchr(prm,'t')) threads = atoi(q+(q[1]=='='?2:1));

  switch(codec) {
    case P_NOP: return nop();
//=== A =============================================================================================================================
      #if _ACEAPEX
    case P_ACE:     { int64_t r = aceapex_decompress_mt(in, inlen, out, outlen, threads>1?threads:1); return r == (int64_t)outlen ? inlen : 0; }
      #endif

      #if _AOCL
    case P_AOCL_LZ4: case P_AOCL_LZ4HC: case P_AOCL_LZMA: case P_AOCL_BZIP2: case P_AOCL_SNAPPY: case P_AOCL_ZLIB: case P_AOCL_ZSTD: 
      aocl.inBuf = (char *)in; aocl.outBuf = (char *)out; aocl.inSize = inlen; aocl.outSize = outlen; aocl.level = lev; return aocl_llc_decompress(&aocl, AOCL_CODEC(codec,lev) );
      #endif

      #if _AOM
    case P_AOM: aomdec(in, inlen, out, outlen); return outlen;
      #endif

      #if _AXZ
    case P_AXZ: { size_t outsize; axz_status_t s = axz_decompress(in, inlen, out, outlen, &outsize, NULL, threads>1?threads:1 ); return s?0:outsize; }
      #endif

//=== B =============================================================================================================================
      #if _BALZ
    case P_BALZ: return balzdecompress(in, inlen, out, outlen);
      #endif

      #if _BCM
    case P_BCM: return bcmdecompress(in, inlen, out, outlen);
      #endif

      #if _BLARIS
    case P_BLARIS: return tb_blaris_decompress(lev, in, inlen, out, outlen);
      #endif

      #if _BLAZE
    case P_BLAZE: return blaze_decompress(in, inlen, out, outlen);
      #endif

      #if _BPC
    case P_BPC: {
      #endif
      
      #if _BRIEFLZ
    case P_BRIEFLZ:     return blz_depack(in, out, outlen);
      #endif

      #if _BROTLI
    case P_BROTLI: { BrotliDecoderState* s = BrotliDecoderCreateInstance(NULL, NULL, NULL); if(!s) return -1;
    BrotliDecoderSetParameter(s, BROTLI_DECODER_PARAM_LARGE_WINDOW, 1u);
    size_t total_out, available_in=inlen, available_out=outlen; uint8_t *next_in=in, *next_out=out;
    BrotliDecoderResult rc = BrotliDecoderDecompressStream(s, &available_in, (const uint8_t **)&next_in, &available_out, (uint8_t **)&next_out, &total_out);
        BrotliDecoderDestroyInstance(s);
        return rc?total_out:0;
      }
      #endif

      #if _BZ2_NG
    case P_BZ2_NG: { unsigned outsize = outlen; return bz2_ng_BZ2_bzBuffToBuffDecompress((char *)out, &outsize, (char *)in, inlen, 0, 0)==BZ_OK?outlen:-1; }
      #endif

      #if _BZIP2
    case P_BZIP2: { unsigned outsize = outlen; return BZ2_bzBuffToBuffDecompress((char *)out, &outsize, (char *)in, inlen, 0, 0)==BZ_OK?outlen:-1; }
      #endif

      #if _BZIP3
    case P_BZIP3: { size_t ds = outlen;  int rc = bz3_decompress((uint8_t*)in, (uint8_t*)out, inlen, &ds); return rc == BZ3_OK?ds:rc;  return ds;  }
      #endif

//=== C =============================================================================================================================
      #if _BLOSC
    case P_BLOSC_LZ:
    case P_BLOSC_LZ4:
    case P_BLOSC_LZ4HC:
    case P_BLOSC_ZLIB:
    case P_BLOSC_ZSTD: {
      int filter0  = strchr(prm,'B')?BLOSC_BITSHUFFLE : strchr(prm,'S')?BLOSC_SHUFFLE : strchr(prm,'D')?BLOSC_FILTER_BYTEDELTA : 0;
      int typesize = (q=strchr(prm,'u'))?atoi(q+(q[1]=='='?2:1)):1;
      if(lev == 100) return (filter0 & BLOSC_BITSHUFFLE) ? blosc2_bitunshuffle(typesize, inlen, in, out) : blosc2_unshuffle(typesize, inlen, in, out);
      char *q; return bloscdecomp(in, inlen, out, outlen, typesize, threads);
    }
      #endif

      #if _CHAMELEON
    case P_CHAMELEON:  { Chameleon_Reset((Chameleon *)workmem); lev<2?Chameleon_Decode((Chameleon *)workmem, out, outlen, in):Chameleon2_Decode((Chameleon *)workmem, out, outlen, in); return inlen; }
      #endif

      #if _CRES
    case P_CRLZP: {  int hashsize = (q = strchr(prm,'h'))?atoi(q+(q[2]=='='?2:1)):16, minlen = (q = strchr(prm,'l'))?atoi(q+(q[2]=='='?2:1)):32; 
      switch(lev) {
        case 0: //return lzp_cpu_bsc(in, in+inlen, out, out+outsize, hashsize, minlen);
        case 1: 
        case 2: 
        default: die("fatal lev %d not found for P_CRLZP", lev);
      }
    }
      #endif

      #if _CSC
    case P_CSC: {
        CSCProps prop; CSCDec_ReadProperties(&prop, (uint8_t*)in);
        MemISeqInStream  si; si.s.Read  = (int(*)(const ISeqInStream *, void *, size_t *))cscread;  si.in  = in + CSC_PROP_SIZE; si.inlen  = inlen - CSC_PROP_SIZE;
        MemISeqOutStream so; so.s.Write = (size_t(*)(const ISeqOutStream *, const void *, size_t  ))cscwrite; so.out = out;                so.outlen = 0;
        CSCDecHandle dh = CSCDec_Create(&prop, (ISeqInStream*)&si, NULL); CSCDec_Decode(dh, (ISeqOutStream*)&so, NULL); CSCDec_Destroy(dh);
        return si.inlen;
      }
      #endif

      #if _CLICKHOUSE
    case P_CLICKHOUSE: return LZ4::decompress((const char *)in, (char * const)out, inlen, outlen);//, 0/*PerformanceStatistics & statistics*/);
      #endif
     
     #if _CRUSH
    case P_CRUSH: crush_decompress(in, out, outlen); break;
      #endif

//=== D =============================================================================================================================
      #if _DAALA
    case P_DAALA:   daaladec(in, inlen, out, outlen); return outlen;
      #endif

      #if _DENSITY
    case P_DENSITY: 
      switch (lev) {
        case 1: return chameleon_decode((uint8_t *)in, inlen, (uint8_t *)out, outlen);
        case 2: return cheetah_decode(  (uint8_t *)in, inlen, (uint8_t *)out, outlen);
        case 3: return lion_decode(     (uint8_t *)in, inlen, (uint8_t *)out, outlen);
      }
      #endif

      #if _DOBOZ
    case P_DOBOZ:   { doboz::Decompressor d; return d.decompress(in, inlen, out, outlen) == doboz::RESULT_OK ? outlen : -1; }
      #endif

//=== F =============================================================================================================================
      #if _FASTARI
    case P_FASTARI:  { size_t outsize = outlen; return fa_decompress((const unsigned char *)in, out, inlen, &outsize, workmem)?0:inlen; }
      #endif

      #if _FASTLZ
    case P_FASTLZ: fastlz_decompress(in, inlen, out, outlen); break;
      #endif

      #if _FLZMA2
    case P_FLZMA2: { return FL2_decompress(out, outlen,  in, inlen); }
      #endif

      #if _FIRETRAIL
    case P_FIRETRAIL: {
      if(lev != FIRETRAIL_ALGORITHM_WHITE)
        firetrail_decoder_reset(firetrail_dec);
      return firetrail_decoder_decompress(firetrail_dec, (const uint8_t*)in, inlen, (uint8_t*)out, outlen);
    }
      #endif

//=== G =============================================================================================================================
      #if _GIPFELI
    case P_GIPFELI: {
        util::compression::Compressor *c = util::compression::NewGipfeliCompressor();
        util::compression::UncheckedByteArraySink sink((char*) out);
        util::compression::ByteArraySource         src((const char*)in, inlen);
        outlen = c->UncompressStream(&src, &sink); delete c; return outlen;
      }
      break;
      #endif

      #if _GLZA
    case P_GLZA: { size_t outsize; GLZAdecode(inlen, (uint8_t *)in, &outsize, (uint8_t *)out, (FILE *)0, 0); break; }
      #endif

      #if _GLYD
    case P_GLYD:  return glyd_decompress(         (const uint8_t*)in, inlen, out, outlen);
    case P_GLYDP: return glyd_decompress_parallel((const uint8_t*)in, inlen, out, outlen);
      #endif

//=== H =============================================================================================================================
      #if _HEATSHRINK
    case P_HEATSHRINK: return hsdecompress(in, inlen, out, outlen);
      #endif

//=== I =============================================================================================================================
      #if _TURBOPFOR
    case P_IC: { unsigned esize = (q=strchr(prm,'u'))?atoi(q+(q[1]=='='?2:1)):4, zzag = strchr(prm,'z')?1:0; outlen/=esize; 
      switch(esize) {
        case 1: return zzag?p4nzdec8(     in, outlen, (uint8_t  *)out):p4ndec8(in,      outlen, (uint8_t  *)out);
        case 2: return zzag?p4nzdec128v16(in, outlen, (uint16_t *)out):p4ndec128v16(in, outlen, (uint16_t *)out);
        case 4: return zzag?p4nzdec128v32(in, outlen, (uint32_t *)out):p4ndec128v32(in, outlen, (uint32_t *)out);
        case 8: return zzag?p4nzdec64(in,  outlen, (uint64_t *)out):p4ndec128v64(in, outlen, (uint64_t *)out);
        default: die("size can be only 1,2,4 or 8 ");
      }
    } break;
      #endif
      #if _IGUANA
        #ifdef __x86_64__
    case P_IGUANA:  return (isa >= (IS_AVX512|AVX512VL) )?IguanaComp(in, inlen, out):0;
        #else
    case P_IGUANA: return IguanaDecomp((const unsigned char *)in, inlen, (unsigned char *)out, outlen);
        #endif
      #endif

      #if _ISA_L
    case P_ISA_L: { struct inflate_state s; int rc; isal_inflate_init(&s);
         /*    if(prm && *prm == 'd') { s.crc_flag = ISAL_DEFLATE; }
        else if(prm && *prm == 'g') { s.crc_flag = ISAL_GZIP; }
        else s.crc_flag = ISAL_ZLIB;*/
        s.next_in  = in;  s.avail_in  = inlen;
        s.next_out = out; s.avail_out = outlen;
        if((rc = isal_inflate_stateless(&s)) != ISAL_DECOMP_OK) die("igzip error. rc=%d\n", rc);
      } break;
      #endif

//=== K =============================================================================================================================
     #if _KANZI
    case P_KANZI: return kanzi_decompress((char *)in, inlen, (char *)out, outlen, threads?threads:1);
      #endif

//=== L =============================================================================================================================
      #if _LIB
    case P_LIB: { return sinflate(out, outlen, in, inlen); }
      #endif
      #if _LIBBSC
    case P_LIBBSC:     return bsc_decompress(in, inlen, out, outlen, BSC_MODE);
    case P_LIBBSCC:    return bsc_coder_decompress(in, out, lev, BSC_MODE);
      #endif
 
      #if _LIBDEFLATE
    case P_LIBDEFLATE:  { size_t rc; struct libdeflate_decompressor *dd = libdeflate_alloc_decompressor();
            if(prm && *prm=='d') outlen = libdeflate_deflate_decompress(dd, in, inlen,out, outlen, &rc);
       else if(prm && *prm=='g') outlen = libdeflate_gzip_decompress(   dd, in, inlen,out, outlen, &rc);
       else                      outlen = libdeflate_zlib_decompress(   dd, in, inlen,out, outlen, &rc);
       libdeflate_free_decompressor(dd);
       return outlen;
      }
      #endif

      #if _LIBLZG
    case P_LIBLZG: LZG_Decode(in, inlen, out, outlen); break;
      #endif

      #if _LIBLZF
    case P_LIBLZF: lzf_decompress(in, inlen, out, outlen); break;
      #endif

      #if _LIZARD
    case P_LIZARD: return Lizard_decompress_safe((const char *)in, (char *)out, inlen, outlen);
      #endif

      #if _LZ0
    case P_LZ0: return strchr(prm,'C')?lz0dec_compact(in, inlen, out, outlen):lz0dec_fast(in, inlen, out, outlen);
      #endif

      #if _ZX0
    case P_ZX0: return zx0_decompress_to(in, inlen, out, outlen);
      #endif


      #if _LZ4
    case P_LZ4:
      if(strchr(prm,'F')) { LZ4_decompress_safe((const char *)in, (char *)out, inlen, outlen); break; }
      else {
        LZ4F_decompressOptions_t opts = {0};
                       opts.stableDst = 1; 
        LZ4F_dctx *dctx; LZ4F_createDecompressionContext(&dctx, LZ4F_VERSION);
        size_t ilen = inlen, olen = outlen, rc = LZ4F_decompress(dctx, out, &olen, in, &ilen, &opts); 
        LZ4F_freeDecompressionContext(dctx);
        return rc;
      }
      #endif

      #if _CH
    case P_LZ4CH: return LZ4D::decompress((const char *)in, (char *)out, inlen, outlen);
      #endif

      #if _LZRAVEN
    case P_LZRAVEN: return lzraven_decode_buffer(out, outlen, in, inlen);
      #endif

      #if _LZ4ULTRA
    case P_LZ4ULTRA:                                                                //if(strchr(prm,'z')) LZ4_decompress_safe((const char *)in, (char *)out, inlen, outlen);
      if(!strchr(prm,'z')) {
        unsigned nFlags = 0;
        if(strchr(prm,'c')) nFlags |= LZ4ULTRA_FLAG_FAVOR_RATIO;
        if(strchr(prm,'r')) nFlags |= LZ4ULTRA_FLAG_RAW_BLOCK;
        if(strchr(prm,'i')) nFlags |= LZ4ULTRA_FLAG_INDEP_BLOCKS;
        if(strchr(prm,'l')) nFlags |= LZ4ULTRA_FLAG_LEGACY_FRAMES;
        lz4ultra_decompress_inmem(in, out, inlen, outlen, nFlags);//lz4ultra_expand_block(in, inlen, out, 0, outlen);
        break;
      } // else fall throught to decompression with lz4
      #endif

      #if _LZAV
    case P_LZAV: return lzav_decompress(in, out, inlen, outlen);
      #endif

      #if _LZFSE
    case P_LZFSE : return lzfse_decode_buffer(out, outlen, in, inlen, workmem);
      #endif

      #if _LZFSEA
    case P_LZFSEA : return compression_decode_buffer(out, outlen, in, inlen, workmem, COMPRESSION_LZFSE);
      #endif

      #if _LZJODY
    case P_LZJODY : {  
      unsigned options = *in & 0xc0, l = in[1],rc; l |= ((*in & 0x1f) << 8);
      if(l > (LZJODY_BSIZE + 4)) die("lzjody decompression header error\n" );
      if (options & O_NOCOMPRESS) { memcpy(out, in, outlen); return inlen; }
      rc = lzjody_decompress(in+2, out, inlen-2, 0);
      if(rc > LZJODY_BSIZE) die("lzjody decompression error.rc=%d\n", rc ); 
      return rc; }
      #endif

      #if _LZHAM
    case P_LZHAM: { lzham_decompress_params p; memset(&p, 0, sizeof(p)); p.m_struct_size = sizeof(p);
      p.m_dict_size_log2    = in[0];
      size_t outl           = outlen;
      lzham_uint32 adler32  = 0;
      return lzham_decompress_memory(&p, (lzham_uint8*)out, &outl, in+1, inlen, &adler32) == LZHAM_COMP_STATUS_SUCCESS?outlen:-1;
    }
      #endif

      #if _LIBSLZ
    case P_LIBSLZ: {
      struct slz_stream strm;
      int fmt=15;
            if(prm && *prm == 'd') fmt=-15;
       else if(prm && *prm == 'g') fmt=15|32;
       z_stream z;
       memset(&z, 0, sizeof(z));
       z.next_in   = in;
       z.avail_in  = inlen;
       z.next_out  = out;
       z.avail_out = outlen;
       if(inflateInit2(&z, fmt) == Z_OK) {
         if(inflate(&z, Z_SYNC_FLUSH) == Z_STREAM_END)
           inflateEnd(&z);
       }
    } break;
      #endif

      #if _LZLIB
    case P_LZLIB: { long out_len = outlen; bbdecompress( in, outlen, out, &out_len ); } break;
      #endif

      #if _LZMA
    case P_LZMA: {
        SizeT ol = outlen, il = inlen - LZMA_PROPS_SIZE; ELzmaStatus sts;
        return LzmaDecode(out, &ol, in+LZMA_PROPS_SIZE, &il, in, LZMA_PROPS_SIZE, LZMA_FINISH_END, &sts, &g_Alloc)?0:inlen;
      }
      #endif

      #if _LZMAT
    case P_LZMAT:  { MP_U32 rc = outlen; lzmat_decode(out, &rc, in, inlen); return rc; }
      #endif

      #if _LZO
    case P_LZO1x: { lzo_uint out_len;   lzo1x_decompress(in, inlen, out, &out_len, NULL); break; }
    case P_LZO1b: { lzo_uint out_len;   lzo1b_decompress(in, inlen, out, &out_len, NULL); break; }
    case P_LZO1c: { lzo_uint out_len;   lzo1c_decompress(in, inlen, out, &out_len, NULL); break; }
    case P_LZO1f: { lzo_uint out_len;   lzo1f_decompress(in, inlen, out, &out_len, NULL); break; }
    case P_LZO1y: { lzo_uint out_len;   lzo1y_decompress(in, inlen, out, &out_len, NULL); break; }
    case P_LZO1z: { lzo_uint out_len;   lzo1z_decompress(in, inlen, out, &out_len, NULL); break; }
    case P_LZO2a: { lzo_uint out_len;   lzo2a_decompress(in, inlen, out, &out_len, NULL); break; }
      #endif

      #if _LZOMA
    case P_LZOMA:   lzomaunpack(in, inlen, out, outlen);break;
      #endif

      #if _LZSA
    case P_LZSA:  {
      unsigned nFlags = 0; int nFormatVersion=1;
      if(strchr(prm,'c')) nFlags |= LZSA_FLAG_FAVOR_RATIO;
      if(strchr(prm,'r')) nFlags |= LZSA_FLAG_RAW_BLOCK;
      if(strchr(prm,'f')) nFormatVersion = 2;
      lzsa_decompress_inmem(in, out, inlen, outlen, nFlags, &nFormatVersion);
      break;
    }
      #endif

      #if _LZSS
    case P_LZSS: lzss_decode(in, out, outlen); break;
      #endif

      #if _LZSSE
        #if __x86_64__
    case P_LZSSE2: return LZSSE2_Decompress(in,inlen,out,outlen);
    case P_LZSSE4: return LZSSE4_Decompress(in,inlen,out,outlen);
    case P_LZSSE8: return LZSSE8_Decompress(in,inlen,out,outlen);
        #endif
      #endif

//=== M =============================================================================================================================
      #if _MBROTLI
    case P_MBROTLI: { size_t osize = outlen; int rc = mbrotli_decompress((const uint8_t*)in, inlen, (uint8_t*)out, &osize);
        return rc?0:osize;
    }
      #endif

      #if _MEMLZ
    case P_MEMLZ: return (int64_t)memlz_decompress(out, in);  //memlz_reset((memlz_state*)workmem); return (int64_t)memlz_stream_decompress(out, in, (memlz_state*)workmem);
      #endif

      #if _MINIZ
    case P_MINIZ: { uLongf outsize = outlen; int rc = mz_uncompress(out, &outsize, in, inlen); } break;
      #endif

      #if _MINLZ
    case P_MINLZ: return _mlzdecompress(in, inlen, out, outlen);                          
      #endif

      #if _CH
    case P_MINLZCH: return _mlzchdecompress(in, inlen, out, outlen);                          
      #endif

      #if _MINLZRS
    case P_MINLZRS: return _mlzrsdecompress(in, inlen, out, outlen);                          
      #endif

      #if _MINLZC
    case P_MINLZC: return minlz_decompress(in, inlen, out, outlen);                     
      #endif

      #if _MISA77
    case P_MISA77: return misa77::decompress(in, inlen, out, outlen);
      #endif

      #if _MSCOMPRESS
    case P_MSCOMPRESS: { size_t _outlen = outlen; return ms_decompress((MSCompFormat)lev, in, inlen, out, &_outlen)==MSCOMP_OK?inlen:0; }
      #endif

      #if _MWLZ
    case P_MWLZ: return mwlz_decompress(in, inlen, out, outlen);
      #endif

      #if _MZIP
    case P_MZIP: return mzip_decompress(in, inlen, out);
      #endif

      #if _MZSTD
    case P_MZSTD: { size_t rc = outlen; return mzstd_decompress((const uint8_t*)in, inlen, (uint8_t*)out, &rc) == MZSTD_OK ? rc : 0; } break; 
      #endif

//=== N =============================================================================================================================
      #if _NZ1
    case P_NZ1: return nanozip_decompress(in, inlen, out, outlen);
      #endif

//=== O =============================================================================================================================
      #if _ORZ
    case P_ORZ: { OrzBuffer db = {0}; int rc = orz_decode((const uint8_t *)in, inlen, &db); 
      if(rc != ORZ_OK) return 0; memcpy(out, db.data, db.len); orz_buffer_free(&db); return inlen;
    }
      #endif

      #if _OODLE
    case P_OODLE: { 
      int nodll = strchr(prm,'d')?1:0;  
      if(!nodll) {
        int rc = OodleLZ_Decompress_?OodleLZ_Decompress_(in, inlen, out, outlen, 0,0,0,0,0,0,0,0,0,0):0;
        return rc;
      } 
    #if _OODLESRC
      else {
        int rc = OodleLZ_Decompress(in, inlen, out, outlen, 0,0,0,0,0,0,0,0,0,0);
        return rc;
      }
    #endif
    }
      #endif

      #if _OODLE_EC
    case P_OODLE_HUF: { /*huff_type = strchr(prm,'t')?3:6;*/ return oodle_huff_decode((const unsigned char *)(in+1), inlen-1, out, outlen, in[0]); }
    case P_OODLE_ANS: return oodle_tans_decode((const unsigned char *)in, inlen, out, outlen);
      #endif

      #if _OPENZL
    case P_OPENZL_U8:     { char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_integer_t<uint8_t >( inlen, lev, windowLog); int64_t rc = ozl_decompress((char *)in, inlen, (char *)out, outlen, p); ozl_deinit(p); return rc;}
    case P_OPENZL_I8:     { char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_integer_t<uint8_t >( inlen, lev, windowLog); int64_t rc = ozl_decompress((char *)in, inlen, (char *)out, outlen, p); ozl_deinit(p); return rc;}
    case P_OPENZL_U16:    { char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_integer_t<uint8_t >( inlen, lev, windowLog); int64_t rc = ozl_decompress((char *)in, inlen, (char *)out, outlen, p); ozl_deinit(p); return rc;}
    case P_OPENZL_I16:    { char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_integer_t<uint8_t >( inlen, lev, windowLog); int64_t rc = ozl_decompress((char *)in, inlen, (char *)out, outlen, p); ozl_deinit(p); return rc;}
    case P_OPENZL_U32:    { char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_integer_t<uint8_t >( inlen, lev, windowLog); int64_t rc = ozl_decompress((char *)in, inlen, (char *)out, outlen, p); ozl_deinit(p); return rc;}
    case P_OPENZL_I32:    { char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_integer_t<uint8_t >( inlen, lev, windowLog); int64_t rc = ozl_decompress((char *)in, inlen, (char *)out, outlen, p); ozl_deinit(p); return rc;}
    case P_OPENZL_U64:    { char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_integer_t<uint8_t >( inlen, lev, windowLog); int64_t rc = ozl_decompress((char *)in, inlen, (char *)out, outlen, p); ozl_deinit(p); return rc;}
    case P_OPENZL_I64:    { char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_integer_t<uint8_t >( inlen, lev, windowLog); int64_t rc = ozl_decompress((char *)in, inlen, (char *)out, outlen, p); ozl_deinit(p); return rc;}
    case P_OPENZL_SERIAL: { char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_serial(              inlen, lev, windowLog); int64_t rc = ozl_decompress((char *)in, inlen, (char *)out, outlen, p); ozl_deinit(p); return rc;} 
    case P_OPENZL_GENERIC:{ char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_generic(             inlen, lev, windowLog); int64_t rc = ozl_decompress((char *)in, inlen, (char *)out, outlen, p); ozl_deinit(p); return rc;} 
    case P_OPENZL_ZSTD:   { char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_zstd(                inlen, lev, windowLog); int64_t rc = ozl_decompress((char *)in, inlen, (char *)out, outlen, p); ozl_deinit(p); return rc;}
    case P_OPENZL_LZ4:    { char *q; size_t windowLog = (q=strchr(prm,'w'))?atoi(q+(q[1]=='='?2:1)):WINDOWLOG_OPENZL; openzl_params_s *p = ozl_init_lz4(                 inlen, lev, windowLog); int64_t rc = ozl_decompress((char *)in, inlen, (char *)out, outlen, p); ozl_deinit(p); return rc;}
    case P_OPENZL_TP :    ZS_transposeDecode(out, in, inlen / lev, lev);  return inlen;
         #if _OZLCSV
    case P_OPENZL_CSV :   return ozl_csvdecomp(in, inlen, out, outlen);
         #endif  
       #endif

//=== P =============================================================================================================================
      #if _PCODEC
    case P_PCODECI8:  { size_t w=0; pco_decompress(in, inlen, PCO_TYPE_I8,  out, outlen, &w); return w; } break;
    case P_PCODECU8:  { size_t w=0; pco_decompress(in, inlen, PCO_TYPE_U8,  out, outlen, &w); return w; } break;
    case P_PCODECI16: { size_t w=0; pco_decompress(in, inlen, PCO_TYPE_I16, out, outlen, &w); return w; } break;
    case P_PCODECU16: { size_t w=0; pco_decompress(in, inlen, PCO_TYPE_U16, out, outlen, &w); return w; } break;
    case P_PCODECF16: { size_t w=0; pco_decompress(in, inlen, PCO_TYPE_F16, out, outlen, &w); return w; } break;
    case P_PCODECI32: { size_t w=0; pco_decompress(in, inlen, PCO_TYPE_I32, out, outlen, &w); return w; } break;
    case P_PCODECU32: { size_t w=0; pco_decompress(in, inlen, PCO_TYPE_U32, out, outlen, &w); return w; } break;
    case P_PCODECF32: { size_t w=0; pco_decompress(in, inlen, PCO_TYPE_F32, out, outlen, &w); return w; } break;
    case P_PCODECI64: { size_t w=0; pco_decompress(in, inlen, PCO_TYPE_I64, out, outlen, &w); return w; } break;
    case P_PCODECU64: { size_t w=0; pco_decompress(in, inlen, PCO_TYPE_U64, out, outlen, &w); return w; } break;
    case P_PCODECF64: { size_t w=0; pco_decompress(in, inlen, PCO_TYPE_F64, out, outlen, &w); return w; } break;
      #endif
      #if _PCODEC0
    case P_PCODECI8:  if(pco_decompress) { size_t w=0; pco_decompress(in, inlen, PCO_TYPE_I8,  out, outlen, &w); return w; } break;
    case P_PCODECU8:  if(pco_decompress) { size_t w=0; pco_decompress(in, inlen, PCO_TYPE_U8,  out, outlen, &w); return w; } break;
    case P_PCODECI16: if(pco_decompress) { size_t w=0; pco_decompress(in, inlen, PCO_TYPE_I16, out, outlen, &w); return w; } break;
    case P_PCODECU16: if(pco_decompress) { size_t w=0; pco_decompress(in, inlen, PCO_TYPE_U16, out, outlen, &w); return w; } break;
    case P_PCODECF16: if(pco_decompress) { size_t w=0; pco_decompress(in, inlen, PCO_TYPE_F16, out, outlen, &w); return w; } break;
    case P_PCODECI32: if(pco_decompress) { size_t w=0; pco_decompress(in, inlen, PCO_TYPE_I32, out, outlen, &w); return w; } break;
    case P_PCODECU32: if(pco_decompress) { size_t w=0; pco_decompress(in, inlen, PCO_TYPE_U32, out, outlen, &w); return w; } break;
    case P_PCODECF32: if(pco_decompress) { size_t w=0; pco_decompress(in, inlen, PCO_TYPE_F32, out, outlen, &w); return w; } break;
    case P_PCODECI64: if(pco_decompress) { size_t w=0; pco_decompress(in, inlen, PCO_TYPE_I64, out, outlen, &w); return w; } break;
    case P_PCODECU64: if(pco_decompress) { size_t w=0; pco_decompress(in, inlen, PCO_TYPE_U64, out, outlen, &w); return w; } break;
    case P_PCODECF64: if(pco_decompress) { size_t w=0; pco_decompress(in, inlen, PCO_TYPE_F64, out, outlen, &w); return w; } break;
      #endif

      #if _PITHY
    case P_PITHY: return pithy_Decompress((const char *)in, inlen, (char *)out, outlen);
      #endif

      #if _PULSAR
    case P_PULSAR: { uint8_t *pout; size_t ds; int rc = pulsar_decode_c((const uint8_t *)in, inlen, &pout, &ds); memcpy(out, pout, outlen); free(pout); return rc;}
      #endif

      #if _PYSAP
    case P_PYSAP: { CsObjectInt d; SAP_INT bytes_read, bytes_written;
        d.CsInitDecompr((SAP_BYTE *)in); in += CS_HEAD_SIZE; d.CsDecompr( (SAP_BYTE *)in, inlen-CS_HEAD_SIZE, (SAP_BYTE *)out, outlen, lev, &bytes_read, &bytes_written );
        return inlen-CS_HEAD_SIZE;
      }
      #endif

//=== Q =============================================================================================================================
      #if _QUICKLZ
    case P_QUICKLZ: { lev= (in[0]>>2)&3; outlen = lev<=1?qlz_decompress1((char*)in, out, workmem):(lev<=2?qlz_decompress2((char*)in, out, workmem):qlz_decompress3((char*)in, out, workmem)); } break;
      #endif

//=== S =============================================================================================================================
      #if _SMALLZ4
    case P_SMALLZ4:
      if(!strchr(prm,'z')) { gip = in; giend = in+inlen; gop = out; unlz4(getbyte,sendbytes,NULL); break; }
      #endif

      #if _SMAZ
    case P_SMAZ:       smaz_decompress((const char *)in, inlen, (char *)out, outlen); return inlen;
      #endif

      #if _SHOCO
    case P_SHOCO:     shoco_decompress((const char *)in, inlen, (char *)out, outlen); return inlen;
      #endif

      #if _SHRINKER
    case P_SHRINKER:    shrinker_decompress(in, out, outlen); break;
      #endif

      #if _SNAPPY
        #if __cplusplus
    case P_SNAPPY: snappy::RawUncompress((char*)in, inlen, (char*)out);  break;
        #else
    case P_SNAPPY: snappy_uncompress(in, inlen, out, &outlen);
        #endif
      #endif

      #if _SNAPPY_C
    case P_SNAPPY_C: return snappy_uncompress((const char *)in, inlen, (char *)out);
      #endif

      #if _SZSTD
    case P_SZSTD: return szstd_ZSTD_decompress((uint8_t*)out, outlen, (const void*)in, inlen); 
      #endif

//=== T =============================================================================================================================
      #if _TAMP
    case P_TAMP: { int64_t rc = 0;
      TampConf conf;
      TampDecompressor decompressor;
      size_t compressed_consumed_size;
      tamp_decompressor_init(&decompressor, NULL, (unsigned char *)workmem, lev);
      tamp_decompressor_decompress(&decompressor, (unsigned char *)out, outlen, (size_t *)&rc, (unsigned char *)in, inlen, NULL );
      return rc;
    } break;
      #endif
      
      #if _TINYUZ
    case P_TINYUZ: { tuz_size_t out_size = outlen; return tuz_decompress_mem((tuz_pbyte_r)in, (tuz_size_t)inlen, (tuz_pbyte_rw)out, &out_size); }
      #endif

      #if _TCOBS
    case P_TCOBS:     return TCOBSDecode( out, outlen, in, inlen);
      #endif

      #if _TORNADO
    case P_TORNADO: return tordecompress(in, out, inlen, outlen);
      #endif

      #if _TOVYCT
    case P_TOVYCT: { int64_t rc = tvct_decompress(in, (size_t)inlen, out, outlen, threads); return rc <= 0?0:rc; }
      #endif

      #if _TSQ
    case P_TSQ: { TSQDecompressionContext_MT *dctx = tsqAllocateContextDecompression_MT(8, false); uint8_t *decompressed = nullptr; size_t ds = 0;
      tsqDecompress_MT(dctx, in, inlen, false, &decompressed, &ds, false); tsqDeallocateContextDecompression_MT(dctx);
      memcpy(out, decompressed, ds);
    } break;
      #endif

//=== U =============================================================================================================================
      #if _UNISHOX2
    case P_UNISHOX2: return unishox2_decompressx(in, inlen, out, lev);
      #endif
      #if _UNISHOX3
    case P_UNISHOX3: { unishox3 usx3; return usx3.decompress(in, inlen, USX3_API_OUT_AND_LEN(out,outlen) ); }
      #endif

//=== V =============================================================================================================================
      #if _VELO
    case P_VELO: return velo_decompress_mt(in, inlen, out, outlen, 4);
      #endif
//=== W =============================================================================================================================
      #if _WFLZ
    case P_WFLZ:    wfLZ_Decompress( in, out); return inlen;
      #endif

      #if _WZIP
    case P_WLZ4: case P_WLZ4FAST: case P_WLZ4HC:
      return WLZ_Decompress((const char *)in, (char *)out, inlen, outlen) == outlen ? inlen : 0;
    case P_WZIP: { int cap = (int)outlen; return wzip_decompress(in, (int)inlen, out, &cap) == (int)outlen ? inlen : 0; }
      #endif

      #if _WIMLIB
    case P_WIMLIB: { struct wimlib_decompressor *decompressor; if(wimlib_create_decompressor(lev, 32*1024/*inlen*/, &decompressor)) return 0;
        outlen = wimlib_decompress(in, inlen, out, outlen, decompressor);  wimlib_free_decompressor(decompressor); return inlen;
      }
      #endif

      #if _WKDM
    case P_WKDM:    WKdm_decompress ((WK_word*)in, (WK_word*)out, outlen);
      #endif

//=== X =============================================================================================================================
      #if _XPACK
    case P_XPACK:  { size_t rc; struct xpack_decompressor *dd = xpack_alloc_decompressor();
        outlen = xpack_decompress(dd, in, inlen,out, outlen, &rc);
        xpack_free_decompressor(dd); return outlen;
      }
      #endif

      #if _XZ
    case P_XZ: if(q=strstr(prm,"mt")) threads = atoi(q+(q[2]=='='?3:2)); return _xz_decompress((char *)in, inlen, (char *)out, outlen, threads?threads:1);
      #endif

//=== Y =============================================================================================================================
      #if _YALZ77
    case P_YALZ77: { lz77::decompress_t d; std::string extra; if(!d.feed(in,in+inlen,extra) || extra.size() > 0) return 0;
        const std::string& os = d.result(); memcpy(out, os.c_str(), os.size()); return os.size();
      }
      #endif

      #if _YAPPY
    case P_YAPPY:    return YappyUnCompress(in, in+inlen, out)-out;
      #endif

//=== Z =============================================================================================================================
      #if _ZLIB
    //case P_ISA_L: case P_LIBDEFLATE:
        #if _ZLIB_NG == 0
    case P_ZOPFLI:
        #endif
    case P_ZLIB: { uLongf outsize = outlen; int rc = uncompress(out, &outsize, in, inlen); } break;
      #endif

      #if _ZLIB_NG
    case P_ZOPFLI:
    case P_ZLIB_NG: { size_t outsize = outlen; int rc = zng_uncompress(out, &outsize, in, inlen); } break;
      #endif

      #if _ZLIB_RS
    case P_ZLIB_RS: { unsigned long outsize = outlen; int rc = zz_uncompress(out, &outsize, in, inlen); } break;
      #endif

      #if _ZLIB_TURBO
    case P_ZLIB_TURBO: return zlib_turbo_decompress(in, inlen, out, outlen) == outlen ? inlen : 0;
    //case P_ZLIB_TURBO: { uLongf n = outlen; return uncompress(out, &n, in, inlen) == Z_OK ? (unsigned)n : 0; }
      #endif

      #if _ZLING
    case P_ZLING: zling_decompress(in, inlen, out, outlen); break;
      #endif

      #if _ZSTD
    case P_ZSTD: 
      if(zstd_ddict) {
        unsigned const expectedDictID = ZSTD_getDictID_fromDDict(zstd_ddict), actualDictID   = ZSTD_getDictID_fromFrame(in, inlen);
        if(actualDictID != expectedDictID) { printf("ZSTD: DictID mismatch: expected %u got %u", expectedDictID, actualDictID); return 0; }
        inlen = ZSTD_decompress_usingDDict(zstd_dctx, out, outlen, in, inlen, zstd_ddict);
      } else ZSTD_decompress(out, outlen, in, inlen);
      /*if(strchr(prm,'D')) {
        unsigned const expectedDictID = ZSTD_getDictID_fromDDict(zstd_ddict);
        unsigned const actualDictID   = ZSTD_getDictID_fromFrame(in, inlen);
        if (actualDictID != expectedDictID) { printf("ZSTD: DictID mismatch: expected %u got %u\n", expectedDictID, actualDictID); return 0; }
        ZSTD_DCtx *ctx = ZSTD_createDCtx();  if(!ctx) { printf("ZSTD: DCtx alloc failed\n"); return 0; }
        size_t const wr = ZSTD_DCtx_setParameter(ctx, ZSTD_d_nbWorkers, threads);    if (ZSTD_isError(wr)) printf("ZSTD: nbWorkers unavailable (%s), falling back to 1 thread\n",  ZSTD_getErrorName(wr));
        if (ZSTD_isError(ZSTD_DCtx_refDDict(ctx, zstd_ddict))) { printf("ZSTD: failed to reference DDict\n"); ZSTD_freeDCtx(ctx); return 0; }
        ZSTD_inBuffer  src = { in,  inlen,  0 };
        ZSTD_outBuffer dst = { out, outlen, 0 };
        size_t hint = 1;                     // != 0 while frame is not fully decoded
        size_t prevSrc = 0, prevDst = 0;
        while (hint != 0) {
          ZSTD_EndDirective const op = (src.pos < src.size) ? ZSTD_e_continue : ZSTD_e_end;
          hint = ZSTD_decompressStream2(ctx, &dst, &src, op);
          if(ZSTD_isError(hint)) {
            printf("ZSTD: decompression error: %s\n", ZSTD_getErrorName(hint));
            ZSTD_freeDCtx(ctx);
            return 0;
          }
          if(hint != 0 && src.pos == prevSrc && dst.pos == prevDst) {
            printf("ZSTD: output buffer too small (or truncated frame)\n");
            ZSTD_freeDCtx(ctx);
            return 0;
          }
          prevSrc = src.pos;
          prevDst = dst.pos;
        }
        inlen = dst.pos; 
        ZSTD_freeDCtx(ctx);
      } //else {     ZSTD_decompress(out, outlen, in, inlen);      }*/
      break;
      #endif
      
      #if _ZXC
    case P_ZXC: { if(threads > 1) zxc_dctx_set_param(_zxc_dctx, ZXC_D_THREADS, threads); size_t rc = zxc_decompress_dctx(_zxc_dctx, in, inlen, out, outlen); return rc; }
      #endif

      #if _ZPAQ
    case P_ZPAQ: { zin = in; zin_ = in+inlen; zout = out; libzpaq::decompress(&zmemin, &zmemout); return zin - in; }
      #endif

//*** Encoding ***************************************************************************************************************************************
      #if _TURBORLE
    case P_RLES:
      switch(lev) {
        case  0: return  srled(  in, inlen, out, outlen);
        case  8: return  srled8( in, inlen, (uint8_t *)out, outlen, _ESC8);
        case 16: return  srled16(in, inlen, (uint8_t *)out, outlen, _ESC16);
        case 32: return  srled32(in, inlen, (uint8_t *)out, outlen, _ESC32);
        case 64: return  srled64(in, inlen, (uint8_t *)out, outlen, _ESC64);
      } break;
    case P_RLET: return trled(in, inlen, out, outlen);
      #endif
      #if _MRLE
    case P_RLEM: return mrled(in, out, outlen);
      #endif

      #if _HRLE
    case P_HRLELE : return rle8_low_entropy_decompress(in, inlen, out, outlen);
    case P_HRLEM: return rle8m_decompress(in, inlen, out, outlen);
    case P_HRLE:
      switch(lev) {
        case  8 : return rle8_decompress(in, inlen, out, outlen);
        case 16 : return rle16_sym_decompress(in, inlen, out, outlen);
        case 24 : return rle24_sym_decompress(in, inlen, out, outlen);
        case 32 : return rle32_sym_decompress(in, inlen, out, outlen);
        case 48 : return rle48_sym_decompress(in, inlen, out, outlen);
        case 64 : return rle64_sym_decompress(in, inlen, out, outlen);
      }
      break;
    case P_HRLESH: return rle8_sh_decompress(in, inlen, out, outlen);
    case P_HRLEMMTF:
      switch(lev) {
        case 128 : return rle8_mmtf128_decompress(in, inlen, out, outlen);
        //case 256 : return rle8_mmtf256_decompress(in, inlen, out, outlen);
      }
      break;
    /*case P_HRLEXMMTF:
      switch(lev) {
        case 128 : return rle8_mmtf128_decompress(in, inlen, out, outlen);
        case 256 : return rle8_mmtf128_decompress(in, inlen, out, outlen);
      }
      break;
    //case P_HRLEU: return rle8_ultra_decompress(in, inlen, out, outlen);*/
      #endif

      #if _B64
    case P_B64_PLAIN:  { size_t outlen; base64_decode(in, inlen, out, &outlen, BASE64_FORCE_PLAIN);  return inlen; }
    case P_B64_SSSE3:  { size_t outlen; base64_decode(in, inlen, out, &outlen, BASE64_FORCE_SSSE3);  return inlen; }
    case P_B64_SSE41:  { size_t outlen; base64_decode(in, inlen, out, &outlen, BASE64_FORCE_SSE41);  return inlen; }
    case P_B64_AVX:    { size_t outlen; base64_decode(in, inlen, out, &outlen, BASE64_FORCE_AVX);    return inlen; }
    case P_B64_AVX2:   { size_t outlen; base64_decode(in, inlen, out, &outlen, BASE64_FORCE_AVX2);   return inlen; }
    case P_B64_NEON64: { size_t outlen; base64_decode(in, inlen, out, &outlen, BASE64_FORCE_NEON64); return inlen; }
      #endif

//*** Transform *******************************************************************************************************************************************************
      #if _TB64
    case P_TB64:    return tb64dec(     in, inlen, out);
    case P_TB64S:   return tb64sdec(    in, inlen, out);
    case P_TB64X:   return tb64xdec(    in, inlen, out);
        #if __ARM_NEON
    case P_TB64NEON:
        #else
    case P_TB64AVX: return tb64avxdec(  in, inlen, out);
          #ifdef AVX2_ON
    case P_TB64AVX2: return tb64avx2dec(in, inlen, out);
          #endif
        #endif
    case P_TB64SSE: return tb64ssedec(  in, inlen, out);
      #endif

      #if _DIVBWT
    case P_DIVBWT: memcpy(out, in+4, outlen); bsc_bwt_decode(out, outlen, *(unsigned *)in, 0, NULL, 0); return inlen;
      #endif
      #if _LIBBSC
    case P_LIBBSCBWT:
      switch(lev) { 
        case 0: { memcpy(out, in+4, outlen); bsc_bwt_decode(out, outlen, *(unsigned *)in, 1, NULL, 0); } break;
        default: { int32_t *sa = (int32_t *)malloc(inlen*sizeof(sa[0])); if(!sa) die("malloc error sais\n");
          int m = calcmod(inlen), idxnum = (inlen-1)/m + 1;
            #ifdef LIBSAIS_OPENMP
          if(lev == 3) { libsais_unbwt_aux_omp(in+idxnum*4, out, sa, outlen, NULL, m, (int32_t *)in, threads?threads:1); }
          else { lev==1?libsais_unbwt_omp(in+4, out, sa, outlen, NULL, ctou32(in), threads?threads:1):libsais_unbwt_cyclic_omp(in+4, out, sa, outlen, NULL, ctou32(in), threads?threads:1); }
            #else
          if(lev == 3) libsais_unbwt_aux(in+idxnum*4, out, sa, outlen, NULL, m, (int32_t *)in);
          else { lev==1?libsais_unbwt(in+4, out, sa, outlen, NULL, ctou32(in)):libsais_unbwt_cyclic(in+4, out, sa, outlen, NULL, ctou32(in)); }
            #endif
          free(sa);
        }
      }
      return inlen+4; 
    case P_LIBBSCLZP: { int hashsize = (q = strchr(prm,'h'))?atoi(q+(q[2]=='='?2:1)):16, minlen = (q = strchr(prm,'l'))?atoi(q+(q[2]=='='?2:1)):32;
      return bsc_lzp_decompress(in, out, inlen, hashsize, minlen, 0, BSC_MODE); 
    }
    case P_ST: {   memcpy(out, in+4, inlen-4); bsc_st_decode(out, inlen-4, lev, *(unsigned *)(in), 0); break; }
      #endif

      #if _BRC
    case P_BRC: if(lev) { struct brc_cxt_s brc_cxt; size_t o; brc_init_cxt(&brc_cxt, outlen); brc_cxt.size = inlen; memcpy(brc_cxt.block, in, inlen); brc_decode(&brc_cxt, out, &o); brc_free_cxt(&brc_cxt); return inlen; }
                else return vsrc_reverse(in, out, inlen);
      #endif
      #if _FB64
        #ifdef AVX2_ON
    case P_FB64AVX2:      fast_avx2_base64_decode(out, in,inlen);return inlen;
    case P_FB64KLOMP:    { size_t _outlen = outlen; klomp_avx2_base64_decode( (const char *)in, inlen, (char *)out, &_outlen); return inlen; }
        #endif

    case P_FB64CHROM:  chromium_base64_decode( (char*)out,(const char*)in,inlen); return inlen;
    case P_FB64LINUX:     linux_base64_decode(    (char*)out,(const char*)in,(const char*)in+inlen); return inlen;
    case P_FB64PLAIN:   { size_t _outlen = outlen; scalar_base64_decode(     (const char*)in,inlen,(char*)out,&_outlen);return inlen; }
        #if __ARM_NEON
    case P_FB64NEON:      neon_base64_decode(out, in,inlen);return inlen;
        #endif
      #endif

      #if _SB64
    case P_SB64SSE:  base64::sse::decode(base64::sse::lookup_base, in, inlen, out); return inlen;
      #endif

//*** Entropy Coder ****************************************************************************************************************************************
      #if _MEMCPY
    case P_MCPY:     memcpy(out, in, inlen);  break;
    case P_LMCPY: libmemcpy(out, in, outlen); break;
      #endif

      #if _BCMEC
    case P_BCMEC:   return bcmdec(in, inlen, out, outlen);
      #endif

      #if _FASTAC
    case P_FASTAC: {
        Adaptive_Data_Model adaptive_model(SYMNUM);
        adaptive_model.set_alphabet(SYMNUM);
        adaptive_model.reset();
        Arithmetic_Codec decoder(outlen, in);
        decoder.start_decoder();
        for(int i = 0; i < outlen; i++)
          out[i] = (unsigned char)(decoder.decode(adaptive_model));
        decoder.stop_decoder();
        return outlen;
      }
      #endif

      #if _FASTHF
    case P_FASTHF: {
        Adaptive_Huffman_Code adaptive_model(SYMNUM);
        adaptive_model.set_alphabet(SYMNUM); adaptive_model.reset();
        Binary_Codec decoder(outlen, in);
        decoder.start_decoder();
        for(int i = 0; i < outlen; i++)
          out[i] = (unsigned char)(decoder.decode(adaptive_model));
        decoder.stop_decoder();
      } break;
      #endif

      #if _FPC
    case P_FPC:  return FPC_decompress(out,outlen,in,inlen);
      #endif

      #if _FSC
    case P_FSC:     { size_t outsize = 0; uint8_t *op = NULL; int ok = FSCDecode(in, inlen, &op, &outsize); if(ok) { memcpy(out,op,outlen); free(op); } } break;
      #endif

      #if _FSE
    case P_FSE:  if(inlen == outlen) memcpy(out, in, outlen); else if(inlen == 1) memset(out,in[0],outlen); else FSE_decompress(out, outlen, in, inlen); break;
      #endif
      
      #if _FSEHUF
    case P_FSEH: if(inlen == outlen) memcpy(out, in, outlen); else if(inlen == 1) memset(out,in[0],outlen); else HUF_decompress(out, outlen, in, inlen); break;
      #endif

      #if _FQZ
    case P_FQZ0: uncompress_block(in, out, outlen); break;
      #endif

      #if _JAC
    case P_JAC:  { unsigned outlen; arith_uncompress_O0(in, inlen, &outlen, out); } break;
      #endif

      #if _FPAQC
    case P_FPAQC:   absd(in, outlen, out); break;
      #endif

      #if _FREQTAB
    case P_FREQTAB: return freqtabdec(in, inlen, out, outlen);
      #endif

      #if _MMRC
    case P_O0ZP:    rczmmd(in, outlen, out); break;
    case P_FPAQ0F2: rcmm2d(in, outlen, out); break;
    case P_MMRC:    rcmmd( in, outlen, out); break;
      #endif

      #if _MARLIN
    case P_MARLIN:  Marlin_decompress((Marlin *)workmem, (uint8_t*)out, outlen, in, inlen); /*Marlin_free_dictionary((Marlin *)workmem);*/ break;
      #endif

      #if _NANS
    case P_NANS:    nansdec(in, inlen, out, outlen); break;
      #endif

       #if _NIBRANS
    case P_NIBRANS: { struct nibrans nbra; nibransInit(&nbra); return nibransDecode(&nbra, out, outlen, in, inlen); }
      #endif

     #if _PPMDEC
    case P_PPMDEC:  return ppmddec(in, inlen, out, outlen);
      #endif

      #if _POLHF
    case P_POLHF:   polardec(in, out, outlen); break;
      #endif

      #if _RECIPARITH
    case P_RECIPARITH:     return radec(in, inlen, out, outlen);
      #endif

      #if _SHRC
    case P_SHRCV:   vecrcdec(in, outlen, out); break;
    case P_SHRC:    rcshd(in, out, outlen); break;
      #endif

      #if _GANS
        #ifdef __x86_64__
    case P_GANSR:   ransrdecompress(in, outlen, out); return outlen;
    case P_GANSW:   ranswdecompress(in, outlen, out); return outlen;
        #endif
      #endif

      #if _RGC
    case P_RGC: { int32_t outlen; uint8_t *pout; rgc_decode((const uint8_t*)in, inlen, &pout, &outlen); memcpy(out,pout,outlen); rgc_free(pout); return inlen; } 
      #endif

      #if _SSERC
    case P_SSERC: return ssercdec(in, inlen, out, outlen);
      #endif

      #if _SUBOTIN
    case P_SUBOTIN:     subdec(in, outlen, out, outlen, SYMNUM); break;
      #endif

      #if _TORNADOHF
    case P_TORNADOHF:    torhdec(in, inlen, out, outlen); break;
      #endif

      #if _BWTSATAN
    case P_BWTSATAN: return rcbwtdec( in, outlen, out, lev, threads);
      #endif

      #if _TURBORC
    case P_TURBORC: { //unsigned prm1 = 5,prm2 = 6; char *q; //if(q=strchr(prm,'r')) { prm1 = atoi(q+(q[1]=='='?2:1)); prm2 = prm1%10; prm1 = prm1/10; if(prm1>9)prm1=9;if(!prm1) prm1=1; if(prm2>9)prm2=9;if(!prm2) prm2=1; }
      unsigned bwtlev = 9,z=0;
      char *q;
      if(inlen >= outlen && lev < 100) { memcpy(out,in, outlen); return inlen; }
      if(q=strchr(prm,'e')) bwtlev = atoi(q+(q[1]=='='?2:1)); 
      if(q=strchr(prm,'s')) z = 2;
      switch(lev) {
        case  1 : return rcsdec(    in, outlen, out);
        case  2 : return rccsdec(   in, outlen, out);
        case  3 : return rcc2sdec(  in, outlen, out);
        case  4 : return rcxsdec(   in, outlen, out);
        case  5 : return rcx2sdec(   in, outlen, out);
        case  6 : return z==2?rcsdec16(  in, outlen, out):rcsdec32(  in, outlen, out);
        case  7 : return z==2?rccsdec16( in, outlen, out):rccsdec32( in, outlen, out);
        case  8 : return rcc2sdec32(in, outlen, out);
        case  9 : return rcmsdec(   in, outlen, out);
        case 10 : return rcm2sdec(  in, outlen, out);
        case 11 : return rcmrsdec(  in, outlen, out);
        case 12 : return rcmrrsdec( in, outlen, out);       
        case 13 : return z==2?rcrlesdec16(in, outlen, out):rcrlesdec(in, outlen, out);
        case 14 : return z==2?rcrle1sdec16(in, outlen, out):rcrle1sdec(in, outlen, out);
        case 17 : return rcu3sdec(  in, outlen, out);        
        case 18 : return rcqlfc0sdec(in, outlen, out);        
        case 19 : return rcqlfc0ssdec(in, outlen, out, 4, 7);        
        case 20 : return rcbwtdec( in, outlen, out, bwtlev, 0);
        case 56 : return anscdfdec(in, outlen, out);
        //case 100: { unsigned esize = (q=strchr(prm,'u'))?atoi(q+1):4; tpdec( in, outlen, out, esize?esize:4); return inlen; }  
        //case 101: { unsigned esize = (q=strchr(prm,'u'))?atoi(q+1):4; tp4dec(in, outlen, out, esize?esize:4); return inlen; }       
        case 90: if(in[0] == 0xff) printf("\n!FF"); return lzpdec(in, inlen, out, outlen); 
        default: return 0;
        //case 21 : if(inlen==outlen) memcpy(out,in,outlen); else utf8dec( in, outlen, out); return outlen;
      }   
    }
      #endif

      #if _ZLIB
    case P_ZLIBH: { unsigned char *out_=out+outlen,*ip=in,*op; unsigned oplen;//return ZLIBH_decompress((char* )out, (const char*)in);
      for(op = out; op != out+outlen; op+=oplen) { oplen = min(out_-op,lev*1024);
        z_stream z; memset(&z, 0, sizeof(z));
        if(inflateInit2(&z, -15) == Z_OK) {
          z.avail_in  = ctou16(ip);   ip+=2;
          z.next_in   = ip;           ip+=z.avail_in;
          z.next_out  = op;
          z.avail_out = outlen;
          if(inflate(&z, Z_SYNC_FLUSH) != Z_STREAM_END) break; //op += outlen - z.avail_out;
          inflateEnd(&z);
        }
      }
    } break;
      #endif

      #if _ZLIB
    case P_ZRLE: { z_stream z; memset(&z, 0, sizeof(z));
      if(inflateInit2(&z, -15) == Z_OK) {
        z.next_in   = in;
        z.avail_in  = inlen;
        z.next_out  = out;
        z.avail_out = outlen;
        if(inflate(&z, Z_SYNC_FLUSH) != Z_STREAM_END) break;
        inflateEnd(&z);
      }
    } break;
      #endif

      #ifdef _LZ
    #include "../lz/x/beplugd.c"
      #endif

      #if _PIVCOHUF
    case P_PIVCOHUF: { size_t ilen = outlen; if(pivcohuf_decompress(in, inlen, out, &ilen) != PIVCOHUF_OK) return 0;  return inlen;  }
      #endif
      #if _PHAZ
    case P_PHAZ: return (unsigned)phaz_decompress(in, inlen, out, outlen, 0);
      #endif
      #if _MYCODEC
//   case P_MYCODEC:   return mydecomp(in, inlen, out, outlen);
      #endif
  }
  return NULL;
}

char *codver(int codec, char *v, char *s) {
  switch(codec) { 
      #if _ACEAPEX
    case P_ACE: sprintf(s, "v%s MT", ACEAPEX_VERSION_STRING); break;
      #endif
      #if _AOCL
    case P_AOCL_LZ4: case P_AOCL_LZ4HC: case P_AOCL_LZMA: case P_AOCL_BZIP2: case P_AOCL_SNAPPY: case P_AOCL_ZLIB: case P_AOCL_ZSTD: sprintf(s, "%s MT", aocl_llc_version()); break;
      #endif
      #if _AXZ
    case P_AXZ: sprintf(s, "v%s MT", axz_version_string()); break;
      #endif
 
     #if _BCM
    case P_BCM:
    case P_BCMEC: return "v1.65";
     #endif

      #if _BLARIS
    case P_BLARIS: return "v1.1.0";
      #endif

      #if _BLAZE
    case P_BLAZE: return "v20261207";
      #endif

     #if _BZ2_NG
    case P_BZ2_NG: return (char *)bz2_ng_BZ2_bzlibVersion();
      #endif
     #if _BZIP2
    case P_BZIP2: return (char *)BZ2_bzlibVersion();
      #endif
      #if _BZIP3
    case P_BZIP3: return "v1.5.5";
      #endif
      #if _BRIEFLZ
    case P_BRIEFLZ:  sprintf(s,"v%d.%d.%d", BLZ_VER_MAJOR, BLZ_VER_MINOR, BLZ_VER_PATCH); break;
      #endif
      #if _BROTLI
    case P_BROTLI:   sprintf(s,"v%d.%d.%d", BROTLI_VERSION_MAJOR, BROTLI_VERSION_MINOR, BROTLI_VERSION_PATCH); break;
      #endif

      #if _BLOSC
    case P_BLOSC_LZ:
    case P_BLOSC_LZ4:
    case P_BLOSC_LZ4HC:
    case P_BLOSC_ZLIB:
    case P_BLOSC_ZSTD: sprintf(s, "v%s MT", BLOSC2_VERSION_STRING); break;
      #endif

      #if _DENSITY
    case P_DENSITY: return "v0.16.6 v2025-05-24";
      #endif

      #if _FLZMA2
    case P_FLZMA2 : strcpy(s, "v1.0.1 MT"); break;
      #endif
      #if _FASTLZ
    case P_FASTLZ: return FASTLZ_VERSION_STRING;
      #endif
      #if _FPC
    case P_FPC : return "v2023.03.08";
      #endif
   
      #if _GLZA
    case P_GLZA:  return "v0.12";
      #endif
      #if _GLYD
    case P_GLYD:  return (char *)glyd_version();
    case P_GLYDP: sprintf(s, "%s MT", (char *)glyd_version()); break;
      #endif

      #if _HEATSHRINK
    case P_HEATSHRINK: sprintf(s,"v%d.%d.%d", HEATSHRINK_VERSION_MAJOR, HEATSHRINK_VERSION_MINOR, HEATSHRINK_VERSION_PATCH); break;
      #endif

      #if _IGUANA
    case P_IGUANA:  return "v20231103";
      #endif
      #if _ISA_L
    case P_ISA_L:  sprintf(s,"intel ISA-L v%d.%d.%d", ISAL_MAJOR_VERSION, ISAL_MINOR_VERSION, ISAL_PATCH_VERSION); break;
      #endif

      #if _KANZI
    case P_KANZI:  sprintf(s,"v%d.%d.%d MT", KANZI_DECOMP_VERSION_MAJOR, KANZI_DECOMP_VERSION_MINOR, KANZI_DECOMP_VERSION_PATCH); break;
      #endif

      #if _LIB
    case P_LIB:  return "v2025.03.15";
      #endif
      #if _LZFSE
    case P_LZFSE:  sprintf(s, "v2017.03.07", LIBBSC_VERSION_STRING); break;
      #endif
      #if _LZHAM
    case P_LZHAM:  return "v2015.11.22 MT"; break;
      #endif
      #if _LIBBSC
    case P_LIBBSC:  sprintf(s, "%s MT", LIBBSC_VERSION_STRING); break;
      #endif
      #if _LIBDEFLATE
    case P_LIBDEFLATE:  strcpy(s, LIBDEFLATE_VERSION_STRING); break;
      #endif   
      #if _LIBSLZ
    case P_LIBSLZ:  return "v1.5-dev0";
      #endif
 
      #if _ZPAQ
    case P_ZPAQ:    return "7.12 2016.04.19 MT";
      #endif
 
      #if _LIZARD
    case P_LIZARD:  sprintf(s,"v%d.%d.%d", LIZARD_VERSION_MAJOR, LIZARD_VERSION_MINOR, LIZARD_VERSION_RELEASE); break;
      #endif
      #if _LZ0
    case P_LZ0:    sprintf(s, "v0.4.0 %s", LZ0_VERSION); break;
      #endif
      #if _LZ4
    case P_LZ4:    sprintf(s,"v%d.%d.%d MT", LZ4_VERSION_MAJOR, LZ4_VERSION_MINOR, LZ4_VERSION_RELEASE); break;
      #endif
      #if _LZLIB
    case P_LZLIB:  sprintf(s,"v%d", LZ_API_VERSION); break;
      #endif
      #if _LZAV
    case P_LZAV:   sprintf(s,"v%s", LZAV_VER_STR); break;
      #endif
      #if _LZMA
    case P_LZMA:  sprintf(s, "v%s MT", MY_VERSION_NUMBERS); break;
      #endif
      #if _LZSA
    case P_LZSA : return "v1.4.1"; // file lzsa.c
      #endif
      #if _LZO
     case P_LZO1b: case P_LZO1c: case P_LZO1f: case P_LZO1x: case P_LZO1y: case P_LZO1z: case P_LZO2a: strcpy(s, "v2.10 2017.03.01"); break;
      #endif

      #if _LZRAVEN
    case P_LZRAVEN:  return "v2026.07.30";
      #endif
      #if _LZSSE
    case P_LZSSE2: case P_LZSSE4: case P_LZSSE8: return "v2018.10.24";
      #endif

      #if _MBROTLI
    case P_MBROTLI : return "v0.5.20";
      #endif
      #if _MINIZ
    case P_MINIZ : return "v11.3.2";
      #endif
      #if _MEMLZ
    case P_MEMLZ : return "v0.7/v2026.10.31"; 
      #endif
      #if _MINLZ
    case P_MINLZ: return "v1.3.0";
      #endif
      #if _MINLZRS
    case P_MINLZRS: return "v1.0";
      #endif
      #if _MINLZC
    case P_MINLZC: return "minlz-c gist"; 
      #endif

      #if _MISA77
    case P_MISA77: sprintf(s,"v%d.%d.%d", MISA77_VERSION_MAJOR, MISA77_VERSION_MINOR, MISA77_VERSION_PATCH); break;
      #endif
      #if _MSCOMPRESS
    case P_MSCOMPRESS: return "v2020.01.05";
      #endif
      #if _MZSTD
    case P_MZSTD : return "v0.2.12";
      #endif

      #if _NZ1
    case P_NZ1 : return "v2025.08.10"; 
      #endif

      #if _ORZ
    case P_ORZ : return "v1.6.1 2026.03.18"; 
      #endif
      #if _OPENZL
    case P_OPENZL_U8:  case P_OPENZL_I8:
    case P_OPENZL_U16: case P_OPENZL_I16: 
    case P_OPENZL_U32: case P_OPENZL_I32:
    case P_OPENZL_U64: case P_OPENZL_I64:
    case P_OPENZL_SERIAL: case P_OPENZL_GENERIC:  case P_OPENZL_ZSTD:  case P_OPENZL_LZ4:   
    case P_OPENZL_TP: sprintf(s,"v%d.%d.%d", ZL_LIBRARY_VERSION_MAJOR, ZL_LIBRARY_VERSION_MINOR, ZL_LIBRARY_VERSION_PATCH); break;
      #endif

      #if _PCODEC
    case P_PCODECI8:
    case P_PCODECU8:
    case P_PCODECI16:
    case P_PCODECU16:
    case P_PCODECF16:
    case P_PCODECI32:
    case P_PCODECU32:
    case P_PCODECF32:
    case P_PCODECI64:
    case P_PCODECU64:
    case P_PCODECF64: return "v1.1.0";  
      #endif
      #if _PIVCOHUF
    case P_PIVCOHUF:  sprintf(s,"v%d.%d", PIVCOHUF_VERSION_MAJOR, PIVCOHUF_VERSION_MINOR); break;
      #endif
      #if _PHAZ
    case P_PHAZ:      sprintf(s,"v%d.%d", PIVCOHUF_VERSION_MAJOR, PIVCOHUF_VERSION_MINOR); break;
      #endif

      #if _PULSAR
    case P_PULSAR: { strncpy(s, pulsar_version(), 64); s[64] = 0; char *q; if(q = strchr(s,' ')) *q = 0; } break;
      #endif

      #if _QUICKLZ
    case P_QUICKLZ: return "v2012.01.13";
      #endif

      #if _RGC
    case P_RGC:    sprintf(s,"v%d.%d.%d", RGC_VERSION_MAJOR, RGC_VERSION_MINOR, RGC_VERSION_PATCH); break;
      #endif

      #if _SNAPPY
    case P_SNAPPY:  sprintf(s,"v%d.%d.%d", SNAPPY_MAJOR, SNAPPY_MINOR, SNAPPY_PATCHLEVEL); break;
      #endif
      
      #if _SZSTD
    case P_SZSTD:    sprintf(s,"v%d.%d.%d MT", ZSTD_VERSION_MAJOR, ZSTD_VERSION_MINOR, ZSTD_VERSION_RELEASE); break;
      #endif

      #if _TAMP
    case P_TAMP:  return "v2.6.0";
      #endif

      #if _TOVYCT
    case P_TOVYCT: sprintf(s, "%s MT", (char *)tvct_version()); break;
      #endif

     #if _TURBORC
    case P_TURBORC: 
    case P_BWTSATAN: sprintf(s, "%s MT", (char *)turborc_version()); break;
      #endif

      #if _WZIP
    case P_WLZ4: case P_WLZ4FAST: case P_WLZ4HC: sprintf(s, "v%d.%d.%d", WLZ_VERSION_MAJOR, WLZ_VERSION_MINOR, WLZ_VERSION_RELEASE); break;
    case P_WZIP:     sprintf(s, "v%s MT", WZIP_VERSION_STRING); break;
      #endif

      #if _ZLIB
    case P_ZLIB:  strcpy(s,zlib_version); break;
      #endif     
      #if _ZLIB_NG
    case P_ZLIB_NG:  strcpy(s,zlibng_version()); break;
      #endif

     #if _ZLIB_TURBO
    case P_ZLIB_TURBO: sprintf(s, "v%s", zlib_turbo_version()); break;
      #endif

      #if _ZOPFLI
    case P_ZOPFLI:  return "v1.0.3";
      #endif
      #if _ZSTD
    case P_ZSTD:    sprintf(s,"v%d.%d.%d MT", ZSTD_VERSION_MAJOR, ZSTD_VERSION_MINOR, ZSTD_VERSION_RELEASE); break;
      #endif

      #if _ZXC
    case P_ZXC:  sprintf(s, "v%s MT", ZXC_LIB_VERSION_STR); break;
      #endif
    default:        strcpy(s,v);
  }
  return s;
}
/*
void* operator new(std::size_t size) {
    void* p = mem_malloc(size);       // or call the real operator
    if (!p) throw std::bad_alloc();
    return p;
}
void operator delete(void* p) noexcept { mem_free(p); }
// + new[], nothrow, aligned (C++17), sized-delete, etc.

#include <new>          // for std::nothrow, etc.
#include <cstddef>
#include <cstdlib>      // optional, if you want to fall back

extern "C" {
void* cpp_new(std::size_t size) { return ::operator new(size); }             // throws std::bad_alloc on failure
void* cpp_new_nothrow(std::size_t size) { return ::operator new(size, std::nothrow); }
void cpp_delete(void* p) { ::operator delete(p); }
void* cpp_new_array(std::size_t size) { return ::operator new[](size);}
void cpp_delete_array(void* p) { ::operator delete[](p); }
}
*/
